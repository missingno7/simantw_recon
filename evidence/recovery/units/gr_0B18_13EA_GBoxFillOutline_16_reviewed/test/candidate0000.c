struct Rect { int left, top, right, bottom; };
struct PackHdr {
    int type;
    unsigned char depth;
    char pad3;
    int x4, x6;
    unsigned width, height;
};
extern int near _foreColor;
extern int near _backColor;
extern signed char near displayType;
extern unsigned int far mem_Alloc(unsigned long, int, char far *);
extern void far *mem_Lock(unsigned int);
extern int far mem_Unlock(unsigned int);
extern void far mem_Free(unsigned int);
extern void far *mem_malloc(unsigned, char far *);
extern void far UnpackInit(void far *, unsigned);
extern int far Unpack(void far *, unsigned);
void far GBoxFill(int, int, int, int, int);
void far GPatBox(int, int, int, int, int);
void far GInvBox(int, int, int, int);
void far GSetAttrib(int, int, int);
void far GBoxOutline(int, int, int, int, int);
void far GPutPicS(int, int, void far *, int, int, int);
int far GPicSize(int, int, int, int);
int far GImgSize(int, int, int, int);

void far GBoxFillOutline(int left, int top, int right, int bottom, int width)
{
    GBoxFill(left, top, right, bottom, _backColor);
    GBoxOutline(left, top, right, bottom, width);
}

void far GTextBox(int left, int top, int right, int bottom, int color)
{
    GBoxFill(left << 3, top, right << 3, bottom + 1, color);
}

void far GRectChecker(struct Rect far *r)
{
    GPatBox(r->left, r->top, r->right, r->bottom, ((_foreColor >> 8) + 0x10) << 8 | 0x20);
}

void far GCheckerBox(int left, int top, int right, int bottom)
{
    GPatBox(left, top, right, bottom, ((_foreColor >> 8) + 0x10) << 8 | 0x20);
}

void far GBoxOutline(int left, int top, int right, int bottom, int width)
{
    if (width) {
        GBoxFill(left + width, top + width - 1, right - width - 1, top, _foreColor);
        GBoxFill(left + width, bottom - width, right - width - 1, bottom - 1, _foreColor);
        GBoxFill(left + width - 1, top, left, bottom - 1, _foreColor);
        GBoxFill(right - 1, top, right - width, bottom - 1, _foreColor);
    }
}

void far GRectPartialOutline(struct Rect far *r, int width, char sides, int color)
{
    if (width == 0)
        return;
    if (!r) return;
    if (sides & 2)
        GBoxFill(r->left + width, r->top + width, r->right - width, r->top, color);
    if (sides & 8)
        GBoxFill(r->left + width, r->bottom - width, r->right - width, r->bottom, color);
    if (sides & 1)
        GBoxFill(r->left + width, r->top, r->left, r->bottom, color);
    if (sides & 4)
        GBoxFill(r->right, r->top, r->right - width, r->bottom, color);
}

void far GInvOutline(int left, int top, int right, int bottom, int width)
{
    if (width) {
        GInvBox(left + width, top + width - 1, right - width - 1, top);
        GInvBox(left + width, bottom - width, right - width - 1, bottom - 1);
        GInvBox(left + width - 1, top, left, bottom - 1);
        GInvBox(right - 1, top, right - width, bottom - 1);
    }
}

void far GRectInvOutline(struct Rect far *r, int width)
{
    if (!r) return;
    GInvOutline(r->left, r->top, r->right, r->bottom, width);
}

void far GRectInv(struct Rect far *r)
{
    if (!r) return;
    GInvBox(r->left, r->top, r->right, r->bottom);
}

void far GRectOutline(struct Rect far *r, int width)
{
    if (!r) return;
    GBoxOutline(r->left, r->top, r->right, r->bottom, width);
}

void far GRectFill(struct Rect far *r, int color)
{
    if (!r) return;
    GBoxFill(r->left, r->top, r->right, r->bottom, color);
}

void far GRectFillOutline(struct Rect far *r, int width)
{
    if (!r) return;
    GBoxFill(r->left, r->top, r->right, r->bottom, _backColor);
    GBoxOutline(r->left, r->top, r->right, r->bottom, width);
}

void far GPutPacked(int x, int y, char far *pic)
{
    int row;
    int len;
    int saveLen;
    int rem;
    int right;
    int far *save;
    int far *buf;
    unsigned h;
    struct PackHdr hdr;

    UnpackInit(pic + 4, *(int far *)(pic + 2));
    Unpack((char far *)&hdr, 12);
    rem = hdr.height & 7;
    hdr.height &= ~7;
    row = 0;
    if (hdr.depth & 0x80)
        len = (((hdr.depth & 0x7f) * hdr.width + 31) & ~31U) >> 3;
    else if ((hdr.depth & 0x7f) != 4 && (hdr.depth & 0x7f) != 8)
        len = GImgSize(0, 0, hdr.width - 1, 0) - 4;
    else
        len = GPicSize(0, 0, hdr.width - 1, 0) - 4;
    if (hdr.type == 3) {
        right = (hdr.width + x + 15) & ~7;
        len = GImgSize(x, 0, right - 1, 1) - 4;
        h = mem_Alloc(((long)len << 3) + 4, 1, "PutPackedBuf");
        save = (int far *)mem_malloc((saveLen << 3) + 4, "GPutPacked");
        buf = (int far *)mem_Lock(h);
        buf[0] = hdr.width;
        buf[1] = 8;
        save[0] = hdr.width;
        save[1] = 8;
    } else {
        h = mem_Alloc(((long)len << 3) + 4, 1, "PutPackedBuf");
        buf = (int far *)mem_Lock(h);
    }
    for (; row < hdr.height; row += 8) {
        if (!Unpack((char far *)(buf + 2), len << 3))
            break;
        if (hdr.type == 0) {
            if (!(hdr.depth & 0x80))
                GPutPicS(x, y, buf + 2, hdr.width, 8, !(hdr.depth & 0x80));
            else
                GPutPicS(x, y + hdr.height - row + rem - 8, buf + 2, hdr.width, 8, !(hdr.depth & 0x80));
        } else if (hdr.type == 3) {
            if (!(hdr.depth & 0x80))
                y += 8;
            continue;
        }
        if (!(hdr.depth & 0x80))
            y += 8;
    }
    if (rem) {
        Unpack((char far *)(buf + 2), len * rem);
        if (hdr.type == 0)
            GPutPicS(x, y, buf + 2, hdr.width, rem, !(hdr.depth & 0x80));
        else if (hdr.type == 3) {
            mem_Unlock(h);
            mem_Free(h);
            return;
        }
    }
    mem_Unlock(h);
    mem_Free(h);
}

void far GMixedFill(struct Rect far *r, int fore, int back)
{
    if (displayType & 1) {
        if ((fore ^ back) & 0xf0) {
            GSetAttrib(fore, back, 0x20);
            GRectChecker(r);
        } else
            GRectFill(r, fore);
    } else if (back != fore) {
        GSetAttrib(fore, back, 0x20);
        GRectChecker(r);
    } else
        GRectFill(r, fore);
}

void far GMixedFillBox(int left, int top, int right, int bottom, int fore, int back)
{
    if (fore != back) {
        GSetAttrib(fore, back, 0x20);
        GCheckerBox(left, top, right, bottom);
        return;
    }
    GBoxFill(left, top, right, bottom, fore);
}

void far GRectPartialMixedOutline(struct Rect far *r, int width, char sides, int fore, int back)
{
    if (width == 0)
        return;
    if (back == fore || (displayType & 1)) {
        GRectPartialOutline(r, width, sides, fore);
        return;
    }
    GSetAttrib(fore, back, 0x20);
    if (sides & 2)
        GCheckerBox(r->left + width, r->top + width, r->right - width, r->top);
    if (sides & 8)
        GCheckerBox(r->left + width, r->bottom - width, r->right - width, r->bottom);
    if (sides & 1)
        GCheckerBox(r->left + width, r->top, r->left, r->bottom);
    if (sides & 4)
        GCheckerBox(r->right, r->top, r->right - width, r->bottom);
}
