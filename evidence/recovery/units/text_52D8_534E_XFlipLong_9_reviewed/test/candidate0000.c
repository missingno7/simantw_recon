/* Card resources, history and popup windows. */
#define WIN_INFO 0x500
#define OBJ_INFO_TITLE (WIN_INFO | 1)
#define OBJ_INFO_CONTENT (WIN_INFO | 2)
struct Rect { int left, top, right, bottom; };
struct Point { int x, y; };
struct Event { int reserved[4], h, v; unsigned code; int payload; };

struct HotSpot {
    struct Rect r;
    int id;
};

struct TextRez {
    char name[32];
    int id;
};

struct StyleRun {
    long pos;
    int height;
    int ascent;
    int font;
    int face;
    int size;
    int color[3];
};

static struct HotSpot far pictureLinks[64];
static int far pictureCount;
static struct HotSpot far textLinks[64];
static int far textCount;
static int far history[16] = { 0 };
static int far current = 0;
static int far cardNumber = 0x80;
static struct TextRez far textResources[] = {
    { "HIGHLIGHTED", 901 },
    { "CHITIN", 910 },
    { "MAXILLAE", 911 },
    { "OCELLI", 912 },
    { "INFRABUCCAL", 913 },
    { "CROP", 914 },
    { "MIDGUT", 915 },
    { "TROPHALLAXIS", 916 },
    { "CASTE", 917 },
    { "LARVAE", 918 },
    { "PUPATE", 919 },
    { "CASTES", 920 },
    { "PUPAE", 921 },
    { "ECLOSE", 922 },
    { "CALLOWS", 923 },
    { "PHEROMONES", 924 },
    { "BROOD", 925 },
    { "HONEYDEW", 926 },
    { "APHIDS", 927 },
    { "BREEDERS", 928 },
    { "RECRUIT", 929 },
    { "FORAGE", 963 },
    { "FORAGING", 964 },
    { "QUEENCHAMBER", 965 },
    { "NURSERIES", 966 },
    { "EGGS", 967 },
    { "NOP", 0 }
};

/*
 * Swap the two 16-bit halves of a resource long after per-word byte swapping.
 */
void far XFlipLong(unsigned far *words)
{
    unsigned first = words[0];
    words[0] = words[1];
    words[1] = first;
}

/*
 * Swap bytes in each two-byte resource word in place; length must be even because the
 * final pair is not separately bounded.
 */
void far FlipWords(unsigned char far *bytes, long length)
{
    long i;
    unsigned char saved;

    for (i = 0L; i < length; i += 2L) {
        saved = bytes[i];
        bytes[i] = bytes[i + 1L];
        bytes[i + 1L] = saved;
    }
}

void far DisplayCard(int card);

/*
 * Redraw the retained information card when content flag 2 is set.
 */
void far win_DrawInfoWindow(unsigned char flags)
{
    if (flags & 2)
        DisplayCard(cardNumber);
}

extern unsigned int far strlen(char far *s);
extern void far font_SetFont(int font);
extern int far font_FontHeight(void);
extern void far Punt(char far *format, ...);
extern char far * far strncpy(char far *, char far *, unsigned int);
extern int far WinPrintf(char far *format, ...);
extern void far font_PrintStr(int x, int y, char far *text);
extern char far * far strcpy(char far *dst, char far *src);
extern unsigned char near _ctype[];
extern int far strcmp(char far *a, char far *b);
extern int far font_CharWidth(int c);

/*
 * Wrap resource text using two style-selected fonts and draw within the requested line
 * range; optionally record recognized styled phrases as clickable popup rectangles.
 */
void far win_PrintStyleTextInRect(char far *text, int far *styl, struct Rect far *rect,
                                  int firstLine, int font1, int font2, int record)
{
    char buf[120];
    int n;
    int idx;
    int scan, wordWidth;
    int x;
    int brk;
    int done;
    int w;
    int line;
    int maxLines;
    int lineH;
    int y;
    int width;
    int len;
    int pos;
    int start;
    int styleIdx;
    struct StyleRun far *styles;

    styleIdx = 0;
    pos = 0;
    styles = styl ? (struct StyleRun far *)(styl + 1) : 0;
    len = strlen(text);
    width = rect->right - rect->left;
    y = rect->top + 4;
    font_SetFont(font1);
    lineH = font_FontHeight();
    font_SetFont(font2);
    if (font_FontHeight() > lineH)
        lineH = font_FontHeight();
    maxLines = (rect->bottom - rect->top) / lineH;
    if (record)
        textCount = 0;
    if (styl && styles->face == 0x100)
        font_SetFont(font2);
    else
        font_SetFont(font1);
    for (line = 0; len > pos && line < firstLine + maxLines; line++) {
        w = 0;
        done = 0;
        brk = 0;
        start = pos;
        x = rect->left + 1;
        while (width > w && done == 0) {
            if (styl)
                if (*styl > styleIdx + 1)
                    if (styles[styleIdx + 1].pos <= (long)pos) {
                        wordWidth = w;
                        for (scan = pos; scan < len && text[scan] != ' ' &&
                             text[scan] != '\n' && text[scan] != '\r';)
                            wordWidth += font_CharWidth(text[scan++]);
                        if (wordWidth < width) {
                            styleIdx++;
                            n = pos - start;
                            if (n > 0) {
                                if (n > 110)
                                    Punt("len = %d", n);
                                strncpy(buf, &text[start], n);
                                buf[n] = 0;
                                font_PrintStr(x, y, buf);
                                if (record && styles[styleIdx - 1].face == 0x100) {
                                    idx = 0;
                                    while (buf[idx] == ' ')
                                        strcpy(buf + idx, buf + idx + 1);
                                    for (; buf[idx]; idx++)
                                        if ((_ctype + 1)[buf[idx]] & 2)
                                            buf[idx] -= 0x20;
                                    for (idx = 0; textResources[idx].id != 0; idx++)
                                        if (strcmp(buf, textResources[idx].name) == 0)
                                            break;
                                    if (textResources[idx].id != 0) {
                                        textLinks[textCount].r.left = x;
                                        textLinks[textCount].r.right = rect->left + w;
                                        textLinks[textCount].r.top = y;
                                        textLinks[textCount].r.bottom = y + lineH;
                                        textLinks[textCount].id = textResources[idx].id;
                                        textCount++;
                                    } else {
                                        WinPrintf("\nERROR: Cannot file text rez(%s)\n", buf);
                                    }
                                }
                            }
                            x = rect->left + w + 1;
                            if (styles[styleIdx].face == 0x100)
                                font_SetFont(font2);
                            else
                                font_SetFont(font1);
                            start = pos;
                        } else {
                            done = 1;
                            pos--;
                        }
                    }
            if (!done) {
                w += font_CharWidth(text[pos]);
                if (w < width) {
                    switch (text[pos]) {
                    case 0:
                    case '\n':
                    case '\r':
                        done = 1;
                    case ' ':
                    case '(':
                    case '[':
                    case '{':
                        brk = pos;
                        break;
                    case '!':
                    case ')':
                    case ',':
                    case '-':
                    case '.':
                    case '?':
                    case ']':
                    case '}':
                        brk = pos + 1;
                        break;
                    }
                }
                pos++;
            }
        }
        if (brk != 0) {
            pos = brk;
            if (pos < start)
                start = pos;
        }
        if (line >= firstLine)
            if ((n = pos - start) > 0) {
                strncpy(buf, &text[start], n);
                buf[n] = 0;
                font_PrintStr(x, y, buf);
            }
        while (text[pos] == ' ')
            pos++;
        if (text[pos] == '\n' || text[pos] == '\r')
            pos++;
        y += lineH;
    }
}

extern unsigned far db_LoadObject(int, int, int);
extern char far * far mem_Lock(unsigned);

/*
 * Measure wrapped resource text height in pixels using the greater of the two font heights
 * and style-run face selection.
 */
int far win_GetStyleTextHeight(char far *text, int far *styl, int width, int font1, int font2)
{
    int w;
    int pos;
    int brk;
    int done;
    int lineH;
    int lines;
    int styleIdx;
    int len;
    struct StyleRun far *styles;

    styleIdx = 0;
    pos = 0;
    lines = 0;
    styles = styl ? (struct StyleRun far *)(styl + 1) : 0;
    len = strlen(text);
    font_SetFont(font1);
    lineH = font_FontHeight();
    font_SetFont(font2);
    if (font_FontHeight() > lineH)
        lineH = font_FontHeight();
    if (styl) {
        if (styles->face == 0x100)
            font_SetFont(font2);
        else
            font_SetFont(font1);
    } else
        font_SetFont(font1);
    while (pos < len) {
        w = 0;
        done = 0;
        brk = 0;
        while (w < width && done == 0) {
            if (styl)
                if (styleIdx + 1 < *styl && styles[styleIdx + 1].pos <= (long)pos) {
                    styleIdx++;
                    if (styles[styleIdx].face == 0x100)
                        font_SetFont(font2);
                    else
                        font_SetFont(font1);
                }
            w += font_CharWidth(text[pos]);
            if (w < width) {
                switch (text[pos]) {
                case 0:
                case '\n':
                case '\r':
                    done = 1;
                case ' ':
                case '(':
                case '[':
                case '{':
                    brk = pos;
                    break;
                case '!':
                case ')':
                case ',':
                case '-':
                case '.':
                case '?':
                case ']':
                case '}':
                    brk = pos + 1;
                    break;
                }
            }
            pos++;
        }
        if (brk != 0)
            pos = brk;
        while (text[pos] == ' ')
            pos++;
        if (text[pos] == '\n' || text[pos] == '\r')
            pos++;
        lines++;
    }
    return lines * lineH;
}

extern void far win_SetObjFormatStr(int obj, char far *text);
extern void far mem_Unlock(unsigned);
extern void far db_ReleaseHandle(unsigned);
extern void far db_PurgeObject(int object, int kind);
extern void far win_DrawTitle(int obj);
extern void far win_GetObjRect(int obj, struct Rect far *rect);
extern void far clip_SetWin(int win);
extern void far clip_SubInclude(struct Rect far *rect);
extern unsigned far db_GetObjectSize(int, int);
extern void far win_SetColorFromObjNum(int obj);
extern void far * far memcpy(void far *, const void far *, unsigned int);
extern int far win_DrawBitMap(int x, int y, int id);
extern void far * far memchr(void far *, int, unsigned int);
extern void far * far memmove(void far *, void far *, unsigned int);

struct PicRec {
    int id;
    int top;
    int left;
    int bottom;
    int right;
    int nLinks;
};

struct TextRec {
    struct Rect r;
    int nFrames;
};

/* Read the title, picture links and styled text frames of a card. */
void far DisplayCard(int card)
{
    long size;
    unsigned h1, h2;
    int at;
    char far *p;
    char far *q;
    char far *cur;
    char far *base;
    long off;
    struct PicRec pic;
    struct Rect r;
    char hdr[4];
    struct TextRec tr;
    int k;
    int i;
    int t;
    int rez;
    unsigned hText, hStyl;
    int far *styl;
    char far *text;
    int tlen;
    struct StyleRun far *styles;
    char far *nul;

    off = 4;
    cardNumber = card;
    h1 = db_LoadObject(card, 0x11, 1);
    if (h1 == 0) {
        WinPrintf("Card Resource not found.\n");
        return;
    }
    base = mem_Lock(h1);
    h2 = db_LoadObject(card, 0x13, 1);
    if (h2 != 0) {
        p = mem_Lock(h2);
        for (cur = p; *cur; cur++)
            if (*cur == '_')
                *cur = ' ';
        win_SetObjFormatStr(OBJ_INFO_TITLE, p);
        mem_Unlock(h2);
        db_ReleaseHandle(h2);
        win_DrawTitle(OBJ_INFO_TITLE);
    }
    win_GetObjRect(OBJ_INFO_CONTENT, &r);
    clip_SetWin(WIN_INFO);
    clip_SubInclude(&r);
    size = db_GetObjectSize(card, 0x11);
    WinPrintf("Card: %u %ld\n", card, size);
    win_SetColorFromObjNum(OBJ_INFO_CONTENT);
    pictureCount = 0;
    while (off + 4 < size) {
        memcpy(hdr, &base[off], 4);
        off += 4;
        switch (hdr[0]) {
        case 'P':
            if (hdr[1] != 'I' || hdr[2] != 'C' || hdr[3] != 'T')
                break;
            memcpy(&pic, &base[off], 12);
            off += 12;
            FlipWords((unsigned char far *)&pic, 12);
            win_DrawBitMap(pic.left + r.left, pic.top + r.top, pic.id);
            win_SetColorFromObjNum(OBJ_INFO_CONTENT);
            for (k = 0; k < pic.nLinks; k++) {
                memcpy(&pictureLinks[pictureCount], &base[off], 10);
                off += 10;
                FlipWords((unsigned char far *)&pictureLinks[pictureCount], 10);
                t = pictureLinks[pictureCount].r.left;
                pictureLinks[pictureCount].r.left = pictureLinks[pictureCount].r.top;
                pictureLinks[pictureCount].r.top = t;
                t = pictureLinks[pictureCount].r.right;
                pictureLinks[pictureCount].r.right = pictureLinks[pictureCount].r.bottom;
                pictureLinks[pictureCount].r.bottom = t;
                pictureCount++;
            }
            break;
        case 'T':
            if (hdr[1] != 'E' || hdr[2] != 'X' || hdr[3] != 'T')
                break;
            memcpy(&tr, &base[off], 10);
            off += 10;
            FlipWords((unsigned char far *)&tr, 10);
            for (k = 0; k < tr.nFrames; k++) {
                memcpy(&rez, &base[off], 2);
                off += 2;
                FlipWords((unsigned char far *)&rez, 2);
                t = tr.r.left;
                tr.r.left = tr.r.top;
                tr.r.top = t;
                t = tr.r.right;
                tr.r.right = tr.r.bottom;
                tr.r.bottom = t;
                hText = db_LoadObject(rez, 10, 1);
                if (hText == 0)
                    continue;
                text = mem_Lock(hText);
                hStyl = db_LoadObject(rez, 0x15, 1);
                if (hStyl != 0) {
                    styl = (int far *)mem_Lock(hStyl);
                    FlipWords((unsigned char far *)styl, db_GetObjectSize(rez, 0x15));
                    styles = styl ? (struct StyleRun far *)(styl + 1) : 0;
                    for (k = 0; k < *styl; k++)
                        XFlipLong((unsigned far *)&styles[k]);
                } else {
                    styl = 0;
                    styles = 0;
                }
                tlen = db_GetObjectSize(rez, 10);
                while ((nul = memchr(text, 0, tlen - 4)) != 0) {
                    at = nul - text;
                    q = nul;
                    while (*q < ' ' && at < tlen - 4) {
                        q++;
                        at++;
                    }
                    memmove(nul, q, tlen - at);
                    if (styl) {
                        for (i = 0; i < *styl; i++)
                            if (styles[i].pos >= at)
                                styles[i].pos -= q - nul;
                    }
                    tlen += nul - q;
                }
                tr.r.left += r.left;
                tr.r.top += r.top;
                tr.r.right += r.left;
                tr.r.bottom += r.top;
                win_PrintStyleTextInRect(text, styl, &tr.r, 0, 2, 5, 1);
                font_SetFont(0);
                if (hStyl != 0) {
                    mem_Unlock(hStyl);
                    db_PurgeObject(rez, 0x15);
                }
                mem_Unlock(hText);
                db_PurgeObject(rez, 10);
            }
            break;
        default:
            WinPrintf("Unknown Resource.\n");
            off = size;
            break;
        }
    }
    mem_Unlock(h1);
    db_ReleaseHandle(h1);
}

extern int far win_IsWinOpen(int win);
extern void far win_Open(int win);

void far OpenInfoWindow(void)
{
    if (win_IsWinOpen(WIN_INFO) == 0) {
        cardNumber = 0x80;
        history[0] = 0x80;
        current = 0;
    }
    win_Open(WIN_INFO);
}

extern void far clip_Push(void);
extern int far StillDown(void);
extern int far win_Events(void);
extern int far MyGetTopWindow(int);
extern int near win_hwnd[], near rootWnd, near hInst, near clipWind, near clipDC;
static int far popup = 0;
extern int far pascal GetSystemMetrics(int);
extern void far pascal GetWindowRect(int, struct Rect far *);
extern void far pascal GetClientRect(int, struct Rect far *);
extern int far pascal SetWindowPos(int,int,int,int,int,int,unsigned);
extern int far pascal ShowWindow(int,int);
extern int far pascal CreateWindow(char far *,char far *,unsigned long,int,int,int,int,int,int,int,void far *);
extern int far pascal SetProp(int,char far *,int);
extern int far pascal BringWindowToTop(int);
extern void far pascal UpdateWindow(int);
extern int far pascal InvalidateRect(int,struct Rect far *,int);
extern int far pascal GetDC(int);
extern int far pascal ReleaseDC(int,int);
extern int far pascal GetStockObject(int);
extern int far pascal FillRect(int,struct Rect far *,int);

#define INFO_WND win_hwnd[WIN_INFO >> 8]
#define BORDER_X (GetSystemMetrics(7) + 4)
#define BORDER_Y (GetSystemMetrics(8) + 4)

void far PopUpInfoWindow(int x, int top, int bottom, int rez)
{
    int k;
    int halfW;
    int winH;
    int far *styl;
    struct StyleRun far *styles;
    struct Rect wr;
    struct Rect box;
    struct Rect frame;
    struct Rect root, info, client;
    int height;
    unsigned hText, hStyl;
    char far *text;

    top -= 4;
    bottom += 4;
    win_GetObjRect(OBJ_INFO_CONTENT, &wr);
    clip_Push();
    clip_SubInclude(&wr);
    halfW = (wr.right - wr.left) / 2;
    winH = wr.bottom - wr.top;
    box.left = wr.left - halfW / 2 + x;
    box.right = halfW / 2 + wr.left + x;
    if (box.left < wr.left + 4) {
        box.left = wr.left + 4;
        box.right = box.left + halfW + 8;
    }
    if (box.right > wr.right - 4) {
        box.right = wr.right - 4;
        box.left = box.right - halfW - 8;
    }
    WinPrintf("PopUpInfoWindow(%d)\n", rez);
    hText = db_LoadObject(rez, 10, 1);
    if (hText != 0) {
        text = mem_Lock(hText);
        styl = 0;
        hStyl = db_LoadObject(rez, 0x15, 1);
        if (hStyl != 0) {
            styl = (int far *)mem_Lock(hStyl);
            FlipWords((unsigned char far *)styl, db_GetObjectSize(rez, 0x15));
            styles = styl ? (struct StyleRun far *)(styl + 1) : 0;
            for (k = 0; k < *styl; k++)
                XFlipLong((unsigned far *)&styles[k]);
        }
        height = win_GetStyleTextHeight(text, styl, halfW, 2, 5) + 5;
        if (height + bottom > winH - 10) {
            box.top = wr.top - height + top;
            box.bottom = wr.top + top;
        } else {
            box.top = wr.top + bottom;
            box.bottom = bottom + height + wr.top;
        }
        frame = box;
        frame.left -= BORDER_X;
        frame.right += BORDER_X;
        frame.top -= BORDER_Y;
        frame.bottom += BORDER_Y;
        if (frame.top < wr.top) {
            frame.top = wr.top;
            frame.bottom = height + frame.top + 2 * BORDER_Y;
        } else if (frame.bottom > wr.bottom) {
            frame.bottom = wr.bottom;
            frame.top = frame.bottom - height - 2 * BORDER_Y;
        }
        win_SetColorFromObjNum(OBJ_INFO_CONTENT);
        GetWindowRect(rootWnd, &root);
        GetWindowRect(INFO_WND, &info);
        if (popup) {
            SetWindowPos(popup, 0, frame.left + info.left - root.left,
                         frame.top + info.top - root.top + GetSystemMetrics(4),
                         frame.right - box.left, frame.bottom - frame.top, 0x20);
            ShowWindow(popup, 5);
        } else {
            popup = CreateWindow("GenericWindow", "", 0x54400000L,
                         frame.left + info.left - root.left,
                         frame.top + info.top - root.top + GetSystemMetrics(4),
                         frame.right - box.left, frame.bottom - frame.top,
                         rootWnd, 0, hInst, 0);
            SetProp(popup, "INDEX", -1);
        }
        BringWindowToTop(popup);
        UpdateWindow(popup);
        box.left = 4;
        box.right = frame.right - frame.left + box.left - 2 * BORDER_X;
        box.top = 4;
        box.bottom = frame.bottom - frame.top + box.top - 2 * BORDER_Y;
        clipWind = popup;
        clipDC = GetDC(clipWind);
        GetClientRect(popup, &client);
        FillRect(clipDC, &client, GetStockObject(0));
        win_PrintStyleTextInRect(text, styl, &box, 0, 2, 5, 0);
        ReleaseDC(clipWind, clipDC);
        clipDC = clipWind = 0;
        if (hStyl != 0) {
            mem_Unlock(hStyl);
            db_PurgeObject(rez, 0x15);
        }
        mem_Unlock(hText);
        db_ReleaseHandle(hText);
    }
    while (StillDown()) {
        win_Events();
        if (MyGetTopWindow(rootWnd) != popup)
            BringWindowToTop(popup);
    }
    if (popup) {
        ShowWindow(popup, 0);
        BringWindowToTop(INFO_WND);
    }
}

extern int far PointInRect(struct Point far *pt, struct Rect far *rect);

/*
 * Resolve picture/text link hit rectangles to card navigation, back history or a held
 * explanatory popup; maintain the 16-slot browsing history.
 */
void far ProcInfoEvent(struct Event far *ev)
{
    struct Rect wr;
    struct Point pt;
    int i;
    int found;
    int prev;

    win_GetObjRect(OBJ_INFO_CONTENT, &wr);
    if (ev->code != OBJ_INFO_CONTENT)
        return;
    found = i = 0;
    pt.x = ev->h - wr.left;
    pt.y = ev->v - wr.top;
    for (; i < pictureCount && found == 0; i++) {
        if (PointInRect(&pt, &pictureLinks[i].r)) {
            if (pictureLinks[i].id == 1) {
                prev = history[(current - 1) & 0xf];
                if (prev) {
                    cardNumber = prev;
                    InvalidateRect(INFO_WND, 0, 1);
                    UpdateWindow(INFO_WND);
                    current--;
                }
            } else if (pictureLinks[i].id > 0) {
                history[++current & 0xf] = pictureLinks[i].id;
                cardNumber = pictureLinks[i].id;
                history[(current + 1) & 0xf] = 0;
                InvalidateRect(INFO_WND, 0, 1);
                UpdateWindow(INFO_WND);
            } else {
                PopUpInfoWindow((pictureLinks[i].r.right - pictureLinks[i].r.left) / 2 + pictureLinks[i].r.left,
                                pictureLinks[i].r.top, pictureLinks[i].r.bottom, -pictureLinks[i].id);
            }
            found = 1;
        }
    }
    pt = *(struct Point far *)&ev->h;
    for (i = 0; i < textCount && found == 0; i++) {
        if (PointInRect(&pt, &textLinks[i].r)) {
            PopUpInfoWindow((textLinks[i].r.right - textLinks[i].r.left) / 2 + textLinks[i].r.left - wr.left,
                            textLinks[i].r.top - wr.top, textLinks[i].r.bottom - wr.top, textLinks[i].id);
            found = 1;
        }
    }
}
