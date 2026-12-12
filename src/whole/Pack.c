/* Buffered LZSS output for files and memory. */
typedef unsigned char Byte;
typedef unsigned Count;
extern void *_fmalloc(Count);
extern void _ffree(void *);
extern void *_fmemcpy(void *, const void *, Count);
extern int read(int, void *, Count);
extern int write(int, const void *, Count);
extern int near pack_threshold;
extern Byte far pack_buf[];
extern int far match_position, match_length;
extern void InitTree(void);
extern void InsertNode(int);
extern void DeleteNode(int);
void Encode(void);

static struct {
    long limit;
    int (*readProc)(Byte *, Count);
    Count size;
    int inFile;
    Count left;
    Byte *input;
    void (*writeProc)(Byte *, Count);
    Byte *readBase;
    int outFile;
    Count used;
    long written;
    Byte *output;
    Byte *writeBase;
} io;

static void InitBuffers(Byte *in, Byte *out, Count size)
{
    if (!in)
        io.input = _fmalloc(size);
    else
        io.input = in;
    io.readBase = io.input;
    if (!out)
        io.output = _fmalloc(size);
    else
        io.output = out;
    io.writeBase = io.output;
    io.written = 0;
    io.used = io.left = 0;
    io.size = size;
}

static void FreeBuffers(void)
{
    _ffree(io.input);
    _ffree(io.output);
}

void PackWriteByte(Byte c)
{
    *io.output++ = c;
    if (++io.used >= io.size) {
        io.writeProc(io.output = io.writeBase, io.used);
        io.used = 0;
    }
}

static void FlushWriteBuffer(void)
{
    if (io.used)
        io.writeProc(io.output = io.writeBase, io.used);
    io.used = 0;
}

int PackReadByte(void)
{
    do {
        if (io.left) {
            --io.left;
            return *io.input++;
        }
        io.left = io.size;
        io.input = io.readBase;
        io.left = io.readProc(io.input, io.left);
    } while (io.left != -1 && io.left);
    io.left = 0;
    return -1;
}

static int FileRead(Byte *p, Count n)
{
    register int got;
    if (n > io.limit)
        n = (Count)io.limit;
    got = read(io.inFile, p, n);
    if (got != -1)
        io.limit -= (Count)got;
    return got;
}

static void FileWrite(Byte *p, Count n)
{
    io.written += n;
    write(io.outFile, p, n);
}

long PackFileToFile(int src, int dst, long size)
{
    InitBuffers(0, 0, 1024);
    io.readProc = FileRead;
    io.writeProc = FileWrite;
    io.inFile = src;
    io.outFile = dst;
    io.limit = size;
    Encode();
    FreeBuffers();
    return io.written;
}

static int MemoryRead(Byte *p, Count n)
{
    return -1;
}

static void MemoryWrite(Byte *p, Count n)
{
    if ((io.written += n) <= io.limit)
        _fmemcpy(io.output, p, n);
}

long PackMemoryToMemory(Byte *src, Byte *dst, Count size)
{
    InitBuffers(src, dst, size);
    io.limit = size;
    io.left = (Count)io.limit;
    io.readProc = MemoryRead;
    io.writeProc = MemoryWrite;
    Encode();
    return io.written;
}

#define WINDOW 4096
#define LOOK 18
void Encode(void)
{
    int last, i, len, pos, r, previous, repeats, c, s;
    register int j, k;
    Byte block[17], mask;

    InitTree();
    block[0] = 0;
    mask = 1;
    pos = 1;
    r = WINDOW - LOOK;
    i = s = repeats = 0;
    for (; i < r; ++i)
        pack_buf[i] = ' ';
    for (j = 0; j < LOOK && (c = PackReadByte()) != -1; ++j)
        pack_buf[r+j] = (Byte)c;
    if (!j)
        return;
    len = j;
    for (k = 1; k <= LOOK; ++k)
        InsertNode(r-k);
    InsertNode(r);
    do {
        if (match_length > len)
            match_length = len;
        if (c == previous) {
            if (++repeats > 15)
                repeats = 15;
        } else {
            previous = c;
            repeats = 0;
        }
        if (repeats + pack_threshold >= match_length) {
            match_length = 1;
            block[0] |= mask;
            block[pos++] = pack_buf[r];
        } else {
            block[pos++] = (Byte)match_position;
            block[pos++] = (Byte)(((match_position >> 4) & 0xf0)
                          | (match_length - pack_threshold - 1));
        }
        if ((mask <<= 1) == 0) {
            for (i = 0; i < pos; ++i)
                PackWriteByte(block[i]);
            block[0] = 0;
            mask = 1;
            pos = 1;
        }
        last = match_length;
        for (i = 0; i < last && (c = PackReadByte()) != -1; ++i) {
            DeleteNode(s);
            pack_buf[s] = (Byte)c;
            if (s < LOOK - 1)
                pack_buf[s+WINDOW] = (Byte)c;
            s = (s+1) & (WINDOW-1);
            r = (r+1) & (WINDOW-1);
            InsertNode(r);
        }
        while (i++ < last) {
            DeleteNode(s);
            s = (s+1) & (WINDOW-1);
            r = (r+1) & (WINDOW-1);
            if (--len)
                InsertNode(r);
        }
    } while (len > 0);
    if (pos > 1)
        for (j = 0; j < pos; ++j)
            PackWriteByte(block[j]);
    FlushWriteBuffer();
}
