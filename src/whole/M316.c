/*
 * PACK battle history and balloon state.  History/death samples use 64-word
 * series, dead-ant Y positions use a 100-byte list, six mode populations are
 * words, and message/callback slots are far pointers.
 */
typedef void (far *ShiftPutProc)(void);

int far RestBalloonIndex;
int far FoodA;
int far custOrgStrHandle;
ShiftPutProc far shiftPutRtn;
int far MeStartedFight;
int far ModePopB[6];
int far HistStart;
unsigned long far RFightBalloonTicks;
int far H_FDead[64];
long far DogBarkDelay;
long far TileTotYR;
unsigned int far terrainTiles;
long far TileTotXR;
int far IsGameOver;
unsigned char far DeadY[100];
int far RedTask;
int far MigrateY;
int far H_ADead[64];
int far MeHealthCntDwn;
int far MigrateX;
unsigned int far triWidth;
int far BlackWon;
unsigned long far RestBalloonTicks;
long far RAntsKilled;
int far modeAnimObj;
int far lastTop;
char far * far QueenMsgs;
int far InitialLions;
char far * far BoyMsgs;
