struct RallocRecord {
    void far *data;
    unsigned int handle;
    long size;
    unsigned long tick;
    int tag;
};

static unsigned long near rallocCount = 0;
static unsigned near allocatorState[3] = { 0 };

extern unsigned int far pascal GlobalAlloc(unsigned int flags,
                                           unsigned long bytes);
extern unsigned int far pascal GlobalFree(unsigned int handle);
extern void far * far pascal GlobalLock(unsigned int handle);

extern int far pascal GlobalUnlock(unsigned int handle);
extern unsigned int far pascal GlobalReAlloc(unsigned int handle,
                                             unsigned long bytes,
                                             unsigned int flags);
extern unsigned long far pascal GetTickCount(void);

extern unsigned long far pascal GlobalCompact(unsigned long minimum);

extern unsigned long far pascal GetFreeSpace(unsigned int flags);
extern void far SetPause(int paused);
extern void far PopMsg(char far *message);
extern void far WinPrintf(char far *format, ...);
extern void far CleanUp(void);
extern void far pascal PostQuitMessage(int code);
extern void far exit(int code);

unsigned long ralloc_CompressMemory(void)
{
    return GlobalCompact(0xffffffffL);
}

void RallocInfo(struct RallocRecord far *record)
{
    WinPrintf("RallocInfo(Size=%lu)\n", record->size);
}

static unsigned int near reserveHandle = 0;
static unsigned int near softHandle = 0;
static int near lowMemoryReported = 0;

void far RallocFindMem(unsigned long needed)
{
    if (softHandle == 0) {
        GlobalCompact(0xffffffffUL);
        softHandle = GlobalAlloc(2, 50000UL);
    }
    if (reserveHandle == 0) {
        if (GlobalCompact(0UL) > 100000UL) {
            GlobalCompact(0xffffffffUL);
            reserveHandle = GlobalAlloc(2, 100000UL);
            lowMemoryReported = 0;
        }
    }
    if (needed == 0xffffffffUL)
        return;
    if (GlobalCompact(0UL) >= needed && GetFreeSpace(0) >= needed)
        return;
    if (reserveHandle != 0) {
        GlobalFree(reserveHandle);
        reserveHandle = 0;
    }
    if (GlobalCompact(0xffffffffUL) < needed || lowMemoryReported) {
        WinPrintf("Free: %lu Size: %ld\n", GlobalCompact(0UL), needed);
        if (softHandle != 0)
            GlobalFree(softHandle);
        GlobalCompact(0xffffffffUL);
        PopMsg("Out of memory.  Terminating Program.");
        CleanUp();
        PostQuitMessage(0);
        exit(0);
    } else if (!lowMemoryReported) {
        SetPause(1);
        PopMsg("Running low on memory.  Pausing game.\nRefer to manual");
        lowMemoryReported = 1;
    }
    GlobalCompact(0xffffffffUL);
}

struct RallocRecord far *far Ralloc(long size, int tag)
{
    unsigned int handle;
    struct RallocRecord far *record;

    RallocFindMem(size + 0x11);
    handle = GlobalAlloc(2, size + 0x11);
    if (handle == 0)
        return 0;
    record = GlobalLock(handle);
    if (record == 0) {
        GlobalFree(handle);
        return 0;
    }
    record->data = (char far *)record + 0x10;
    record->handle = handle;
    record->tick = GetTickCount();
    record->tag = tag;
    record->size = size;
    rallocCount++;
    return record;
}

struct RallocRecord far *far RallocRealloc(struct RallocRecord far *record,
                                            long size, int tag)
{
    unsigned int handle;
    struct RallocRecord far *block;

    handle = record->handle;
    GlobalUnlock(handle);
    RallocFindMem(size + 0x11);
    handle = GlobalReAlloc(handle, size + 0x11, 2);
    if (handle == 0)
        return 0;
    block = GlobalLock(handle);
    if (block == 0) {
        GlobalFree(handle);
        return 0;
    }
    block->data = (char far *)block + 0x10;
    block->handle = handle;
    block->tick = GetTickCount();
    block->tag = tag;
    block->size = size;
    return block;
}

void RallocFree(struct RallocRecord far *record)
{
    unsigned int handle;

    handle = record->handle;
    --rallocCount;
    GlobalUnlock(record->handle);
    GlobalFree(handle);
    RallocFindMem(-1L);
}

long RallocAge(struct RallocRecord far *record)
{
    return (int)(GetTickCount() - record->tick);
}

void RallocFreshen(struct RallocRecord far *record)
{
    record->tick = GetTickCount();
}

void RallocSetType(struct RallocRecord *p, int type)
{
    p->tag=type;
}

int RallocType(struct RallocRecord *p)
{
    return p->tag;
}

unsigned long RallocSize(struct RallocRecord *p)
{
    return p->size;
}

unsigned long RallocMemoryFree(void)
{
    return GetFreeSpace(0);
}

long RallocMemorySoft(void)
{
    return 0L;
}

int RallocFreed(struct RallocRecord *p)
{
    return p->data == 0;
}
