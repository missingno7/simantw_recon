/*
 * PACK's zeroed history series, map prompt references and open-database
 * records.  The history arrays are 64 signed samples each; the database
 * entries use the recovered 0x7c-byte record layout, so this 496-byte public
 * span contains four complete records.
 */
struct Rect {
    int left;
    int top;
    int right;
    int bottom;
};

struct MapPoint {
    int x;
    int y;
};

struct WindPromptTable;

struct OpenDB {
    char name[0x50];
    void far *indexTable;
    int recordCount;
    unsigned char pad1[0x6c - 0x56];
    int count;
    long freeBytes;
    long wastedBytes;
    int pad2;
    int file;
    int dirty;
};

long far CatDelay;
struct WindPromptTable far * far WindPromptStrs;
int far H_BPop[64];
struct MapPoint far RMapPnt;
int far LastSMode;
int far BoyMsgOffset;
int far UDMapFlip;
int far MeTargLife;
int far ChaseSpid;
char far * far HistGraphStrs;
int far gInBackground;
int far MeCrazyCnt;
int far custIdNumStrHandle;
int far DeathCnt;
int far FoodR;
struct Rect far spiderRect;
long far triBoundRun;
int far hHelpCursor;
struct OpenDB far openDBData[4];
int far LastEggPlane;
int far FightBalloonCnt;
int far EatCountB;
int far H_FoodA[64];
