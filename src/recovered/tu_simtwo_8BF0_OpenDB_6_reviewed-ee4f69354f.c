/* Manage four open database slots and their paired index files. */
typedef struct {
    long magic;
    int count;
    long freeBytes;
    long wastedBytes;
} DBHeader;

typedef struct {
    char name[0x50];
    char index[0x18];
    DBHeader header;
    char pad[2];
    int file;
    int dirty;
} OpenDBRec;

extern OpenDBRec far openDBData[];
extern int near errno;
extern char far * near sys_errlist[];

extern int far sprintf(char far *buffer, char far *format, ...);
extern int far pascal _lopen(char far *path, int mode);
extern int far pascal _lcreat(char far *path, int attr);
extern unsigned far pascal _lread(int file, void far *buffer, unsigned size);
extern unsigned far pascal _lwrite(int file, void far *buffer, unsigned size);
extern int far pascal _lclose(int file);
extern long far pascal _llseek(int file, long offset, int origin);
extern char far * far strncpy(char far *dst, char far *src, unsigned int n);
extern char far * far strrchr(char far *s, int c);
extern void far Punt(char far *format, ...);
extern void far OpenIndex(char far *name, int db);
extern void far CreateIndex(char far *name, int db);
extern void far CloseIndex(int db);

int far GetFreeHandle(void);
void far CopyRootName(char far *dst, char far *src);
void far DosPunt(char far *message);

int far OpenDB(char far *name)
{
    char path[100];
    int db;

    db = GetFreeHandle();
    if (db == -1) Punt("Out of handles.");
    CopyRootName(openDBData[db].name, name);
    sprintf(path, "%s.dat", openDBData[db].name);
    if ((openDBData[db].file = _lopen(path, 2)) <= 0) {
        if ((openDBData[db].file = _lcreat(path, 0)) <= 0)
            DosPunt("Cannot create data file.");
        CreateIndex(openDBData[db].name, db);
    } else if (_lread(openDBData[db].file, &openDBData[db].header, 14) == 14 &&
               openDBData[db].header.magic == 0x12345678L) {
        OpenIndex(openDBData[db].name, db);
        openDBData[db].dirty = 0;
        return db;
    }
    openDBData[db].header.magic = 0x12345678L;
    openDBData[db].header.freeBytes = 0L;
    openDBData[db].header.wastedBytes = 0L;
    openDBData[db].dirty = 1;
    return db;
}

void far FlushDB(void)
{
}

void far CloseDB(int db)
{
    int file;

    file = openDBData[db].file;
    if (openDBData[db].dirty) {
        _llseek(file, 0L, 0);
        _lwrite(file, &openDBData[db].header, 14);
    }
    _lclose(file);
    CloseIndex(db);
    openDBData[db].name[0] = 0;
}

void far CopyRootName(char far *dst, char far *src)
{
    char far *dot;

    strncpy(dst, src, 79);
    dst[79] = 0;
    while (*dst == '.')
        dst++;
    if ((dot = strrchr(dst, '.')) != 0L && strrchr(dst, '\\') < dot)
        *dot = 0;
}

int far GetFreeHandle(void)
{
    static int near initialized = 0;
    int i;

    if (!initialized) {
        initialized = 1;
        for (i = 0; i < 4; i++)
            openDBData[i].name[0] = 0;
    }
    for (i = 0; i < 4; i++)
        if (openDBData[i].name[0] == 0)
            return i;
    return -1;
}

void far DosPunt(char far *message)
{
    if (errno == 24)
        Punt("Too many files open.  You need a statement 'FILES=12' in\nyour config.sys file.  Please refer to your dos manual\nfor more information.");
    Punt("%s\nDos error: %d: %s", message, errno, sys_errlist[errno]);
}
