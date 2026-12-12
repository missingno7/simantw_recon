extern unsigned char __based(__segname("SIMANT_DATA_GROUP")) AlistX[];
extern unsigned char __based(__segname("SIMANT_DATA_GROUP")) AlistY[];
extern unsigned char __based(__segname("SIMANT_DATA_GROUP")) AlistT[];
extern unsigned char __based(__segname("SIMANT_DATA_GROUP")) AlistM[];
extern unsigned char __based(__segname("SIMANT_DATA_GROUP")) AlistS[];
extern unsigned int far IsCarryCaste[];
extern signed char far UnCarryCaste[];
extern signed char far Dx8[];
extern signed char far Dy8[];
extern unsigned char far TurnTab[8][8];
extern int far Barrier;
extern unsigned int far TERRAINset;
extern unsigned char near MapA[128][64];
extern unsigned char near LifeA[128][64];
extern int near MeColor;

extern int far IsValidA(int x, int y);
extern int far GetNestDir(int x, int y, int dir, int attribute);
extern int far SRand8(void);
extern int far IsYellowAnt(int value);
extern int far FindInAList(int x, int y);
extern void near GoInNest(int x, int y, int index);
extern void far YellowFight(int kind, int index);
extern int near GetWinner(int defender, int attacker);
extern void near AlarmHere2(int x, int y, int level);
void near StartFightA(int ant, int x, int y, int nx, int ny)
{
    int loser;
    int type;
    int winner;

    type = AlistT[ant];
    AlistT[ant] = 0;
    LifeA[x][y] = 0;
    loser = FindInAList(nx, ny);
    if (loser >= 0) {
        winner = GetWinner(AlistT[loser], type);
        AlistT[loser] = (winner & 0x80) + 0x70;
        LifeA[nx][ny] = (winner & 0x80) + 0x70;
        AlistM[loser] = 10;
        AlistS[loser] = winner;
        AlarmHere2(nx, ny, 0x28);
    }
}

int near RandTurn(int dir)
{
    return TurnTab[dir][SRand8()];
}

int near IsItHole(int x, int y)
{
    int tile;

    if (IsValidA(x, y) == 0)
        return 0;
    if (TERRAINset == 0) {
        if (MapA[x][y] == 0x50)
            return 1;
        return 0;
    }
    tile = MapA[x][y];
    if (tile < 0x80)
        return 0;
    if (tile > 0x8f)
        return 0;
    return 1;
}
void near DoAttackAnt(int index)
{
    int x;
    int y;
    int tile;
    int attribute;
    int caste;
    int flags;
    int dir;
    int nx;
    int ny;

    x = AlistX[index];
    y = AlistY[index];
    attribute = AlistT[index];
    if (IsItHole(x, y)) {
        GoInNest(x, y, index);
        return;
    }
    caste = (attribute & 0x78) >> 3;
    if (IsCarryCaste[caste] == 1)
        attribute = (UnCarryCaste[caste] << 3) | (attribute & 0x87);
    flags = attribute & 0xf8;
    dir = GetNestDir(x, y, attribute & 7, attribute ^ 0x80);
    nx = x + Dx8[dir];
    ny = y + Dy8[dir];
    if (MapA[nx][ny] > Barrier) {
        AlistT[index] = RandTurn(attribute & 7) | flags;
        LifeA[x][y] = AlistT[index];
        return;
    }
    tile = LifeA[nx][ny];
    if (tile == 0) {
        AlistT[index] = LifeA[nx][ny] = dir | flags;
        LifeA[x][y] = 0;
        AlistX[index] = nx;
        AlistY[index] = ny;
        return;
    }
    if (IsYellowAnt(tile) == 1) {
        if ((MeColor ^ attribute) & 0x80) {
            YellowFight(1, index);
            return;
        }
        AlistT[index] = RandTurn(attribute & 7) | flags;
        LifeA[x][y] = AlistT[index];
        return;
    }
    if (((tile ^ attribute) & 0x80) == 0) {
        AlistT[index] = RandTurn(attribute & 7) | flags;
        LifeA[x][y] = AlistT[index];
        return;
    }
    StartFightA(index, x, y, nx, ny);
}
