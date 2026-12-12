/* Resource file indices, sorted by kind and id. */
typedef struct {
    long offset;
    int id;
    unsigned char kind;
    unsigned char flags;
} IndexEntry;

typedef struct {
    int count;
    int spare;
    long stat1;
    long stat2;
    long stat3;
    int field8;
    int field9;
} IndexHeader;

typedef struct {
    char name[0x50];
    IndexEntry far *index;
    IndexHeader indexHeader;
    char dbHeader[14];
    int indexFile;
    int file;
    int dirty;
} OpenDBRec;

extern OpenDBRec far openDBData[];
extern int far lastTop;
extern IndexEntry far * far lastPos;

extern int far sprintf(char far *buffer, char far *format, ...);
extern int near errno;
extern int far pascal _lopen(char far *path, int mode);
extern int far pascal _lcreat(char far *path, int attr);
extern unsigned far pascal _lread(int file, void far *buffer, unsigned size);
extern unsigned far pascal _lwrite(int file, void far *buffer, unsigned size);
extern int far pascal _lclose(int file);
extern long far pascal _llseek(int file, long offset, int origin);
extern void far Punt(char far *format, ...);
extern void far DosPunt(char far *message, ...);
extern void far * far mem_malloc(unsigned size, char far *name);
extern void far mem_free(void far *p);
extern void far * far _fmemcpy(void far *dst, const void far *src, unsigned size);

void far OpenIndex(char far *path, int db)
{
    char name[100];
    int fd;
    unsigned int size;
    IndexEntry far *index;

    sprintf(name, "%s.ndx", path);
    fd = openDBData[db].indexFile = _lopen(name, 2);
    if (fd <= 0)
        DosPunt("Index file missing");
    _lread(fd, &openDBData[db].indexHeader, 20);
    size = openDBData[db].indexHeader.count << 3;
    index = openDBData[db].index = mem_malloc(size, name);
    if (index == 0L)
        Punt("Not enough memory to read index file in.");
    _lread(fd, index, size);
    _lclose(fd);
}

void far CreateIndex(char far *name, int db)
{
    char path[100];
    int fd;
    IndexHeader far *header;
    unsigned size;

    sprintf(path, "%s.ndx", name);
    fd = openDBData[db].indexFile = _lcreat(path, 0);
    if (fd <= 0)
        DosPunt("Can't create index file", path, errno);

    openDBData[db].indexHeader.count = 0;
    openDBData[db].indexHeader.spare = 0;
    openDBData[db].indexHeader.stat1 = 0;
    openDBData[db].indexHeader.stat2 = 0;
    openDBData[db].indexHeader.stat3 = 0;
    openDBData[db].indexHeader.field8 = 0;
    openDBData[db].indexHeader.field9 = 0;
    header = &openDBData[db].indexHeader;
    _lwrite(fd, header, 20);
    size = openDBData[db].indexHeader.count * 8;
    if (size)
        openDBData[db].index = mem_malloc(size, "index");
    else
        openDBData[db].index = 0;
    _lclose(fd);
}

void far CloseIndex(int db)
{
    char name[100];
    IndexHeader far *header;
    int fd;

    sprintf(name, "%s.ndx", openDBData[db].name);
    if (openDBData[db].dirty) {
        fd = openDBData[db].indexFile = _lcreat(name, 0);
        if (fd <= 0)
            DosPunt("Index file missing");
        _llseek(fd, 0L, 0);
        header = &openDBData[db].indexHeader;
        _lwrite(fd, header, 20);
        if (openDBData[db].indexHeader.count)
            _lwrite(fd, openDBData[db].index, openDBData[db].indexHeader.count << 3);
        _lclose(fd);
    }
    if (openDBData[db].index)
        mem_free(openDBData[db].index);
}

IndexEntry far * far FindIndex(int db, int id, int kind)
{
    int mid;
    int top;
    int last;

    lastTop = 0;
    top = openDBData[db].indexHeader.count - 1;
    last = top;
    if (top == -1)
        return 0L;
    while (lastTop <= top) {
        mid = (lastTop + top) / 2;
        lastPos = &openDBData[db].index[mid];
        /* Steering (GOTO-1): a forward goto to the shared upper-bound store, with an
         * else after it, gives the original branch order; without the else, or as one
         * condition, the lower-bound store comes first. Original structure unknown. */
        if (lastPos->kind > (unsigned char)kind)
            goto high;
        else if (lastPos->kind != (unsigned char)kind || lastPos->id < id) {
            lastTop = mid + 1;
            continue;
        }
high:
        top = mid - 1;
    }
    lastPos = &openDBData[db].index[lastTop];
    if (lastTop <= last && lastPos->id == id && lastPos->kind == (unsigned char)kind)
        return lastPos;
    return 0L;
}

void far DeleteCurrentIndex(int db)
{
    IndexEntry far *oldIndex;
    IndexEntry far *newIndex;
    int n;

    oldIndex = openDBData[db].index;
    openDBData[db].indexHeader.count--;
    n = openDBData[db].indexHeader.count;
    if (n < 0)
        Punt("Error-attempt to delete index with there weren't any");
    if (n == 0)
        newIndex = 0;
    else {
        oldIndex = openDBData[db].index;
        newIndex = mem_malloc(n * 8, "record");
        if (!newIndex)
            Punt("Not enough memory to delete indices");
        _fmemcpy(newIndex, oldIndex, lastTop * 8);
        _fmemcpy(newIndex + lastTop, oldIndex + lastTop + 1, (n - lastTop) * 8);
    }
    openDBData[db].index = newIndex;
    mem_free(oldIndex);
}

int far AddIndex(int db, int id, int kind, int flags, long offset)
{
    IndexEntry far *oldIndex;
    IndexEntry far *newIndex;
    IndexEntry entry;
    int n;

    oldIndex = openDBData[db].index;
    if (FindIndex(db, id, kind)) {
        Punt("ID # already present in file");
        return 0;
    }
    entry.id = id;
    entry.kind = (unsigned char)kind;
    entry.flags = (unsigned char)flags;
    entry.offset = offset;
    openDBData[db].indexHeader.count++;
    n = openDBData[db].indexHeader.count;
    newIndex = mem_malloc(n * 8, "record");
    if (!newIndex)
        Punt("Not enough memory for new indices");
    if (openDBData[db].indexHeader.count == 1) {
        if (oldIndex)
            mem_free(oldIndex);
        *newIndex = entry;
    } else {
        oldIndex = openDBData[db].index;
        _fmemcpy(newIndex, oldIndex, lastTop * 8);
        newIndex[lastTop] = entry;
        _fmemcpy(newIndex + lastTop + 1, oldIndex + lastTop, (n - lastTop - 1) * 8);
        mem_free(oldIndex);
    }
    openDBData[db].index = newIndex;
    return 1;
}

int far DeleteIndex(int db, int id, int kind)
{
    IndexEntry far *newIndex;
    IndexEntry far *oldIndex;
    int n;

    if (!FindIndex(db, id, kind)) {
        Punt("ID # not found.");
        return 0;
    }
    openDBData[db].indexHeader.count--;
    n = openDBData[db].indexHeader.count;
    newIndex = mem_malloc(n * 8, "record");
    if (!newIndex)
        Punt("Not enough memory for new indices");
    oldIndex = openDBData[db].index;
    _fmemcpy(newIndex, oldIndex, (lastTop + 1) * 8);
    _fmemcpy(newIndex + (lastTop + 1), oldIndex + (lastTop + 2), (n - lastTop - 1) * 8);
    mem_free(oldIndex);
    openDBData[db].index = newIndex;
    /* The original success path falls through without setting a return value. */
}
