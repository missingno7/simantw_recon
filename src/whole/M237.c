/* Database front end with shared error strings.
 *
 *
 */

extern int far sprintf(char far *buffer, char far *format, ...);
extern int far access(char far *path, int mode);
extern int near db_numOfHandles;
extern int near db_cacheTable;
extern int far db_handles[];
extern void far Punt(char far *message, ...);
extern int far ch_CreateTable(int size);
extern int far OpenDB(char far *name);
extern int far DBRecall();
extern void far mem_Free(int handle);
extern int far ch_LookUpId(int object, int type, int cacheTable);
extern int far ch_AddEntry(int object, int type, int cacheTable, int handle);
extern void far WinPrintf(char far *format, ...);
extern void far mem_SetType(int handle, int type);
extern void far ch_DeleteEntry(int object, int type, int cacheTable);
extern int far ch_LookUpHandle(int handle, int cacheTable,
                               int far *object, int far *type);
extern void far CloseDB(int handle);
extern void far ch_PurgeCache(int cacheTable);
static int near db_closed = 1;


void db_CloseDataBase(void);


int db_Exists(char far *name)
{
    char path[100];

    sprintf(path, "%s.dat", name);
    if (access(path, 0) != -1)
        return 1;
    return 0;
}

int far db_SetDataBase(char far *name)
{
    char path[32];
    int handle;

    sprintf(path, "%s.dat", name);
    if (access(path, 0) == 0) {
        db_closed = 0;
        if (db_cacheTable == 0)
            db_cacheTable = ch_CreateTable(0);
        db_handles[db_numOfHandles] = OpenDB(name);
        handle = db_handles[db_numOfHandles++];
        if (handle < 0)
            Punt("Cannot open database %s", name);
        return handle;
    }
    return -1;
}

int db_GetObjectSize(char far *name)
{
    int size;
    int handle;
    int index;

    for (index = 0; index < db_numOfHandles; ++index) {
        handle = DBRecall(db_handles[index], name, &size);
        if (handle) {
            mem_Free(handle);
            return size;
        }
    }
    return 0;
}

unsigned int far db_LoadObject(int object, int kind, int lock)
{
    struct { int value; } resultSlot;
    int handle;
    int i;
    int dummy;

    if (db_numOfHandles <= 0)
        Punt("Load attempt with database closed");
    handle = ch_LookUpId(object, kind, db_cacheTable);
    if (!handle) {
        for (i = 0; i < db_numOfHandles; i++) {
            if ((resultSlot.value = DBRecall(db_handles[i], object, kind, &dummy)) != 0) {
                if (!ch_AddEntry(object, kind, db_cacheTable, resultSlot.value))
                    Punt("Cache table full, can't load object");
                return resultSlot.value;
            }
        }
        WinPrintf("Memory full or object missing - cannot load object:id=%d, type=%d\n", object, kind);
        return 0;
    }
    mem_SetType(handle, lock);
    return handle;
}

void db_PurgeObject(int object, int type)
{
    int handle;

    if (db_numOfHandles < 0)
        Punt("Purge attempt with database closed");
    handle = ch_LookUpId(object, type, db_cacheTable);
    if (handle) {
        ch_DeleteEntry(object, type, db_cacheTable);
        mem_Free(handle);
        return;
    }
    Punt("PurgeObject: object not found(%d)(%d)", object, type);
}

static char near dbMessages[] = "Purge attempt with database closed" "\0" "\a\nPurge handle - handle not found!! handle=%p" "\0" "Purge attempt with database closed" "\0" "Release %d %d not in cache! " "\0" "Unhook attempt with database closed";
void db_PurgeHandle(int handle)
{
    int object;
    int type;

    if (db_numOfHandles < 0)
        Punt(dbMessages + 0);
    if (ch_LookUpHandle(handle, db_cacheTable, &object, &type)) {
        ch_DeleteEntry(object, type, db_cacheTable);
        mem_Free(handle);
    } else {
        WinPrintf(dbMessages + 35, handle);
    }
}

void db_ReleaseHandle(unsigned int handle)
{
    mem_SetType(handle, 3);
}

void db_ReleaseObject(unsigned int object, int type)
{
    int handle;

    if (object < 30000) {
        if (db_numOfHandles < 0)
            Punt(dbMessages + 81);
        handle = ch_LookUpId(object, type, db_cacheTable);
        if (handle)
            mem_SetType(handle, 3);
        else
            Punt(dbMessages + 116, object, type);
    }
}

extern void far ch_RemoveEntry(int object, int type, int cacheTable);

extern void far DBDelete(int handle, int object, int type);
extern void far DBAdd(int handle, int arg4, int arg5, int arg6,
                      int object, int type, int arg3);



void db_UnhookObject(int object, int type)
{
    if (db_numOfHandles < 0)
        Punt(dbMessages + 145);
    ch_RemoveEntry(object, type, db_cacheTable);
}

void db_CloseDataBase(void)
{
    while (db_numOfHandles > 0) {
        --db_numOfHandles;
        CloseDB(db_handles[db_numOfHandles]);
    }
    ch_PurgeCache(db_cacheTable);
    db_cacheTable = 0;
}

void db_ReplaceObject(int object, int type, int arg3, int arg4,
                      int arg5, int arg6)
{
    DBDelete(db_handles[0], object, type);
    if (db_numOfHandles < 0)
        Punt(dbMessages + 145);
    ch_RemoveEntry(object, type, db_cacheTable);
    DBAdd(db_handles[0], arg4, arg5, arg6, object, type, arg3);
}

void db_SaveObject(int object, int type, int arg3, int arg4,
                   int arg5, int arg6)
{
    if (db_numOfHandles < 0)
        Punt(dbMessages + 145);
    ch_RemoveEntry(object, type, db_cacheTable);
    DBAdd(db_handles[0], arg4, arg5, arg6, object, type, arg3);
}
