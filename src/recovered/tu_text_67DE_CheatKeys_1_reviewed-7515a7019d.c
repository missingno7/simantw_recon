/* Win16 passes the decoded command index. */
#define SND_REJECT 0x1
#define SND_ACCEPT 0x2
#define SND_FOOD_OR_WALL_ACTION 0xa
#define SND_RAIN 0x29
#define STR_MONEY_IS_WORTHLESS 0x2724
#define STR_GLEN_CAMPBELL_RIDDLE 0x2726
#define STR_ELVIS_MINUS_TWO 0x2728

extern int near QueenStorageR;
extern int near MeLocY;
extern int near MeLocX;
extern signed char far Dy8[];
extern signed char far Dx8[];
extern int near HealthB;
extern int near HealthR;
extern int far AlwaysHealthy;
extern int near QueenStorageB;
extern int far Invincible;
extern int far RevSpider;
extern unsigned char far YMapPopB[12][16];
extern int far BColoniesStarted;
extern unsigned char far YMapPopR[12][16];
extern int far RColoniesStarted;
extern int far NeverHungry;
extern int near MeHealth;

extern int far WinPrintf(char far * fmt, ...);
extern void far myBeginSound(int sound, int a, int b);
extern void far myBeginSoundList(int a);
extern void far SetMyHealth(int health);
extern void far PictStrnDialog(int a, int b, int c);
extern void far UpdateEverything(void);
extern void far SetSimCursor(int a);
extern void far InvalQueenStorageDisp(void);
extern void far MakeNewHoleB(int x);
extern void far MakeNewHoleR(int x);
extern void far MakeBlkQueen(int x, int y, int dir);
extern void far MakeRedQueen(int x, int y, int dir);
extern int far RRand(int range);
extern int far SRand2(void);
extern int far SRand8(void);
extern void far PlaceEggB(int x, int y, int type);
extern void far PlaceEggR(int x, int y, int type);
extern void far DrawSimPayoff(void);

static int near registered = 0;
extern int near hInst;
extern int near rootWnd;
extern int far GtRegisterClass(int);
extern int far GtInitiateDDE(int, int);
extern int far NbCheck(void);
extern unsigned char far NbAddName(char far *);
extern void far NetBIOSPost(void);
extern unsigned far NbPostListen(char far *, char far *, int, int, void (far *)(void));
extern unsigned far mem_Alloc(unsigned long, int, char far *);
extern void far * far mem_Lock(unsigned);
extern int far pascal MessageBox(int, char far *, char far *, unsigned);
extern int far SimAntDataFlag;
extern int far SimAntServerFlag;
extern unsigned char far SimAntServerNum;
extern int far SimAntClientFlag;
extern int far ncbTail;
extern int far ncbHead;
extern unsigned far theNetBiosBufferH;
extern void far * far theNetBiosBuffer;
extern unsigned char far SimAntClientNum;

void far CheatKeys(int key)
{
    int i, j, row;

    WinPrintf("CHEAT %d", key);
    switch (key) {
    case 0:
        myBeginSound(SND_FOOD_OR_WALL_ACTION, 0, 0x7e);
        QueenStorageR += 10;
        break;
    case 1:
        myBeginSound(SND_REJECT, 0, 0x7e);
        SetMyHealth(100);
        break;
    case 2:
        myBeginSound(SND_REJECT, 0, 0x7e);
        SetMyHealth(1);
        break;
    case 3:
        PictStrnDialog(0, STR_MONEY_IS_WORTHLESS, 0);
        break;
    case 4:
        PictStrnDialog(0, STR_GLEN_CAMPBELL_RIDDLE, 0);
        UpdateEverything();
        SetSimCursor(6);
        myBeginSoundList(0);
        SetSimCursor(0);
        PictStrnDialog(0, STR_ELVIS_MINUS_TWO, 0);
        break;
    case 5:
        for (i = 0; i < 64; i++)
            MakeNewHoleB(i);
        break;
    case 6:
        for (i = 0; i < 64; i++)
            MakeNewHoleR(i);
        break;
    case 7:
        MakeBlkQueen(MeLocX + 2, MeLocY, 2);
        break;
    case 8:
        MakeRedQueen(MeLocX + 2, MeLocY, 2);
        break;
    case 9:
        for (i = 0; i < 16; i++)
            PlaceEggB(Dx8[SRand8()] + MeLocX, Dy8[SRand8()] + MeLocY, RRand(6) + 1);
        break;
    case 10:
        for (i = 0; i < 16; i++)
            PlaceEggR(Dx8[SRand8()] + MeLocX, Dy8[SRand8()] + MeLocY, RRand(6) + 0x81);
        break;
    case 11:
        HealthB = 100;
        break;
    case 12:
        HealthR = 100;
        break;
    case 13:
        HealthR = 0;
        break;
    case 14:
        AlwaysHealthy = 0;
        HealthB = 0;
        break;
    case 15:
        QueenStorageB += 10;
        InvalQueenStorageDisp();
        myBeginSound(SND_RAIN, 0, 0x7e);
        break;
    case 16:
        Invincible = !Invincible;
        if (Invincible)
            myBeginSound(SND_ACCEPT, 0, 0x7e);
        else
            myBeginSound(SND_REJECT, 0, 0x7e);
        break;
    case 17:
        RevSpider = !RevSpider;
        if (RevSpider)
            myBeginSound(SND_ACCEPT, 0, 0x7e);
        else
            myBeginSound(SND_REJECT, 0, 0x7e);
        break;
    case 18:
        myBeginSound(SND_ACCEPT, 0, 0x7e);
        for (row = 0; row < 12; row++)
            for (j = 0; j < 16; j++) {
                YMapPopB[row][j] += 4;
                BColoniesStarted++;
            }
        break;
    case 19:
        myBeginSound(SND_REJECT, 0, 0x7e);
        for (row = 0; row < 12; row++)
            for (j = 0; j < 16; j++) {
                if (SRand2() == 0) {
                    YMapPopB[row][j]++;
                    BColoniesStarted++;
                } else {
                    YMapPopR[row][j]++;
                    RColoniesStarted++;
                }
            }
        break;
    case 20:
        DrawSimPayoff();
        break;
    case 21:
        NeverHungry = !NeverHungry;
        if (NeverHungry) {
            MeHealth = 100;
            myBeginSound(SND_ACCEPT, 0, 0x7e);
        } else
            myBeginSound(SND_REJECT, 0, 0x7e);
        break;
    case 22:
        AlwaysHealthy = !AlwaysHealthy;
        if (AlwaysHealthy) {
            HealthB = 100;
            myBeginSound(SND_ACCEPT, 0, 0x7e);
        } else
            myBeginSound(SND_REJECT, 0, 0x7e);
        break;
    case 23:
        if (!registered) {
            GtRegisterClass(hInst);
            registered = 1;
        }
        if (GtInitiateDDE(rootWnd, hInst))
            SimAntDataFlag = 1;
        else
            MessageBox(rootWnd, "Unable to access database.", "SimAnt For Windows", 0x30);
        break;
    case 24:
        if (NbCheck()) {
            SimAntServerFlag = 1;
            SimAntServerNum = NbAddName("SERVANT");
        } else
            MessageBox(rootWnd, "Unable to access network.", "SimAnt For Windows", 0x30);
        break;
    case 25:
        if (NbCheck()) {
            SimAntClientFlag = 1;
            ncbHead = ncbTail = 0;
            if (!theNetBiosBufferH) {
                theNetBiosBufferH = mem_Alloc(0x2000L, 0, "Net Bios Buffer");
                theNetBiosBuffer = mem_Lock(theNetBiosBufferH);
            }
            SimAntClientNum = NbAddName("CLIEANT");
            NbPostListen("CLIEANT", "SERVANT", 60, 0, NetBIOSPost);
        } else
            MessageBox(rootWnd, "Unable to access network.", "SimAnt For Windows", 0x30);
        break;
    }
}
