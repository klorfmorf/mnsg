#include "sys/sched.h"
#include "unk.h"

#define assert(cond)  ((void)0)

#define VIDEO_MSG     666
#define RSP_DONE_MSG  667
#define RDP_DONE_MSG  668
#define PRE_NMI_MSG   669

#define OS_SC_DP      0x0001
#define OS_SC_SP      0x0002
#define OS_SC_YIELD   0x0010
#define OS_SC_YIELDED 0x0020

#define OS_SC_XBUS    (OS_SC_SP | OS_SC_DP)
#define OS_SC_DRAM    (OS_SC_SP | OS_SC_DP | OS_SC_DRAM_DLIST)
#define OS_SC_DP_XBUS (OS_SC_SP)
#define OS_SC_DP_DRAM (OS_SC_SP | OS_SC_DRAM_DLIST)
#define OS_SC_SP_XBUS (OS_SC_DP)
#define OS_SC_SP_DRAM (OS_SC_DP | OS_SC_DRAM_DLIST)

static void __scMain(void *arg);
static void __scHandleGraphicsTask(OSSched *s, OSScTask *task);
static void __scHandleRetrace(OSSched *s);
static void __scHandleRSP(OSSched *s);
static void __scHandleRDP(OSSched *s);

static void __scAppendList(OSSched *s, OSScTask *t);
OSScTask *__scTaskReady(OSScTask *t);
static s32 __scTaskComplete(OSSched *s, OSScTask *t);
static void __scExec(OSSched *sc, OSScTask *sp, OSScTask *dp);
static void __scYield(OSSched *s);
static s32 __scSchedule(OSSched *sc, OSScTask **sp, OSScTask **dp, s32 availRCP);

/*
#define SC_LOGGING 1
*/

#ifdef SC_LOGGING
#define SC_LOG_LEN 32 * 1024
static OSLog scLog;
static OSLog *l = &scLog;
static u32 logArray[SC_LOG_LEN / sizeof(u32)];
#endif

// clang-format off

// <<<<< data >>>>>
static int count = 0;
static int dp_busy = 0;
static int dpCount = 0;
static int firsttime = 1;

// <<<<< bss >>>>>
int              D_80167850;
static OSScTask *currentGfxTask;
static u8        runningNonGfxTask;

// clang-format on

void osCreateScheduler(OSSched *sc, void *stack, OSPri priority, u8 mode, u8 numFields)
{
    sc->curRSPTask = 0;
    sc->curRDPTask = 0;
    sc->clientList = 0;
    sc->frameCount = 0;
    sc->audioListHead = 0;
    sc->gfxListHead = 0;
    sc->audioListTail = 0;
    sc->gfxListTail = 0;
    sc->retraceMsg.type = OS_SC_RETRACE_MSG;
    sc->prenmiMsg.type = OS_SC_PRE_NMI_MSG;

    currentGfxTask = NULL;
    runningNonGfxTask = FALSE;

    osCreateMesgQueue(&sc->interruptQ, sc->intBuf, OS_SC_MAX_MESGS);
    osCreateMesgQueue(&sc->cmdQ, sc->cmdMsgBuf, OS_SC_MAX_MESGS);
    osCreateMesgQueue(&sc->unknownQ, sc->unknownBuf, OS_SC_MAX_MESGS);

    osCreateViManager(OS_PRIORITY_VIMGR);
    osViSetMode(&D_80079500[mode]);
    osViBlack(TRUE);
    osSetEventMesg(OS_EVENT_SP, &sc->interruptQ, (OSMesg)RSP_DONE_MSG);
    osSetEventMesg(OS_EVENT_DP, &sc->interruptQ, (OSMesg)RDP_DONE_MSG);
    osSetEventMesg(OS_EVENT_PRENMI, &sc->interruptQ, (OSMesg)PRE_NMI_MSG);

    osViSetEvent(&sc->interruptQ, (OSMesg)VIDEO_MSG, numFields);

#ifdef SC_LOGGING
    osCreateLog(l, logArray, sizeof(logArray));
#endif

    osCreateThread(&sc->thread, 4, __scMain, (void *)sc, stack, priority);
    osStartThread(&sc->thread);
}

void osScAddClient(OSSched *sc, OSScClient *c, OSMesgQueue *msgQ)
{
    OSIntMask mask;

    mask = osSetIntMask(OS_IM_NONE);

    c->msgQ = msgQ;
    c->next = sc->clientList;
    sc->clientList = c;

    osSetIntMask(mask);
}

void osScRemoveClient(OSSched *sc, OSScClient *c)
{
    OSScClient *client = sc->clientList;
    OSScClient *prev = 0;
    OSIntMask mask;

    mask = osSetIntMask(OS_IM_NONE);

    while (client != 0) {
        if (client == c) {
            if (prev)
                prev->next = c->next;
            else
                sc->clientList = c->next;
            break;
        }
        prev = client;
        client = client->next;
    }

    osSetIntMask(mask);
}

OSMesgQueue *osScGetCmdQ(OSSched *sc)
{
    return &sc->cmdQ;
}

OSMesgQueue *osScGetUnknownQ(OSSched *sc)
{
    return &sc->unknownQ;
}

OSMesgQueue *osScGetInterruptQ(OSSched *sc)
{
    return &sc->interruptQ;
}

static void __scMain(void *arg)
{
    OSMesg msg;
    OSSched *sc = (OSSched *)arg;
    OSScClient *client;

    while (1) {
        osRecvMesg(&sc->interruptQ, (OSMesg *)&msg, OS_MESG_BLOCK);

#ifdef SC_LOGGING
        if (++count % 1024 == 0)
            osFlushLog(l);
#endif

        switch ((int)msg) {
            case (VIDEO_MSG):
                __scHandleRetrace(sc);
                break;

            case (RSP_DONE_MSG):
                __scHandleRSP(sc);
                break;

            case (RDP_DONE_MSG):
                __scHandleRDP(sc);
                break;

            case (PRE_NMI_MSG):
                for (client = sc->clientList; client != 0; client = client->next) {
                    osSendMesg(client->msgQ, (OSMesg)&sc->prenmiMsg, OS_MESG_NOBLOCK);
                }
                break;

            default:
                __scHandleGraphicsTask(sc, (OSScTask *)msg);
                break;
        }
    }
}

void __scHandleGraphicsTask(OSSched *sc, OSScTask *task)
{
    s32 pad2[2];
    s32 state;
    s32 pad0;
    OSScTask *sp = 0;
    OSScTask *dp = 0;
    s32 pad1[2];

    sc->frameCount++;

    if (task != currentGfxTask) {
        currentGfxTask = task;

        __scAppendList(sc, task);

        state = ((sc->curRSPTask == 0) << 1) | (sc->curRDPTask == 0);
        if (__scSchedule(sc, &sp, &dp, state) != state && !runningNonGfxTask)
            __scExec(sc, sp, dp);
    }
}

void __scHandleRetrace(OSSched *sc)
{
    OSScTask *rspTask;
    OSScClient *client;
    s32 i;
    s32 state;
    s32 pad;
    OSScTask *sp = 0;
    OSScTask *dp = 0;

    sc->frameCount++;

#ifdef SC_LOGGING
    osLogEvent(l, 500, 4, sc->frameCount, sc->curRSPTask, sc->curRDPTask);
#endif

    while (osRecvMesg(&sc->cmdQ, (OSMesg *)&rspTask, OS_MESG_NOBLOCK) != -1) {
        __scAppendList(sc, rspTask);
    }

    if (sc->doAudio && sc->curRSPTask) {
        __scYield(sc);
    } else {
        state = ((sc->curRSPTask == 0) << 1) | (sc->curRDPTask == 0);
        if (__scSchedule(sc, &sp, &dp, state) != state)
            __scExec(sc, sp, dp);
    }

    for (client = sc->clientList; client != 0; client = client->next) {
        osSendMesg(client->msgQ, (OSMesg)&sc->retraceMsg, OS_MESG_NOBLOCK);
    }
}

void __scHandleRSP(OSSched *sc)
{
    OSScTask *t, *sp = 0, *dp = 0;
    s32 state;

    assert(sc->curRSPTask);

    t = sc->curRSPTask;
    sc->curRSPTask = 0;

#ifdef SC_LOGGING
    osLogEvent(l, 510, 3, t, t->state, t->flags);
#endif

    if (t->list.t.type != M_GFXTASK) {
        runningNonGfxTask = FALSE;
    }

    if ((t->state & OS_SC_YIELD) && osSpTaskYielded(&t->list)) {
        t->state |= OS_SC_YIELDED;
        t->totalTime += osGetTime() - t->startTime;
        if ((t->flags & OS_SC_TYPE_MASK) == OS_SC_XBUS) {
            t->next = sc->gfxListHead;
            sc->gfxListHead = t;
            if (sc->gfxListTail == 0)
                sc->gfxListTail = t;
        }

#ifdef SC_LOGGING
        osLogEvent(l, 521, 1, t);
#endif

    } else {
        t->state &= ~OS_SC_NEEDS_RSP;
        __scTaskComplete(sc, t);
    }

    state = ((sc->curRSPTask == 0) << 1) | (sc->curRDPTask == 0);
    if ((__scSchedule(sc, &sp, &dp, state)) != state)
        __scExec(sc, sp, dp);
}

void __scHandleRDP(OSSched *sc)
{
    OSScTask *t, *sp = 0, *dp = 0;
    s32 state;

    assert(sc->curRDPTask);
    assert(sc->curRDPTask->list.t.type == M_GFXTASK);

    t = sc->curRDPTask;
    sc->curRDPTask = 0;

#ifdef SC_LOGGING
    osLogEvent(l, 515, 3, t, t->state, t->flags);
#endif

    t->state &= ~OS_SC_NEEDS_RDP;

    __scTaskComplete(sc, t);

    state = ((sc->curRSPTask == 0) << 1) | (sc->curRDPTask == 0);
    if ((__scSchedule(sc, &sp, &dp, state)) != state)
        __scExec(sc, sp, dp);
}

OSScTask *__scTaskReady(OSScTask *t)
{
    int rv = 0;
    void *a;
    void *b;

    if (t) {
        if ((a = osViGetCurrentFramebuffer()) != (b = osViGetNextFramebuffer())) {
#ifdef SC_LOGGING
            osLogEvent(l, 513, 2, a, b);
#endif
            return 0;
        }

        return t;
    }

    return 0;
}

s32 __scTaskComplete(OSSched *sc, OSScTask *t)
{
    int rv;

    if ((t->state & OS_SC_RCP_MASK) == 0) {
        assert(t->msgQ);

        t->totalTime += osGetTime() - t->startTime;

#ifdef SC_LOGGING
        osLogEvent(l, 504, 1, t);
#endif
        rv = osSendMesg(t->msgQ, t->msg, OS_MESG_BLOCK);
        (void)rv;

        if (t->list.t.type == M_GFXTASK) {
            if ((t->flags & OS_SC_SWAPBUFFER) && (t->flags & OS_SC_LAST_TASK)) {
                if (firsttime) {
                    osViBlack(FALSE);
                    firsttime = 0;
                }
                osViSwapBuffer(t->frame_buffer);
#ifdef SC_LOGGING
                osLogEvent(l, 525, 1, t->frame_buffer);
#endif
            }
        }
        return 1;
    }

    return 0;
}

void __scAppendList(OSSched *sc, OSScTask *t)
{
    long type = t->list.t.type;

    assert((type == M_AUDTASK) || (type == M_GFXTASK));

    if (type == M_AUDTASK) {
        if (sc->audioListTail)
            sc->audioListTail->next = t;
        else
            sc->audioListHead = t;

        sc->audioListTail = t;
        sc->doAudio = 1;
#ifdef SC_LOGGING
        osLogEvent(l, 506, 1, t);
#endif
    } else {
        if (sc->gfxListTail)
            sc->gfxListTail->next = t;
        else
            sc->gfxListHead = t;

        sc->gfxListTail = t;
#ifdef SC_LOGGING
        osLogEvent(l, 507, 1, t);
#endif
    }

    t->next = NULL;
    t->state = t->flags & OS_SC_RCP_MASK;
}

void __scExec(OSSched *sc, OSScTask *sp, OSScTask *dp)
{
    int rv;

#ifdef SC_LOGGING
    osLogEvent(l, 511, 2, sp, dp);
#endif

    assert(sc->curRSPTask == 0);

    if (sp) {
        if (sp->list.t.type == M_AUDTASK) {
            osWritebackDCacheAll();
        }

        sp->state &= ~(OS_SC_YIELD | OS_SC_YIELDED);
        sp->startTime = osGetTime();
        if (sp->list.t.type != M_GFXTASK) {
            runningNonGfxTask = TRUE;
        }

        osSpTaskLoad(&sp->list);
        osSpTaskStartGo(&sp->list);
        sc->curRSPTask = sp;
        if (sp == dp)
            sc->curRDPTask = dp;
    }

    if (dp && (dp != sp)) {
        assert(dp->list.t.output_buff);

#ifdef SC_LOGGING
        osLogEvent(l, 523, 3, dp, dp->list.t.output_buff, (u32)*dp->list.t.output_buff_size);
#endif
        rv = osDpSetNextBuffer(dp->list.t.output_buff, *dp->list.t.output_buff_size);
        (void)rv;

        dp_busy = 1;
        dpCount = 0;

        assert(rv == 0);

        sc->curRDPTask = dp;
    }
}

static void __scYield(OSSched *sc)
{
#ifdef SC_LOGGING
    osLogEvent(l, 503, 1, sc->curRSPTask);
#endif

    if (sc->curRSPTask->list.t.type == M_GFXTASK) {
        /*      assert(sc->curRSPTask->state & OS_SC_YIELD);*/

        sc->curRSPTask->state |= OS_SC_YIELD;

        osSpTaskYield();
    } else {
#ifdef SC_LOGGING
        osLogEvent(l, 508, 1, sc->curRSPTask);
#endif
    }
}

s32 __scSchedule(OSSched *sc, OSScTask **sp, OSScTask **dp, s32 availRCP)
{
    s32 avail = availRCP;
    OSScTask *gfx = sc->gfxListHead;
    OSScTask *audio = sc->audioListHead;

#ifdef SC_LOGGING
    osLogEvent(l, 517, 3, *sp, *dp, availRCP);
#endif

    if (sc->doAudio && (avail & OS_SC_SP)) {
        if (gfx && (gfx->flags & OS_SC_PARALLEL_TASK)) {
            *sp = gfx;
            avail &= ~OS_SC_SP;
        } else {
            *sp = audio;
            avail &= ~OS_SC_SP;
            sc->doAudio = 0;
            sc->audioListHead = sc->audioListHead->next;
            if (sc->audioListHead == NULL)
                sc->audioListTail = NULL;
        }
    } else {
#ifdef SC_LOGGING
        osLogEvent(l, 520, 1, gfx);
#endif
        if (gfx) {
#ifdef SC_LOGGING
            osLogEvent(l, 522, 3, gfx, gfx->state, gfx->flags);
#endif
            switch (gfx->flags & OS_SC_TYPE_MASK) {
                case (OS_SC_XBUS):
                    if (gfx->state & OS_SC_YIELDED) {
#ifdef SC_LOGGING
                        osLogEvent(l, 518, 0);
#endif
                        /* assert(gfx->state & OS_SC_DP); */

                        if (avail & OS_SC_SP) {
#ifdef SC_LOGGING
                            osLogEvent(l, 519, 0);
#endif
                            *sp = gfx;
                            avail &= ~OS_SC_SP;

                            if (gfx->state & OS_SC_DP) {
                                *dp = gfx;
                                avail &= ~OS_SC_DP;

                                if (avail & (OS_SC_DP == 0))
                                    assert(sc->curRDPTask == gfx);
                            }

                            sc->gfxListHead = sc->gfxListHead->next;
                            if (sc->gfxListHead == NULL)
                                sc->gfxListTail = NULL;
                        }
                    } else {
                        if (avail == (OS_SC_SP | OS_SC_DP)) {
                            *sp = *dp = gfx;
                            avail &= ~(OS_SC_SP | OS_SC_DP);
                            sc->gfxListHead = sc->gfxListHead->next;
                            if (sc->gfxListHead == NULL)
                                sc->gfxListTail = NULL;
                        }
                    }

                    break;

                case (OS_SC_DRAM):
                case (OS_SC_DP_DRAM):
                case (OS_SC_DP_XBUS):
                    if (gfx->state & OS_SC_SP) {
                        if (avail & OS_SC_SP) {
                            *sp = gfx;
                            avail &= ~OS_SC_SP;
                        }
                    } else if (gfx->state & OS_SC_DP) {
                        if (avail & OS_SC_DP) {
                            *dp = gfx;
                            avail &= ~OS_SC_DP;
                            sc->gfxListHead = sc->gfxListHead->next;
                            if (sc->gfxListHead == NULL)
                                sc->gfxListTail = NULL;
                        }
                    }
                    break;

                case (OS_SC_SP_DRAM):
                case (OS_SC_SP_XBUS):
                default:
                    break;
            }
        }
    }

    if (avail != availRCP)
        avail = __scSchedule(sc, sp, dp, avail);

    return avail;
}
