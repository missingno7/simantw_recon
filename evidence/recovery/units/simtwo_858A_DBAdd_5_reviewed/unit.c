/* Read, write and compact indexed resource records. */
typedef struct {
    long offset;
    int id;
    unsigned char kind;
    unsigned char flags;
} IndexEntry;

typedef struct {
    long magic;
    int flags;
    long size;
} DBRecordHeader;

typedef struct {
    long magic;
    int count;
    long freeBytes;
    long wastedBytes;
} DBHeader;

typedef struct {
    char name[0x50];
    IndexEntry far *index;
    int recordCount;
    char indexInfo[18];
    DBHeader header;
    int indexFile;
    int file;
    int dirty;
} OpenDBRec;

extern OpenDBRec far openDBData[];

extern int far sprintf(char far *buffer, char far *format, ...);
extern int far WinPrintf(char far *format, ...);
extern void far Punt(char far *format, ...);
extern IndexEntry far * far FindIndex(int db, int id, int kind);
extern void far DeleteCurrentIndex(int db);
extern void far AddIndex(int db, int object, int type, int flags, long offset);
extern long far PackMemoryToMemory(char far *src, char far *dst, unsigned size);
extern long far pascal _llseek(int file, long offset, int origin);
extern unsigned far pascal _lread(int file, void far *buffer, unsigned size);
extern unsigned far pascal _lwrite(int file, void far *buffer, unsigned size);
extern int far pascal _lcreat(char far *name, int attr);
extern int far pascal _lclose(int file);
extern int far pascal _lopen(char far *name, int mode);
extern int far remove(char far *name);
extern int far rename(char far *oldName, char far *newName);
extern char far * far mem_malloc(unsigned size, char far *name);
extern void far mem_free(void far *p);
extern unsigned far mem_Alloc(unsigned long bytes, int flags, char far *name);
extern char far * far mem_Lock(unsigned handle);
extern int far mem_Unlock(unsigned handle);
extern void far mem_Free(unsigned handle);
extern void far memmove(void far *dst, void far *src, unsigned size);
extern void far UnpackInit(char far *packed, int length);
extern unsigned int far Unpack(char far *dest, unsigned int length);

void far DBAdd(int db, char far *data, unsigned size, int object, int type, int flags)
{
    char far *packbuf;
    long lengthOrOffset;
    char far *p;
    unsigned length;
    int file;
    DBRecordHeader header;

    lengthOrOffset = PackMemoryToMemory(data, (packbuf = mem_malloc(size + 2, "packbuf")) + 2, size);
    flags &= ~1;
    if (!(flags & 8) && lengthOrOffset < size) {
        p = packbuf;
        *(unsigned far *)p = size;
        length = (unsigned)lengthOrOffset + 2;
        flags |= 1;
    } else {
        p = data;
        length = size;
    }
    file = openDBData[db].file;
    openDBData[db].header.count++;
    header.magic = 0x12345678L;
    header.size = length;
    header.flags = 0;
    lengthOrOffset = openDBData[db].header.freeBytes;
    _llseek(file, lengthOrOffset + sizeof(DBHeader), 0);
    _lwrite(file, &header, sizeof(header));
    _lwrite(file, p, length);
    openDBData[db].header.freeBytes += length + sizeof(header);
    AddIndex(db, object, type, flags, lengthOrOffset);
    openDBData[db].dirty = 1;
    mem_free(packbuf);
}

unsigned far DBRecall(int db, int object, int type, int far *size)
{
    IndexEntry far *entry;
    int file;
    DBRecordHeader header;
    char name[32];
    unsigned int length;
    unsigned handle;
    char far *p;
    unsigned int unpacked;
    unsigned destHandle;

    *size = 0;
    entry = FindIndex(db, object, type);
    if (!entry)
        return 0;
    file = openDBData[db].file;
    _llseek(file, entry->offset + sizeof(DBHeader), 0);
    _lread(file, &header, sizeof(header));
    length = header.size;
    sprintf(name, "rrecall:%c%d", type + 'a', object);
    handle = mem_Alloc((unsigned long)length + 3, 0, name);
    if (!handle)
        Punt("Couldn't allocate a buffer for DBRecall");
    _lread(file, p = mem_Lock(handle), length);
    if (entry->flags & 1) {
        if (entry->flags & 4) {
            memmove(p + 2, p, length);
            *(int far *)p = -1;
            length += 2;
        } else {
            unpacked = *(unsigned far *)p;
            sprintf(name, "recall:%c%d", type + 'a', object);
            destHandle = mem_Alloc((unsigned long)unpacked, 0, name);
            UnpackInit(p + 2, length - 2);
            if (Unpack(mem_Lock(destHandle), unpacked) != unpacked)
                WinPrintf("\a\aDBRecall Unpack error!!! - object=%d, type=%d", object, type);
            mem_Unlock(handle);
            mem_Free(handle);
            handle = destHandle;
            length = unpacked;
        }
    }
    mem_Unlock(handle);
    *size = length;
    return handle;
}

int far DBDelete(int db, int object, int type)
{
    IndexEntry far *entry;
    int file;
    DBRecordHeader header;
    unsigned length;

    entry = FindIndex(db, object, type);
    if (!entry)
        return 0;
    file = openDBData[db].file;
    _llseek(file, entry->offset + sizeof(DBHeader), 0);
    _lread(file, &header, sizeof(header));
    length = header.size + sizeof(header);
    DeleteCurrentIndex(db);
    openDBData[db].header.count--;
    openDBData[db].header.wastedBytes += length;
    openDBData[db].dirty = 1;
    return 1;
}

/* Only the create-error path supplies a return value in this build. */
int far DBPack(int db)
{
    long wasted;
    char far *temp;
    int file, newFile;
    int count;
    DBHeader header;
    char far *buffer;
    IndexEntry far *entry;
    long from, to;
    DBRecordHeader record;
    unsigned length;
    char name[20];

    wasted = openDBData[db].header.wastedBytes;
    WinPrintf("\nPacking database - %ld bytes currently wasted", wasted);
    temp = "dbtmp.x00";
    newFile = _lcreat(temp, 0);
    if (newFile <= 0) {
        Punt("Cannot open temp pack file");
        return 0;
    }
    file = openDBData[db].file;
    count = openDBData[db].recordCount;
    header.count = count;
    header.magic = 0x12345678L;
    buffer = mem_malloc(65000U, "buf");
    if (!buffer)
        Punt("Cannot allocate pack buffer");
    _lwrite(newFile, &header, sizeof(header));
    entry = openDBData[db].index;
    to = 0L;
    while (count--) {
        from = _llseek(file, entry->offset + sizeof(header), 0);
        _lread(file, &record, sizeof(record));
        _lread(file, buffer, length = record.size);
        WinPrintf("\nmoving %6u bytes from %8ld to %8ld", length + sizeof(record),
                  from - sizeof(header), to);
        _lwrite(newFile, &record, sizeof(record));
        _lwrite(newFile, buffer, length);
        entry->offset = to;
        to += length + sizeof(record);
        entry++;
    }
    sprintf(name, "%s.dat", openDBData[db].name);
    _lclose(file);
    _lclose(newFile);
    remove(name);
    mem_free(buffer);
    rename(temp, name);
    openDBData[db].file = _lopen(name, 2);
    openDBData[db].header.freeBytes -= wasted;
    openDBData[db].header.wastedBytes = 0;
    openDBData[db].dirty = 1;
}

void far DBReplace(int db, char far *data, unsigned size, int object, int type, int flags)
{
    DBDelete(db, object, type);
    DBAdd(db, data, size, object, type, flags);
}
