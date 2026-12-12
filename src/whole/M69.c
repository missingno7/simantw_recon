typedef unsigned Handle;

struct Rect {
    int left;
    int top;
    int right;
    int bottom;
};

struct Size {
    int w;
    int h;
};

struct AnimObj {
    char show;
    char drawn;
    char wasDrawn;
    char dirty;
    char moved;
    char remove;
    struct Rect old;
    struct Rect rect;
    int x;
    int y;
    int w;
    int h;
    unsigned size;
    int id;
    Handle buf;
    int pri;
    int pic;
    char far *bufp;
};

struct AnimSet {
    int count;
    Handle objs;
    int max;
    int nextId;
};

struct Picture {
    int type;
    unsigned char depth;
    char reserved[5];
    int width, height;
};
extern char far * far mem_Lock(Handle);
extern int far mem_Unlock(Handle);
extern unsigned long far mem_Size(Handle);
extern Handle far mem_Realloc(Handle, unsigned long, int);
extern Handle far mem_Alloc(unsigned long, int, char far *);
extern void far mem_Free(Handle);
extern void far *memmove(void far *, void far *, unsigned);
extern void far WinPrintf(char far *, ...);
extern void far Punt(char far *, ...);
extern int far sprintf(char far *, char far *, ...);
extern int far pascal MessageBox(int, char far *, char far *, unsigned);
extern int far pascal InvalidateRect(int, struct Rect far *, int);
extern int far pascal UpdateWindow(int);
extern int near rootWnd;
extern int near win_hwnd[];
extern char near displayType;
extern struct AnimObj far * far lastAddedPtr;
extern struct Picture far * far yardBalloonPtr;
extern void far gr_BitMapSize(struct Size far *, int);
extern void far pascal PROFSTART(void);
extern void far pascal PROFSTOP(void);
extern void far ConvertMaskBitmap2(char far *, char far *, int, int, int, int, int, int);
extern void far CopyMaskBitmap2(char far *, char far *, int, int, int, int, int, int);
extern void far CopyMonoMaskBitmap(char far *, char far *, int, int, int, int, int, int);
extern void far DrawBitMapToBuffer(char far *, int, int, int, int, int, int far *, int far *);
void far gr_GetFromBuf(int, int, char far *, int, int, char far *, int, int);
void far gr_PutToBuf(int, int, char far *, int, int, char far *, int, int);

void far hanim_PrintSet(Handle h, char far *name)
{
    WinPrintf("JunkRoutine: hanim_PrintSet\n");
}

static struct AnimSet far * far anim_lock_render_buffers(Handle h)
{
    struct AnimSet far *set;
    struct AnimObj far *obj;
    int i;

    set = (struct AnimSet far *)mem_Lock(h);
    obj = (struct AnimObj far *)mem_Lock(set->objs);
    for (i = 0; i < set->count; i++, obj++) {
        obj->bufp = mem_Lock(obj->buf);
        if (mem_Size(obj->buf) < obj->size * 3)
            Punt("Buffer in set too small!!");
    }
    mem_Unlock(set->objs);
    return set;
}

static void far anim_unlock_render_buffers(Handle h)
{
    struct AnimSet far *set;
    struct AnimObj far *obj;
    int i;

    set = (struct AnimSet far *)mem_Lock(h);
    obj = (struct AnimObj far *)mem_Lock(set->objs);
    for (i = 0; i < set->count; i++, obj++)
        mem_Unlock(obj->buf);
    mem_Unlock(set->objs);
    mem_Unlock(h);
    mem_Unlock(h);
}

static void far anim_capture_screen_rect(struct Rect far *r, char far *buf)
{
    WinPrintf("JunkRoutine: hamin_GetBackground\n");
}

static void far anim_compose_object_range(struct AnimObj far *obj, int from, int to, int which,
                                          struct Rect far *clip, char far *save)
{
    WinPrintf("hanim_CopyObjIntersections: copyRectRtn\n");
}

struct AnimObj far * far _hanim_FindObject(struct AnimObj far *obj, int far *count, int id, int far *index)
{
    int i;

    for (i = 0; i < *count; i++, obj++) {
        if (obj->id == id) {
            *index = i;
            return obj;
        }
    }
    return 0L;
}

int far hanim_AddAnimObject(Handle h, int x, int y, int pic, int pri)
{
    struct AnimSet far *set;
    Handle objsH;
    struct AnimObj far *found;
    struct AnimObj far *objs;
    struct AnimObj far *obj;
    int i;
    int n;
    int id;
    struct Size size;
    int right;
    int max;

    set = (struct AnimSet far *)mem_Lock(h);
    objsH = set->objs;
    n = set->count;
    if (set->max == n) {
        max = n + 2;
        set->max = max;
        set->objs = mem_Realloc(objsH, (unsigned long)(max * sizeof(struct AnimObj)), 1);
        objsH = set->objs;
    }
    objs = (struct AnimObj far *)mem_Lock(objsH);
    do {
        id = set->nextId & 0x7fff;
        set->nextId++;
        found = _hanim_FindObject(objs, &set->count, id, &i);
    } while (found);
    if (pic >= 30000) {
        size.w = yardBalloonPtr->width;
        size.h = yardBalloonPtr->height;
    } else
        gr_BitMapSize(&size, pic);
    if (pri == -1)
        pri = y + size.h;
    obj = objs;
    for (i = 0; n > i; i++, obj++)
        if (obj->pri > pri)
            break;
    if (n != i)
        memmove(obj + 1, obj, (n - i) * sizeof(struct AnimObj));
    set->count++;
    lastAddedPtr = obj;
    obj->show = obj->dirty = 1;
    obj->remove = obj->drawn = obj->moved = 0;
    obj->pri = pri;
    obj->w = size.w;
    obj->h = size.h;
    obj->x = x;
    obj->y = y;
    obj->id = id;
    x &= ~7;
    obj->rect.left = x;
    right = (x + 15 + size.w) & ~7;
    obj->rect.right = right;
    obj->rect.top = y;
    obj->rect.bottom = y + size.h;
    obj->old.left = obj->old.right = obj->old.bottom = obj->old.top = -1;
    if (displayType & 1)
        obj->size = (right - x) / 8 * size.h + 4;
    else if (displayType == 2)
        obj->size = (right - x) / 2 * size.h + 4;
    else
        obj->size = ((right - x) / 8 * size.h + 1) * 4;
    obj->pic = pic;
    obj->buf = mem_Alloc(obj->size * 3, 1, "animbufs");
    mem_Unlock(objsH);
    mem_Unlock(h);
    return id;
}

void far hanim_RemoveAnimObject(Handle h, int id, char far *name)
{
    char message[256];
    struct AnimSet far *set;
    struct AnimObj far *obj;
    int i;

    set = (struct AnimSet far *)mem_Lock(h);
    obj = (struct AnimObj far *)mem_Lock(set->objs);
    obj = _hanim_FindObject(obj, &set->count, id, &i);
    if (!obj) {
        sprintf(message, "hanim_RemoveAnimObject object not found(%s)(%u)", name, id);
        MessageBox(rootWnd, message, "SimAnt Internal Error", 0x1010);
    } else {
        obj->remove = 1;
        obj->show = 0;
        for (; i < set->count; i++, obj++)
            obj->dirty = 1;
    }
    mem_Unlock(set->objs);
    mem_Unlock(h);
}

void far hanim_RemoveAllAnimObjects(Handle h)
{
    struct AnimSet far *set;
    struct AnimObj far *obj;
    int i;

    set = (struct AnimSet far *)mem_Lock(h);
    obj = (struct AnimObj far *)mem_Lock(set->objs);
    for (i = 0; i < set->count; i++, obj++) {
        obj->remove = obj->dirty = 1;
        obj->show = 0;
    }
    mem_Unlock(set->objs);
    mem_Unlock(h);
}

void far hanim_ActuallyRemoveAnimObjects(Handle h)
{
    struct AnimSet far *set;
    struct AnimObj far *objs;
    struct AnimObj far *obj;
    struct AnimObj far *p;
    int n;
    int i;
    int j;

    set = (struct AnimSet far *)mem_Lock(h);
    objs = (struct AnimObj far *)mem_Lock(set->objs);
    n = set->count;
    obj = objs + n - 1;
    for (i = n - 1; i >= 0; i--, obj--) {
        if (obj->remove) {
            mem_Free(obj->buf);
            n--;
            if (n != i) {
                memmove(obj, obj + 1, (n - i) * sizeof(struct AnimObj));
                for (p = obj, j = i; j < n; j++, p++)
                    p->dirty = 1;
                obj++;
            }
        }
    }
    set->count = n;
    mem_Unlock(set->objs);
    mem_Unlock(h);
}

void far hanim_HideObject(Handle h, int id)
{
    struct AnimSet far *set;
    struct AnimObj far *obj;
    int i;

    set = (struct AnimSet far *)mem_Lock(h);
    obj = (struct AnimObj far *)mem_Lock(set->objs);
    obj = _hanim_FindObject(obj, &set->count, id, &i);
    if (!obj)
        Punt("anim_hide object not found");
    obj->show = 0;
    mem_Unlock(set->objs);
    mem_Unlock(h);
}

void far hanim_ShowObject(Handle h, int id)
{
    struct AnimSet far *set;
    struct AnimObj far *obj;
    int i;

    set = (struct AnimSet far *)mem_Lock(h);
    obj = (struct AnimObj far *)mem_Lock(set->objs);
    obj = _hanim_FindObject(obj, &set->count, id, &i);
    if (!obj)
        Punt("anim_hide object not found");
    obj->show = 1;
    mem_Unlock(set->objs);
    mem_Unlock(h);
}

void far hanim_SetObjectPos(int x, int y, int pic, Handle h, int id, int pri)
{

    int reinsert;
    struct AnimSet far *set;
    struct AnimObj far *objs;
    struct AnimObj far *obj;
    int i;
    int n;
    struct Size size;

    set = (struct AnimSet far *)mem_Lock(h);
    n = set->count;
    objs = (struct AnimObj far *)mem_Lock(set->objs);
    reinsert = 0;
    obj = _hanim_FindObject(objs, &set->count, id, &i);
    if (!obj) {
        MessageBox(rootWnd, "hanim_SetObjectPos object not found", "SimAnt Internal Error", 0x1010);
        mem_Unlock(set->objs);
        mem_Unlock(h);
        return;
    }
    if (x != (int)0x8000)
        obj->x = x;
    else
        x = obj->x;
    if (y != (int)0x8000)
        obj->y = y;
    else
        y = obj->y;
    if (pic == (int)0x8000)
        pic = obj->pic;
    if (pri == (int)0x8000)
        pri = obj->pri;
    if (pri == -1) {
        if (pic >= 30000) {
            size.w = yardBalloonPtr->width;
            size.h = yardBalloonPtr->height;
        } else
            gr_BitMapSize(&size, pic);
        pri = y + size.h;
    }
    if (obj->pri == pri) {
        if (obj->pic != pic) {
            obj->pic = pic;
            if (pic >= 30000) {
                size.w = yardBalloonPtr->width;
                size.h = yardBalloonPtr->height;
            } else
                gr_BitMapSize(&size, pic);
            if (reinsert || (obj->w & ~7) != (size.w & ~7) || obj->h != size.h)
                goto again;
        }
        x &= ~7;
        obj->rect.left = x;
        obj->rect.right = (x + obj->w + 15) & ~7;
        obj->rect.top = y;
        obj->rect.bottom = y + obj->h;
        obj->moved = 1;
        for (; n > i; i++, obj++)
            obj->dirty = 1;
        mem_Unlock(set->objs);
        mem_Unlock(h);
        return;
    }
again:
    mem_Unlock(set->objs);
    mem_Unlock(h);
    hanim_RemoveAnimObject(h, id, "pos");
    reinsert = hanim_AddAnimObject(h, x, y, pic, pri);
    set = (struct AnimSet far *)mem_Lock(h);
    obj = (struct AnimObj far *)mem_Lock(set->objs);
    obj = _hanim_FindObject(obj, &set->count, id, &i);
    obj->id = reinsert;
    lastAddedPtr->id = id;
    mem_Unlock(set->objs);
    mem_Unlock(h);
}

static int initialized = 0;

Handle far hanim_MakeAnimSet(void)
{
    Handle h;
    struct AnimSet far *set;

    if (!initialized) {
        initialized = 1;
    }
    h = mem_Alloc(sizeof(struct AnimSet), 1, "animHandle");
    set = (struct AnimSet far *)mem_Lock(h);
    set->max = 0;
    set->count = 0;
    set->objs = mem_Alloc(4, 1, "animobjs");
    mem_Unlock(h);
    return h;
}

void far hanim_RemoveAnimSet(Handle h)
{
    struct AnimSet far *set;
    struct AnimObj far *obj;
    int i;

    set = (struct AnimSet far *)mem_Lock(h);
    obj = (struct AnimObj far *)mem_Lock(set->objs);
    for (i = 0; i < set->count; i++, obj++)
        mem_Free(obj->buf);
    mem_Unlock(set->objs);
    mem_Free(set->objs);
    mem_Unlock(h);
    mem_Free(h);
}

void far hanim_RenderAnimSet(Handle h, int window, int left, int top,
                             char far *surface, int width, int height)
{
    struct AnimSet far *set;
    struct AnimObj far *obj;
    struct Rect update;

    int n;
    int i;

    PROFSTART();
    if (displayType & 1)
        mem_Free(mem_Alloc(6000, 1, "to flush"));
    {
        struct AnimObj far *objs;
        set = anim_lock_render_buffers(h);
        n = set->count;
        objs = (struct AnimObj far *)mem_Lock(set->objs);
        obj = objs;
        for (i = 0; i < n; i++, obj++) {
            if (obj->old.left != -1) {
                gr_PutToBuf(obj->old.left, obj->old.top, surface, width, height,
                            obj->bufp, obj->old.right, obj->old.bottom);
                if (win_hwnd[window >> 8]) {
                    update.left = obj->old.left + left - 2;
                    update.right = obj->old.right + update.left + 8;
                    update.top = obj->old.top + top - 2;
                    update.bottom = obj->old.bottom + update.top + 4;
                    InvalidateRect(win_hwnd[window >> 8], &update, 0);
                }
            }
        }
        obj = objs;
        for (i = 0; i < n; i++, obj++) {
            if (obj->show && obj->dirty) {
                gr_GetFromBuf(obj->x, obj->y, surface, width, height, obj->bufp, obj->w, obj->h);
                obj->old.left = obj->x;
                obj->old.top = obj->y;
                obj->old.right = obj->w;
                obj->old.bottom = obj->h;
            }
        }
        obj = objs;
    }
    for (i = 0; i < n; i++, obj++) {
        obj->wasDrawn = obj->drawn;
        if (obj->show) {
            int w, ht;
            if (!obj->dirty)
                continue;
            if (obj->pic >= 30000) {
                ht = yardBalloonPtr->height;
                w = yardBalloonPtr->width;
                if (!(displayType & 1)) {
                    if (!(yardBalloonPtr->depth & 0x80))
                        ConvertMaskBitmap2(surface, (char far *)((unsigned long)yardBalloonPtr + 12),
                            height, width, ht, w, obj->x, height - obj->y - ht);
                    else
                        CopyMaskBitmap2(surface, (char far *)((unsigned long)yardBalloonPtr + 12),
                            height, width, ht, w, obj->x, height - obj->y - ht);
                } else
                    CopyMonoMaskBitmap(surface, (char far *)((unsigned long)yardBalloonPtr + 12),
                        height, width, ht, w, obj->x, height - obj->y - ht);
            } else
                DrawBitMapToBuffer(surface, obj->x, obj->y, height, width, obj->pic, &ht, &w);
            if (win_hwnd[window >> 8]) {
                update.left = obj->x + left - 2;
                update.right = obj->w + update.left + 8;
                update.top = obj->y + top - 2;
                update.bottom = obj->h + update.top + 4;
                InvalidateRect(win_hwnd[window >> 8], &update, 0);
            }
            obj->drawn = 1;
        } else
            obj->drawn = 0;
    }
    if (win_hwnd[window >> 8])
        UpdateWindow(win_hwnd[window >> 8]);
    mem_Unlock(set->objs);
    anim_unlock_render_buffers(h);
    hanim_ActuallyRemoveAnimObjects(h);
    PROFSTOP();
}

void far gr_GetFromBuf(int x, int top, char far *surface, int surfaceWidth,
                        int height, char far *buffer, int width, int rows)
{
    int stride, pitch, i, j;
    if (!(displayType & 1)) {
        int i, j, pitch;
        stride = ((surfaceWidth * 4 + 31) / 32) * 4;
        pitch = (width + 1) / 2 + 3;
        for (i = 0; i < rows; i++) {
            for (j = 0; j < pitch; j++)
                (buffer + i * pitch)[j] = (surface + (height - top - i - 1) * stride + (x >> 1))[j];
        }
    } else {

        stride = ((surfaceWidth + 31) / 32) * 4;
        pitch = (width + 7) / 8;
        for (i = 0; i < rows; i++) {
            for (j = 0; j < (pitch + 1); j++)
                (buffer + i * (pitch + 1))[j] = (surface + (height - top - i - 1) * stride + (x >> 3))[j];
        }
    }
}

void far gr_PutToBuf(int x, int top, char far *surface, int surfaceWidth,
                        int height, char far *buffer, int width, int rows)
{
    int stride, pitch, i, j;
    if (!(displayType & 1)) {
        int i, j, pitch;
        stride = ((surfaceWidth * 4 + 31) / 32) * 4;
        pitch = (width + 1) / 2 + 3;
        for (i = 0; i < rows; i++) {
            for (j = 0; j < pitch; j++)
                (surface + (height - top - i - 1) * stride + (x >> 1))[j] = (buffer + i * pitch)[j];
        }
    } else {

        stride = ((surfaceWidth + 31) / 32) * 4;
        pitch = (width + 7) / 8;
        for (i = 0; i < rows; i++) {
            for (j = 0; j < (pitch + 1); j++)
                (surface + (height - top - i - 1) * stride + (x >> 3))[j] = (buffer + i * (pitch + 1))[j];
        }
    }
}
