/* Bitmap resources and wrapped text. */
struct Rect { int left, top, right, bottom; };
struct Pt { int x, y; };
struct Obj {
    struct Rect rect, layout;
    int ref[4], mode[4];
    unsigned char group;
    char type;
    int record_bytes;
    unsigned flags;
    char palette, altPalette;
    int payload28;
    char far * far *text_handle;
    char format[1];
};
struct Win {
    struct Rect rect;
    int reserved[2];
    int count, index;
    int args[4], extra[2];
    unsigned flags;
    int padding[7];
    struct Obj far *objs[256];
};
extern struct Win far * near win_handles[];
extern void far win_LockWin(int);
extern void far win_UnlockWin(int);
extern void far win_LockWinHigh(int);
extern void far Punt(char far *, ...);
extern int far PointInRect(struct Pt far *, struct Rect far *);
extern void far GRectInv(void far *);
extern void far GRectFill(struct Rect far *, int);
extern int near _foreColor;
extern int near _backColor;

extern char near monoPat;
extern char far * far win_ObjAddr(int);
extern int far font_FontHeight(void);
extern int far font_CharWidth(int);
extern void far font_PrintStr(int, int, char far *);
extern char far * far strncpy(char far *, char far *, unsigned int);
extern void far win_GetObjRect(int, struct Rect far *);
extern unsigned int far db_LoadObject(int object, int type, int flags);
extern void far *mem_Lock(unsigned int handle);
extern int far mem_Unlock(unsigned int handle);
extern void db_ReleaseObject(unsigned int object, int type);
extern void far GPutPacked(int x, int y, void far *data);
extern void GPutImg(int x, int y, unsigned char far *image, int mask);
extern void far GPutPic(int x, int y, unsigned char far *picture, int mask);
extern void far WinPrintf(char far *format, ...);

int far win_DrawBitMap(int x, int y, int bitmapNumber)
{
  unsigned int handle;
  int far *data;
  int mask;
  handle = db_LoadObject(bitmapNumber, 2, 0);
  if (handle)
  {
    data = (int far *) mem_Lock(handle);
    if ((*data) == (-1)) {
        GPutPacked(x, y, data);
        mem_Unlock(handle);
        db_ReleaseObject(bitmapNumber, 2);
        return 1;
    }
    if ((*data) == 0x8000) {
        GPutPacked(x, y, data);
    } else if ((*data) == 0) {
        if ((((unsigned char far *)data)[2] & 0x7f) == 1) {
            mask = (((unsigned char far *)data)[2] & 0x80) ? 0 : 1;
            GPutImg(x, y, ((unsigned char far *)data) + 8, mask);
        } else {
            mask = (((unsigned char far *)data)[2] & 0x80) ? 0 : 1;
            GPutPic(x, y, ((unsigned char far *)data) + 8, mask);
        }
    } else if ((*data) == 3) {
        WinPrintf("win_DrawBitMap(bmtype_picandmsk)\n");
    }
    mem_Unlock(handle);
    db_ReleaseObject(bitmapNumber, 2);
    return 1;
  }
  else
    return 0;
}

void far win_DrawBitMapAtObj(struct Rect far *rect, int id)
{
    if (!(((struct Obj far *)rect)->flags & 1))
        return;
    if (!win_DrawBitMap(rect->left, rect->top, id))
        GRectFill(rect, monoPat | _foreColor);
}

void far win_DrawBitMapAtObjNum(int obj, int id)
{
    struct Rect far *rect;

    win_LockWin(obj);
    rect = (struct Rect far *)win_ObjAddr(obj);
    if (((struct Obj far *)rect)->flags & 1)
        if (!win_DrawBitMap(rect->left, rect->top, id))
            GRectFill(rect, monoPat | _foreColor);
    win_UnlockWin(obj);
}

void far win_PrintTextInRect(char far *text, struct Rect far *rect, int first)
{
    int c;
    int start;
    int pixw;
    int brk;
    int line;
    int done;
    char far *p;
    int y;
    int w;
    int lh;
    int nlines;
    int len;
    char buf[150];
    int i;

    w = rect->right - rect->left;
    y = rect->top;
    lh = font_FontHeight();
    nlines = (rect->bottom - rect->top) / lh;
    line = 0;
    while (*text) {
        if (first + nlines <= line)
            break;
        p = text;
        done = start = i = brk = pixw = 0;
        while (pixw < w && !done) {
            c = *p++;
            pixw += font_CharWidth(c);
            if (pixw < w) {
                switch (c) {
                case 0:
                case 10:
                case 13:
                    done = 1;
                case ' ':
                case '(':
                case '[':
                case '{':
                    brk = i - 1;
                    break;
                case '!':
                case ')':
                case ',':
                case '-':
                case '.':
                case '?':
                case ']':
                case '}':
                    brk = i;
                    break;
                }
            }
            i++;
        }
        if (brk == start)
            brk = i - 1;
        if (first <= line) {
            len = brk + 1;
            strncpy(buf, text, len);
            buf[len] = 0;
            font_PrintStr(rect->left, y, buf);
        }
        text += len;
        while (*text == ' ')
            text++;
        if (*text == 10 || *text == 13)
            text++;
        y += lh;
        line++;
    }
}

void win_PrintTextInObj(char far *text, int object, int first)
{
    struct Rect rect;
    win_GetObjRect(object, &rect);
    win_PrintTextInRect(text, &rect, first);
}
