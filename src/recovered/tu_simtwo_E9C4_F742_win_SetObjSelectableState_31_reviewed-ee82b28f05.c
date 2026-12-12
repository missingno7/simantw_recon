/* Object and group state, clipping, redrawing and hit testing. */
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

extern struct Obj far *win_ObjAddr(int);
extern int far win_IsWinOpen(int);
extern void far win_DrawObject(struct Obj *);
extern void far win_DrawObjectNum(int);
extern void far win_ClearObjArea(int);
extern void far win_DrawBitMapAtObj(struct Obj *, int);
extern int far win_DrawBitMap(int,int,int);
extern void far win_GetObjRect(int,struct Rect *);
extern void far GetMousePos(struct Pt *);
extern int near clipDC;
extern int near win_hwnd[];
extern unsigned char near monoPat;
extern void far MSClipStart(int);
extern void far MSClipEnd(void);
extern void far GSetAttrib(int,int,int);
void far win_SetGroupSelectedState(int,int,int);

struct ObjectFlags {
    unsigned visible:1, selectable:1, selected:1, autoToggle:1;
    unsigned reserved:7, selFlash:1;
};
#define OBJ_FLAG_SELECTABLE 2
#define OBJ_FLAG_EXCLUSIVE_GROUP 0x20

void far win_SetObjSelectableState(int obj, int state)
{
    unsigned char far *o;

    win_LockWin(obj);
    o = (unsigned char far *)win_ObjAddr(obj);
    ((struct ObjectFlags far *)(o + 0x24))->selectable = state;
    win_UnlockWin(obj);
}

void far win_MakeObjSelectable(int obj)
{
    win_SetObjSelectableState(obj, 1);
}

void far win_MakeObjUnselectable(int obj)
{
    win_SetObjSelectableState(obj, 0);
}

void far win_SetObjAutoToggleState(int obj, int state)
{
    unsigned char far *o;

    win_LockWin(obj);
    o = (unsigned char far *)win_ObjAddr(obj);
    ((struct ObjectFlags far *)(o + 0x24))->autoToggle = state;
    win_UnlockWin(obj);
}

void far win_MakeObjAutoToggle(int obj)
{
    win_SetObjAutoToggleState(obj, 1);
}

void far win_MakeObjUnAutoToggle(int obj)
{
    win_SetObjAutoToggleState(obj, 0);
}

void far win_SetObjSelFlashState(int obj, int state)
{
    unsigned char far *o;

    win_LockWin(obj);
    o = (unsigned char far *)win_ObjAddr(obj);
    ((struct ObjectFlags far *)(o + 0x24))->selFlash = state;
    win_UnlockWin(obj);
}

void far win_MakeObjSelFlash(int obj)
{
    win_SetObjSelFlashState(obj, 1);
}

void far win_MakeObjUnSelFlash(int obj)
{
    win_SetObjSelFlashState(obj, 0);
}

void far win_SetGroupSelectableState(int win, int group, int state)
{
    char far *w;
    int i;
    int objNum;
    unsigned char far *o;

    win_LockWin(win);
    objNum = win & 0xff00;
    w = (char far *)win_handles[win >> 8];
    for (i = 0; i < *(int far *)(w + 0xc); i++, objNum++) {
        o = ((unsigned char far * far *)(w + 0x2c))[i];
        if (o[0x20] == (unsigned char)group) {
            ((struct ObjectFlags far *)(o + 0x24))->selectable = state;
        }
    }
    win_UnlockWin(win);
}

void far win_MakeGroupSelectable(int win, int group)
{
    win_SetGroupSelectableState(win, group, 1);
}

void far win_MakeGroupUnselectable(int win, int group)
{
    win_SetGroupSelectableState(win, group, 0);
}

void far win_SetObjSelectedStateI(int objectNumber, int selected)
{
    register struct Obj far *object;
    int clipping;
    char type;

    win_LockWin(objectNumber);
    object = win_ObjAddr(objectNumber);
    if (win_IsWinOpen(objectNumber)) {
        if (((object->flags & 4) >> 2) != selected) {
            object->flags ^= (object->flags ^ (selected << 2)) & 4;
            if (object->flags & 1) {
                clipping = 0;
                if (clipDC == 0) {
                    MSClipStart(win_hwnd[objectNumber >> 8]);
                    clipping = 1;
                }
                type = object->type;
                switch (type) {
                case 0x11:
                case 5:
                    win_DrawObject(object);
                    break;
                case 0x0d:
                    GSetAttrib(_foreColor, _backColor, monoPat & 0x7f);
                    win_DrawBitMapAtObj(object, *(unsigned int far *)((unsigned char far *)object + 0x26 +
                                             ((object->flags & 4) == 0 ? 4 : 2)));
                    break;
                default:
                    GRectInv(object);
                    break;
                }
                if (clipping)
                    MSClipEnd();
            }
        } else if (object->flags & 1) {
            clipping = 0;
            if (clipDC == 0) {
                MSClipStart(win_hwnd[objectNumber >> 8]);
                clipping = 1;
            }
            if (object->type == 0x0d) {
                GSetAttrib(_foreColor, _backColor, monoPat & 0x7f);
                win_DrawBitMapAtObj(object, *(unsigned int far *)((unsigned char far *)object + 0x26 + ((object->flags & 4) == 0 ? 4 : 2)));
            }
            if (clipping)
                MSClipEnd();
        }
    } else {
        object->flags ^= (object->flags ^ (selected << 2)) & 4;
    }
    win_UnlockWin(objectNumber);
}

void far win_SetObjSelectedState(int obj, int selected)
{
    unsigned char far *o;

    win_LockWin(obj);
    o = (unsigned char far *)win_ObjAddr(obj);
    if (o[0x24] & OBJ_FLAG_EXCLUSIVE_GROUP)
        win_SetGroupSelectedState(obj, o[0x20], 0);
    win_SetObjSelectedStateI(obj, selected);
    win_UnlockWin(obj);
}

void far win_MakeObjSelected(int obj)
{
    win_SetObjSelectedState(obj, 1);
}

void far win_MakeObjUnselected(int obj)
{
    win_SetObjSelectedState(obj, 0);
}

void far win_SetGroupSelectedState(int win, int group, int selected)
{
    char far *w;
    int i;
    int objNum;

    win_LockWin(win);
    w = (char far *)win_handles[win >> 8];
    objNum = win & 0xff00;
    for (i = 0; i < *(int far *)(w + 0xc); i++, objNum++) {
        if (((unsigned char far * far *)(w + 0x2c))[i][0x20] == (unsigned char)group)
            win_SetObjSelectedStateI(objNum, selected);
    }
    win_UnlockWin(win);
}

void far win_SetGroupSelectedObj(int win, int group, int selected)
{
    char far *w;
    int i;
    int objNum;

    win_LockWin(win);
    w = (char far *)win_handles[win >> 8];
    objNum = win & 0xff00;
    for (i = 0; i < *(int far *)(w + 0xc); i++, objNum++) {
        if (((unsigned char far * far *)(w + 0x2c))[i][0x20] == (unsigned char)group) {
            if (selected == objNum)
                win_SetObjSelectedStateI(objNum, 1);
            else
                win_SetObjSelectedStateI(objNum, 0);
        }
    }
    win_UnlockWin(win);
}

void far win_MakeGroupSelected(int win, int group)
{
    win_SetGroupSelectedState(win, group, 1);
}

void far win_MakeGroupUnselected(int win, int group)
{
    win_SetGroupSelectedState(win, group, 0);
}

void far win_SetObjVisibleState(int objectNumber, int state)
{
    struct Obj far *object;
    int clipStarted;
    char type;

    object = win_ObjAddr(objectNumber);
    if ((object->flags & 1) == state)
        return;
    object->flags ^= ((object->flags & 1) ^ state) & 1;

    if (!win_IsWinOpen(objectNumber))
        return;

    if ((object->flags & 1) && (object->flags & 4)) {
        clipStarted = 0;
        if (clipDC == 0) {
            MSClipStart(win_hwnd[objectNumber >> 8]);
            clipStarted = 1;
        }

        type = object->type;
        switch (type) {
        case 0x11:
        case 5:
            win_DrawObject(object);
            break;
        case 1:
            GRectInv(object);
            break;
        case 13:
            GSetAttrib(_foreColor, _backColor, monoPat & 0x7f);
            win_DrawBitMapAtObj(object,
                                *(unsigned int far *)((unsigned char far *)object + 0x26 + ((object->flags & 4) == 0 ? 4 : 2)));
            break;
        }

        if (clipStarted)
            MSClipEnd();
    } else {
        clipStarted = 0;
        if (clipDC == 0) {
            MSClipStart(win_hwnd[objectNumber >> 8]);
            clipStarted = 1;
        }

        type = object->type;
        switch (type) {
        case 13:
            GSetAttrib(_foreColor, _backColor, monoPat & 0x7f);
            win_DrawBitMap(object->rect.left, object->rect.top,
                           *(unsigned int far *)((unsigned char far *)object + 0x26 + 4));
            break;
        }

        if (clipStarted)
            MSClipEnd();
    }
}

void far win_MakeObjVisible(int obj)
{
    win_SetObjVisibleState(obj, 1);
}

void far win_MakeObjInvisible(int obj)
{
    win_SetObjVisibleState(obj, 0);
}

void far win_SetGroupVisibleState(int win, int group, int visible)
{
    char far *w;
    int i;
    int objNum;

    win_LockWin(win);
    w = (char far *)win_handles[win >> 8];
    objNum = win;
    for (i = 0; i < *(int far *)(w + 0xc); i++, objNum++) {
        if (((unsigned char far * far *)(w + 0x2c))[i][0x20] == (unsigned char)group)
            win_SetObjVisibleState(objNum, visible);
    }
    win_UnlockWin(win);
}

void far win_MakeGroupVisible(int win, int group)
{
    win_SetGroupVisibleState(win, group, 1);
}

void far win_MakeGroupInvisible(int win, int group)
{
    win_SetGroupVisibleState(win, group, 0);
}

void far win_SetButtonBitmaps(int objectNumber, unsigned int bitmapUp,
                              unsigned int bitmapDown)
{
    struct WinButtonObject {
        unsigned char reserved[0x21];
        unsigned char objectType;
        unsigned char gap[6];
        unsigned bitmapUp, bitmapDown;
    } far *button;

    win_LockWin(objectNumber);
    button = (struct WinButtonObject far *)win_ObjAddr(objectNumber);
    if (button->objectType != 13)
        Punt("Attempt to set bitmaps on non-bm-button");
    button->bitmapUp = bitmapUp;
    button->bitmapDown = bitmapDown;
    win_UnlockWin(objectNumber);
}

void far win_DrawGroupObjects(int win, int group)
{
    char far *w;
    int i;
    int objNum;

    win_LockWin(win);
    objNum = win & 0xff00;
    w = (char far *)win_handles[win >> 8];
    for (i = 0; i < *(int far *)(w + 0xc); i++, objNum++) {
        if (((unsigned char far * far *)(w + 0x2c))[i][0x20] == (unsigned char)group)
            win_DrawObjectNum(objNum);
    }
    win_UnlockWin(win);
}

void far win_ClearGroupAreas(int win, int group)
{
    char far *w;
    int i;
    int objNum;

    win_LockWin(win);
    objNum = win & 0xff00;
    w = (char far *)win_handles[win >> 8];
    for (i = 0; i < *(int far *)(w + 0xc); i++, objNum++) {
        if (((unsigned char far * far *)(w + 0x2c))[i][0x20] == (unsigned char)group)
            win_ClearObjArea(objNum);
    }
    win_UnlockWin(win);
}

int win_IsObjSelected(int objectNumber)
{
    struct Obj far *object;
    int selected;

    win_LockWin(objectNumber);
    object = win_ObjAddr(objectNumber);
    selected = (object->flags & 4) >> 2;
    win_UnlockWin(objectNumber);
    return selected;
}

int win_IsCursorInObj(int object)
{
    struct Rect rect;
    struct Pt point;
    win_GetObjRect(object, &rect);
    GetMousePos(&point);
    return PointInRect(&point, &rect);
}
