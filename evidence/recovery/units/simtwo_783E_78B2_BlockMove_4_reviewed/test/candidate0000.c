/* Block copy, word-order conversion and terrain barriers. */
extern void far * far _fmemcpy(void far *dest, void far *src, unsigned n);

void far BlockMove(void far *src, void far *dst, unsigned n)
{
    _fmemcpy(dst, src, n);
}

extern unsigned long far mem_Size(unsigned h);
extern void far * far mem_Lock(unsigned h);
extern int far mem_Unlock(unsigned h);

void far FlipHandleWords(unsigned h)
{
    unsigned far *p;
    int n;
    int i;
    unsigned w;

    n = (int)(mem_Size(h) / 2UL);
    p = mem_Lock(h);
    for (i = 0; i < n; i++, p++) {
        w = *p;
        *p = (w >> 8) | (w << 8);
    }
    mem_Unlock(h);
}

extern int far Barrier;

void far OverlayOutsideTiles(void)
{
    Barrier = 0x50;
}

void far OverlayInsideTiles(void)
{
    Barrier = 0x90;
}
