/* Windows handle allocation and low-memory recovery. */
extern unsigned long far pascal GlobalCompact(unsigned long minimum);
extern unsigned int far pascal GlobalFlags(unsigned int handle);
extern void far *malloc(unsigned int size);
extern void free(void far *block);
extern unsigned int far pascal GlobalAlloc(unsigned int flags,
                                           unsigned long bytes);
extern unsigned int far pascal GlobalReAlloc(unsigned int handle,
                                             unsigned long bytes,
                                             unsigned int flags);
extern unsigned int far pascal GlobalFree(unsigned int handle);
extern void far * far pascal GlobalLock(unsigned int handle);
extern int far pascal GlobalUnlock(unsigned int handle);
extern unsigned long far pascal GlobalSize(unsigned handle);
extern unsigned int far pascal GlobalLRUNewest(unsigned int handle);
extern unsigned long far pascal GetFreeSpace(unsigned int flags);
extern unsigned long far pascal GetTickCount(void);
extern void far SetPause(int paused);
extern void far PopMsg(char far *message);
extern void far WinPrintf(char far *format, ...);
extern void far CleanUp(void);
extern void far pascal PostQuitMessage(int code);
extern void far exit(int code);

unsigned long mem_Flush(void)
{
    return GlobalCompact(0xffffffffL);
}

static unsigned long near rallocCount = 0;
static unsigned near allocatorState[2] = { 0 };
static int near memDebug = 0;

void mem_Debugging(int value)
{
    memDebug = value;
}

/* mem_LockLevel: inspect the kernel GlobalFlags lock bit and return the
 * low flag byte when locked; otherwise report the one-level state. */

int mem_LockLevel(unsigned handle)
{
    unsigned flags;

    if (handle) {
        flags = GlobalFlags(handle);
        if (flags & 0x100)
            return (unsigned char)flags;
        return 1;
    }
    return 0;
}

void far *mem_malloc(unsigned int size)
{
    return malloc(size);
}

void mem_free(void far *block)
{
    free(block);
}

unsigned int far mem_Alloc(unsigned long bytes, int kind)
{
    int flags;
    unsigned int handle;

    switch (kind) {
    case 0:
    case 1:
    case 2:
        flags = 0x42;
        break;
    case 3:
        flags = 0x142;
        break;
    }
    handle = GlobalAlloc(flags, bytes);
    if (handle == 0) {
        GlobalCompact(0xffffffffL);
        handle = GlobalAlloc(flags, bytes);
    }
    return handle;
}

unsigned int far mem_Realloc(unsigned int handle, unsigned long bytes,
                             int kind)
{
    int flags;
    unsigned int result;

    switch (kind) {
    case 0:
    case 1:
    case 2:
        flags = 0x42;
        break;
    case 3:
        flags = 0x142;
        break;
    }
    result = GlobalReAlloc(handle, bytes, flags);
    if (result == 0) {
        GlobalCompact(0xffffffffL);
        result = GlobalReAlloc(handle, bytes, flags);
    }
    return result;
}

unsigned int mem_Free(unsigned int handle)
{
    return GlobalFree(handle);
}

void far * mem_Lock(unsigned int handle)
{
    return GlobalLock(handle);
}

int mem_Unlock(unsigned int handle)
{
    return GlobalUnlock(handle);
}

unsigned long mem_Size(unsigned handle)
{
    if (handle)
        return GlobalSize(handle);
    return 0L;
}

unsigned int mem_MakeDiscardable(unsigned int handle)
{
    return GlobalReAlloc(handle, 0L, 0x180);
}

/*
 * Change the discardability class of a global-memory block.  The prologue's
 * three decrements partition the second argument into type <= 2, type == 3,
 * and all other values.  The first class promotes a block to the 0x80 flag
 * only when GLOBALFLAGS reports the corresponding high-byte bit; type 3
 * removes that flag by requesting 0x180 only when the bit is absent.
 */

void mem_SetType(unsigned int handle, int type)
{
    switch (type) {
    case 0: case 1: case 2:
        if (GlobalFlags(handle) & 0x100)
            GlobalReAlloc(handle, 0L, 0x80);
        break;
    case 3:
        if (!(GlobalFlags(handle) & 0x100))
            GlobalReAlloc(handle, 0L, 0x180);
        break;
    }
}

int mem_Age(int age)
{
    return age;
}

unsigned int mem_Freshen(unsigned int handle)
{
    return GlobalLRUNewest(handle);
}

int mem_Freed(unsigned int handle)
{
    unsigned int flags;
    flags = GlobalFlags(handle);
    if (flags & 0x100) return (flags & 0x4000) != 0;
    return 0;
}

int mem_Type(unsigned int handle)
{
    return 3 + (((GlobalFlags(handle) & 0x100) == 0) ? -2 : 0);
}

unsigned long mem_MemoryFree(void)
{
    return GetFreeSpace(0);
}

void mem_DebugDump(void)
{
}

struct RallocRecord {
    void far *data;
    unsigned int handle;
    long size;
    unsigned long tick;
    int tag;
};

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
