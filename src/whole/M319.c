/*
 * Final small PACK map, resource and colony fields.  GrassMap is a 12-word
 * terrain table, initialization and window-title links are far pointers, and
 * the remaining counters are zero-initialized 16- or 32-bit values.
 */
char far * far RFightMsgs;
int far win_numOfColors;
long far EggBalloonTicks;
int far RedLost;
char far * far MapWinTitles;
int far mapMapBuf;
int far BColoniesKilled;
int far MeLastY;
int far MeCrazyDir;
int far MeLastX;
int far WantRFightBalloon;
int far lastSubState;
int far gSlowMac;
int far CurEggPlane;
int far GrassMap[12];
char far * far iniPath;
int far miniJust;
