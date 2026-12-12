/* Resource cache. A locked table holds a header, count keys, then count handles. */
typedef unsigned Handle;
typedef Handle CacheHandle;

typedef struct {
    int id;
    int type;
} CacheEntry;

typedef struct {
    unsigned count;
    int used;
    CacheEntry e[1];
} CacheTable;

#define HANDLES(t,n) ((Handle far *)((unsigned long)(t) + (unsigned)((n) + 1) * 4))

extern void far * far mem_malloc(unsigned size, char far *name);
extern void far mem_free(void far *p);
extern Handle far mem_Alloc(unsigned long bytes, int flags, char far *name);
extern void far * far mem_Lock(Handle handle);
extern int far mem_Unlock(Handle handle);
extern void far mem_Free(Handle handle);
extern unsigned far mem_Age(Handle handle);
extern void far mem_Freshen(Handle handle);
extern int far mem_Type(Handle handle);
extern int far mem_Freed(Handle handle);
extern int far mem_LockLevel(Handle handle);
extern void far mem_Flush(void);
extern void far WinPrintf(char far *format, ...);
extern void far Punt(char far *format, ...);
extern void far * far _fmemset(void far *, int, unsigned);

Handle (far *near cacheHook)(int object, int type) = 0;
Handle (far *near releaseHook)(int object, int type) = 0;
static char near tableName[12] = "cachetable";
static int near foundIndex = 0;
static long near hits = 0L;
static long near misses = 0L;
static long near hitProbes = 0L;
static long near missProbes = 0L;
static int near additions = 0;

int far ch_GetPrime(int n);
int far ch_CleanupTable(CacheHandle table);
int far ch_DumpOldest(CacheHandle table);
Handle far ch_LookUpId(int object, int type, CacheHandle table);

CacheHandle far ch_CreateTable(int size)
{
    CacheHandle table;
    CacheTable far *tp;

    if (size == 0)
        size = 150;
    else
        size = ch_GetPrime(size);
    table = mem_Alloc((unsigned)(size * 6 + 4), 0, tableName);
    tp = mem_Lock(table);
    _fmemset(tp, -1, (size + 1) * 4);
    tp->count = size;
    tp->used = 0;
    mem_Unlock(table);
    return table;
}

int far ch_RemoveEntry(int object, int type, CacheHandle table)
{
    CacheTable far *tp;

    if (ch_LookUpId(object, type, table)) {
        tp = mem_Lock(table);
        tp->e[foundIndex].id = -1;
        HANDLES(tp, tp->count)[foundIndex] = 0;
        tp->used--;
        mem_Unlock(table);
        return 1;
    }
    return 0;
}

void far ch_PurgeCache(CacheHandle table)
{
    int count;
    int i;
    CacheEntry far *p;
    CacheTable far *tp;

    tp = mem_Lock(table);
    count = tp->count;
    p = tp->e;
    for (i = 0; i < count; p++, i++) {
        if (p->id != -1)
            mem_Free(HANDLES(tp, count)[i]);
    }
    mem_Unlock(table);
    mem_Free(table);
}

int far ch_LookUpHandle(Handle handle, CacheHandle table, int far *object, int far *type)
{
    int i;
    int count;
    CacheEntry far *key;
    Handle far *hp;
    CacheTable far *tp;

    tp = mem_Lock(table);
    count = tp->count;
    key = tp->e;
    hp = HANDLES(tp, count);
    for (i = 0; i < count; i++, key++, hp++) {
        if (key->id != -1 && *hp == handle) {
            *object = key->id;
            *type = key->type;
            mem_Unlock(table);
            return 1;
        }
    }
    mem_Unlock(table);
    return 0;
}

Handle far ch_LookUpId(int object, int type, CacheHandle table)
{
    Handle handle;
    int probes;
    int count;
    int start;
    int i;
    CacheEntry far *base;
    CacheEntry far *p;
    CacheTable far *tp;

    probes = 0;
    if (cacheHook) {
        handle = (*cacheHook)(object, type);
        if (handle)
            return handle;
    }
    tp = mem_Lock(table);
    count = tp->count;
    base = tp->e;
    i = start = (object + (object >> 8) + type * 7) % count;
    p = base + i;
    foundIndex = 0;
    for (; i >= 0; i--, p--, probes++) {
        if (p->id == object && p->type == type)
            goto found;
        if (!foundIndex && p->id == -1)
            foundIndex = i;
    }
    for (i = count - 1, p = base + i; i >= start; i--, p--) {
        if (p->id == object && p->type == type)
            goto found;
        if (!foundIndex && p->id == -1)
            foundIndex = i;
        probes++;
    }
    goto missing;
found:
    hitProbes += probes;
    hits++;
    foundIndex = i;
    handle = HANDLES(tp, count)[i];
    if (mem_Freed(handle)) {
        ch_CleanupTable(table);
        goto missing;
    }
    mem_Freshen(handle);
    mem_Unlock(table);
    return handle;
missing:
    missProbes += probes;
    misses++;
    mem_Unlock(table);
    return 0;
}

int far ch_AddEntry(int object, int type, CacheHandle table, Handle handle)
{
    register int used;
    int count;
    CacheTable far *tp;

    tp = mem_Lock(table);
    count = tp->count;
    used = tp->used;
    additions++;
    if (used == count || additions > 30) {
        WinPrintf("ch_AddEntry(dump)(%d)(%d)(%d)\n", object, type, used);
        additions = 0;
        if ((used = ch_CleanupTable(table)) == count) {
            WinPrintf("ch_AddEntry(purge)(%d)(%d)(%d)\n", object, type, used);
            mem_Flush();
            if (ch_CleanupTable(table) == count && ch_DumpOldest(table) == count) {
                mem_Unlock(table);
                return 0;
            }
        }
    }
    if (ch_LookUpId(object, type, table))
        Punt("Attemp to add ID already present in lookup table");
    tp->e[foundIndex].id = object;
    tp->e[foundIndex].type = type;
    HANDLES(tp, count)[foundIndex] = handle;
    tp->used++;
    mem_Unlock(table);
    return 1;
}

int far ch_DeleteEntry(int object, int type, CacheHandle table)
{
    CacheTable far *tp;

    if (ch_LookUpId(object, type, table)) {
        tp = mem_Lock(table);
        tp->e[foundIndex].id = -1;
        HANDLES(tp, tp->count)[foundIndex] = 0;
        tp->used--;
        mem_Unlock(table);
        return 1;
    }
    return 0;
}

int far ch_CleanupTable(CacheHandle table)
{
    int count;
    Handle far *hp;
    CacheEntry far *kp;
    CacheTable far *tp;

    tp = mem_Lock(table);
    count = tp->count;
    hp = HANDLES(tp, count);
    kp = tp->e;
    while (count--) {
        if (kp->id != -1 && *hp && mem_Freed(*hp) && !mem_LockLevel(*hp)) {
            WinPrintf("[(%u)(%u)]", kp->id, kp->type);
            mem_Free(*hp);
            *hp = 0;
            kp->id = -1;
            tp->used--;
        }
        kp++;
        hp++;
    }
    WinPrintf("\n");
    count = tp->used;
    mem_Unlock(table);
    return count;
}

int far ch_DumpOldest(CacheHandle table)
{
    unsigned long oldest;
    unsigned long age;
    int count;
    Handle far *hp;
    CacheEntry far *kp;
    Handle far *oldH;
    CacheEntry far *oldK;
    CacheTable far *tp;

    oldest = 0L;
    tp = mem_Lock(table);
    count = tp->count;
    hp = HANDLES(tp, count);
    kp = tp->e;
    if (tp->used) {
        while (count--) {
            if (kp->id != -1) {
                age = mem_Age(*hp);
                if (age > oldest && mem_Type(*hp) == 3 && !mem_LockLevel(*hp)) {
                    oldest = age;
                    oldH = hp;
                    oldK = kp;
                }
            }
            hp++;
            kp++;
        }
        if (oldest == 0L)
            Punt("no memory over 0 in age!");
        mem_Free(*oldH);
        WinPrintf("ch_DumpOldest(%u)(%u)\n", oldK->id, oldK->type);
        oldK->id = -1;
        *oldH = 0;
        tp->used--;
    }
    count = tp->used;
    mem_Unlock(table);
    return count;
}

int far ch_GetPrime(int n)
{
    int prime;
    int cand;
    int far *primes;
    int j;
    int nprimes;

    prime = 1;
    cand = 2;
    nprimes = 0;
    primes = mem_malloc(800, "primes");
    for (; prime < n; cand++) {
        if (nprimes >= 400)
            break;
        for (j = 0; j < nprimes; j++)
            if (cand % primes[j] == 0)
                goto next;
        primes[nprimes++] = prime = cand;
next:   ;
    }
    mem_free(primes);
    return prime;
}

void far ch_SetCacheHooks(Handle (far *cache)(int object, int type),
                     Handle (far *release)(int object, int type))
{
    cacheHook = cache;
    releaseHook = release;
}
