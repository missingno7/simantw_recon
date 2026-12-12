/* GR_MODULE, multimedia interface. Generated from DOS game_interface.c,
 * admitted Win16 helpers and the Windows-specific implementation. */
typedef int (far *MMProc)(void);
typedef void (far *SoundCloseProc)(void);
typedef void (far pascal *MMProc0)(void);
typedef void (far pascal *MMProc1)(unsigned long value);
typedef void (far pascal *MMCloseProc)(int handle);
extern MMProc far pascal GetProcAddress(int handle, char far *name);
extern unsigned int far pascal GetWindowsDirectory(char far *path, unsigned int size);
extern int near hInst;
extern int far pascal GetSystemDirectory(char far *path, unsigned int size);
extern unsigned int far pascal GetModuleFileName(int hInstance, char far *path, unsigned int size);
extern char far * far strrchr(const char far *text, int character);
extern char far * far pascal lstrcat(char far *dest, const char far *source);
extern int far access(const char far *path, int mode);
extern unsigned int far pascal LoadLibrary(const char far *name);
extern unsigned int strlen(const char far *text);

static int far sbVersion = 0;
static char far * far sbCardName = 0;
static int far snd_interface_initialized = 0;
static unsigned far moduleHandle = 0;
static int far soundInstalled = 0;
static int far waveInstalled = 0;
static unsigned far midiHandle = 0;
static MMProc far midiEntry = 0;
static unsigned far waveHandle = 0;
static MMProc far waveEntry = 0;
static int far refCount = 0;
static unsigned far musicBlock = 0;
static void far * far musicData = 0;
static unsigned far voiceBlock = 0;
static char far * far voiceData = 0;
static unsigned far directSound = 0;
static int near vocBufLocked1 = 0;
static int near vocBufLocked2 = 0;
/* MAPSYM names these adjacent near words at DGROUP AF4, AF6 and AF8. */
unsigned near wSoundBlasterMsg = 0;
int near songsOnFlag = 0;
int near effectsOnFlag = 0;
extern int far pascal GlobalUnlock(unsigned int handle);
extern unsigned int far pascal GlobalPageUnlock(unsigned int handle);
extern unsigned int far pascal GlobalUnwire(unsigned int handle);
extern unsigned int far pascal GlobalFree(unsigned int handle);
extern int far WinPrintf(char far *text, ...);
extern int far pascal MessageBeep(unsigned int type);
extern unsigned long far FlipLong(unsigned long value);
extern unsigned short FlipWord(unsigned short);
struct ThreeBytes {
    unsigned char b[3];
};
struct MSG {
    int hwnd;
    unsigned int message;
    unsigned int wParam;
    long lParam;
    unsigned long time;
    int pt_x;
    int pt_y;
};
extern int far pascal PeekMessage(struct MSG far *message,
                                  int hwnd, unsigned int first,
                                  unsigned int last, int remove);

extern int near rootWnd;
extern unsigned far pascal RegisterWindowMessage(char far *);
extern void far pascal FreeLibrary(unsigned);
extern unsigned far pascal GlobalAlloc(unsigned, unsigned long);
extern void far * far pascal GlobalWire(unsigned);
extern void far * far pascal GlobalLock(unsigned);
extern int far pascal GlobalPageLock(unsigned);
extern unsigned far pascal LocalAlloc(unsigned, unsigned);
extern void near * far pascal LocalLock(unsigned);
extern int far pascal LocalUnlock(unsigned);
extern unsigned far pascal LocalFree(unsigned);
extern int far pascal TranslateMessage(struct MSG far *);
extern long far pascal DispatchMessage(struct MSG far *);
extern long far pascal GetTickCount(void);
extern unsigned far pascal LoadCursor(unsigned, char far *);
extern unsigned far pascal SetCursor(unsigned);
#define MAKEINTRESOURCE(id) ((char far *)(unsigned long)(id))
#define WAIT_CURSOR MAKEINTRESOURCE(32514)
extern int far pascal OpenSound(void);
extern void far pascal CloseSound(void);
extern int far pascal SetVoiceQueueSize(int, int);
extern int far pascal SetVoiceNote(int, int, int, int);
extern int far pascal StartSound(void);
extern unsigned far db_LoadObject(int, int, int);
extern unsigned long far db_GetObjectSize(int, int);
extern void far db_ReleaseHandle(unsigned);
extern void far * far mem_Lock(unsigned);
extern unsigned long far mem_Size(unsigned);
extern int far mem_Unlock(unsigned);
extern int far sprintf(char far *, const char far *, ...);
extern char far * far strcpy(char far *, const char far *);
extern int far memcmp(const void far *, const void far *, unsigned);
extern void far * far _fmemcpy(void far *, const void far *, unsigned);

typedef unsigned long (far pascal *MciProc)(unsigned, unsigned, unsigned long, void far *);
typedef char far * (far pascal *CardProc)(void);
typedef unsigned (far pascal *OpenProc)(unsigned);
typedef unsigned (far pascal *PlayMusicProc)(void far *);
typedef unsigned (far pascal *PlayVoiceProc)(void far *, unsigned, unsigned long);
typedef int (far pascal *PlaySoundProc)(void far *, unsigned long, int, unsigned long, int);
typedef int (far pascal *SndPlayProc)(void far *, unsigned);
struct WaveHeader {
    char far *data;
    unsigned long length, recorded;
    union { unsigned long value; struct { unsigned first, second; } buffers; } user;
    unsigned long flags, loops;
    struct WaveHeader far *next;
    unsigned long reserved;
};
struct WaveFormat {
    unsigned tag, channels;
    unsigned long rate, bytesPerSecond;
    unsigned align, bits;
};
struct WaveFile {
    char riff[4];
    unsigned long size;
    char wave[4], fmt[4];
    unsigned long formatSize;
    struct WaveFormat format;
    char data[4];
    unsigned long length;
    char samples[1];
};
struct WaveTime { unsigned type; long milliseconds; unsigned extra; };
typedef int (far pascal *WaveProc)(unsigned, struct WaveHeader far *, unsigned);
typedef int (far pascal *PositionProc)(unsigned, struct WaveTime far *, unsigned);
typedef int (far pascal *WaveOpenProc)(unsigned far *, unsigned, struct WaveFormat far *,
                                      unsigned long, unsigned long, unsigned long);
void far StopSong(void);

char far * far UncompressDACInstrument(unsigned char far *src, char far *dst, unsigned n)
{
    unsigned char delta[16];
    char acc;
    unsigned i;
    unsigned j;

    acc = 0x80;
    for (i = 0; i < 16; i++)
        delta[i] = *src++;
    n >>= 1;
    j = i = 0;
    for (; j < n; j++) {
        acc += delta[src[j] >> 4];
        dst[i] = acc;
        acc += delta[src[j] & 0xf];
        i++;
        dst[i] = acc;
        i++;
    }
    return dst;
}

int IsMMMidiAvail(void)
{
    MMProc proc;

    proc = GetProcAddress(moduleHandle, "midiOutGetNumDevs");
    if (proc)
        return proc();
    return 0;
}

int IsMMWaveAvail(void)
{
    MMProc proc;

    proc = GetProcAddress(moduleHandle, "waveOutGetNumDevs");
    if (proc)
        return proc();
    return 0;
}

unsigned CheckMMWave(void)
{
    char path[256];

    GetWindowsDirectory(path, 256);
    if (path[strlen(path) - 1] == '\\')
        lstrcat(path, "system\\mmsystem.dll");
    else
        lstrcat(path, "\\system\\mmsystem.dll");
    if (access(path, 0) == 0) {
        moduleHandle = LoadLibrary("MMSYSTEM.DLL");
        if ((unsigned int)moduleHandle >= 0x20) {
            if (IsMMWaveAvail())
                return moduleHandle;
        }
    }
    return 0;
}

int far IsDLLAvail(char far *name)
{
    char buf[0x100];
    char far *p;

    GetWindowsDirectory(buf, 0x100);
    if (buf[strlen(buf) - 1] != 0x5c)
        lstrcat(buf, "\\");
    lstrcat(buf, name);
    if (access(buf, 0) == 0)
        return 1;

    GetSystemDirectory(buf, 0x100);
    if (buf[strlen(buf) - 1] != 0x5c)
        lstrcat(buf, "\\");
    lstrcat(buf, name);
    if (access(buf, 0) == 0)
        return 1;

    GetModuleFileName(hInst, buf, 0x100);
    p = strrchr(buf, '\\');
    *p = 0;
    lstrcat(buf, "\\");
    lstrcat(buf, name);
    return (access(buf, 0) == 0) ? 1 : 0;
}

void far snd_Install(void)
{
    if (snd_interface_initialized)
        return;

    if (IsDLLAvail("MMSYSTEM.DLL") &&
        (moduleHandle = LoadLibrary("MMSYSTEM.DLL")) >= 32 && IsMMMidiAvail()) {
        soundInstalled = 1;
    } else if (IsDLLAvail("SNDBLST.DLL") &&
               (moduleHandle = LoadLibrary("SNDBLST.DLL")) >= 32) {
        MMProc version = GetProcAddress(moduleHandle, "sbcGetDLLVersion");
        CardProc card = (CardProc)GetProcAddress(moduleHandle, "sbcGetCardName");
        if (version && card && (sbVersion = version()) && (sbCardName = card())) {
            wSoundBlasterMsg = RegisterWindowMessage("SoundBlaster");
            soundInstalled = 0;
        } else {
            moduleHandle = CheckMMWave();
            if (moduleHandle)
                waveInstalled = 1;
            else
                moduleHandle = 0;
            soundInstalled = 1;
        }
    } else {
        moduleHandle = CheckMMWave();
        if (moduleHandle)
            waveInstalled = 1;
        else
            moduleHandle = 0;
        soundInstalled = 1;
    }
    if (soundInstalled && !moduleHandle) {
        if (IsDLLAvail("DSOUND.DLL") && (directSound = LoadLibrary("DSOUND.DLL")) >= 32) {
            if (GetProcAddress(directSound, "GetDSoundVersion")() >= 2)
                WinPrintf("DSound: success\n");
            else {
                directSound = 0;
                WinPrintf("DSound: failure\n");
            }
        } else
            directSound = 0;
    }
    snd_interface_initialized = 1;
}

void far snd_Deinstall(void)
{
    if (moduleHandle && !waveInstalled) {
        if (soundInstalled) {
            if (midiHandle) {
                long params;
                MciProc send = (MciProc)GetProcAddress(moduleHandle, "mciSendCommand");
                WinPrintf("Midi: Close Device\n");
                if (send)
                    send(midiHandle, 0x804, 0, &params);
                midiHandle = 0;
            }
            if (waveHandle) {
                MMCloseProc close = (MMCloseProc)GetProcAddress(moduleHandle, "waveOutClose");
                if (close)
                    close(waveHandle);
                waveHandle = 0;
            }
        } else {
            MMProc terminate = GetProcAddress(moduleHandle, "sbcTerminateDLL");
            if (terminate)
                terminate();
        }
        FreeLibrary(moduleHandle);
    } else {
        StopSong();
        if (moduleHandle && waveInstalled) {
            if (waveHandle) {
                MMCloseProc close = (MMCloseProc)GetProcAddress(moduleHandle, "waveOutClose");
                if (close)
                    close(waveHandle);
                waveHandle = 0;
            }
            FreeLibrary(moduleHandle);
        }
        if (directSound)
            FreeLibrary(directSound);
    }
}

int snd_IsSongDone(void)
{
    if (moduleHandle == 0 ||
        waveInstalled != 0)
        return 1;
    if (soundInstalled != 0)
        return 1;
    return musicBlock == 0;
}

void far musSoundBlasterClose(void)
{
    SoundCloseProc proc;

    proc = (SoundCloseProc)GetProcAddress(moduleHandle,
                                           "musCloseDevice");
    if (proc != 0)
        proc();
    GlobalPageUnlock((unsigned int)((unsigned long)musicData >> 16));
    GlobalUnwire(musicBlock);
    GlobalFree(musicBlock);
    musicBlock = 0;
    musicData = 0;
}

void far vocSoundBlasterClose(void)
{
    SoundCloseProc proc;

    proc = (SoundCloseProc)GetProcAddress(moduleHandle,
                                           "vocCloseDevice");
    if (proc != 0)
        proc();
    GlobalPageUnlock((unsigned int)((unsigned long)voiceData >> 16));
    GlobalUnwire(voiceBlock);
    GlobalFree(voiceBlock);
    voiceBlock = 0;
    voiceData = 0;
}

void far vocMciClose(int buffer1, int buffer2)
{
    MMCloseProc proc;
    if (vocBufLocked2) {
        GlobalUnlock(buffer2);
        GlobalFree(buffer2);
        vocBufLocked2 = 0;
    }
    if (vocBufLocked1) {
        GlobalUnlock(buffer1);
        GlobalFree(buffer1);
        vocBufLocked1 = 0;
    }
    if (--refCount == 0) {
        proc = (MMCloseProc)GetProcAddress(moduleHandle, "waveOutClose");
        if (proc)
            proc(waveHandle);
        waveHandle = 0;
    }
}

void far SoundBlasterMessage(unsigned int wMsg, unsigned long dwParam)
{
    MMProc proc;

    switch (wMsg) {
    case 1:
        proc = GetProcAddress(moduleHandle, "sbcCallBack");
        if (proc)
            ((MMProc1)proc)(dwParam);
        return;
    case 0x14:
        switch (((unsigned int *)&dwParam)[1]) {
        case 5:
            break;
        default:
            return;
        }
        if ((unsigned int)dwParam != 0)
            return;
        vocSoundBlasterClose();
        return;
    case 0x28:
        if ((unsigned int)(dwParam >> 16) != 1)
            return;
        if ((unsigned int)dwParam != 0)
            return;
        musSoundBlasterClose();
        return;
    default:
        return;
    }
}

void far MciMessage(unsigned device, long param)
{
    if (vocBufLocked2 && vocBufLocked1) {
        MMCloseProc reset = (MMCloseProc)GetProcAddress(moduleHandle, "waveOutReset");
        WaveProc unprepare = (WaveProc)GetProcAddress(moduleHandle, "waveOutUnprepareHeader");
        if (reset)
            reset(waveHandle);
        if (!(((struct WaveHeader far *)param)->flags & ~31UL)) {
            if (unprepare)
                unprepare(waveHandle, ((struct WaveHeader far *)param), sizeof *((struct WaveHeader far *)param));
            vocMciClose(((struct WaveHeader far *)param)->user.buffers.first, ((struct WaveHeader far *)param)->user.buffers.second);
        } else {
            vocBufLocked1 = vocBufLocked2 = 0;
            vocMciClose(vocBufLocked1, vocBufLocked2);
        }
    }
}

void far MusicInit(void)
{
    WinPrintf("MUSIC INIT!");
}

void far SysBeep(void)
{
    MessageBeep(0);
}

void myBeginSoundList(void)
{
}

void far StopSong(void)
{
    long params;
    if (moduleHandle && !waveInstalled) {
        if (soundInstalled) {
            MciProc send = (MciProc)GetProcAddress(moduleHandle, "mciSendCommand");
            WinPrintf("Midi: Close Device\n");
            if (send)
                send(midiHandle, 0x804, 0, &params);
            midiHandle = 0;
        } else {
            MMProc stop = GetProcAddress(moduleHandle, "musStopMusic");
            if (stop) {
                unsigned error = stop();
                if (error)
                    WinPrintf("SBPro Error(musStopMusic)(%u)\n", error);
            }
            musSoundBlasterClose();
        }
    } else
        CloseSound();
}

void ExtractDWord(void far * far *p, unsigned long far *out)
{
    *out = *(unsigned long far *)*p;
    *out = FlipLong(*out);
    *p = (void far *)((unsigned long)*p + 4);
}

void ExtractWord(void far * far *p, unsigned short far *out)
{
    *out = *(unsigned short far *)*p;
    *out = FlipWord(*out);
    *p = (void far *)((unsigned long)*p + 2);
}

void far ExtractVariableLen(void far * far *cursor,
                             unsigned char far *output,
                             long far *remaining)
{
    int n;
    unsigned char far *out;
    unsigned char b;
    unsigned char buf[4];

    n = 0;
    out = output;
    *(long far *)out = 0;
    while (*(unsigned char far *)*cursor & 0x80) {
        *(buf + n++) = *(unsigned char far *)*cursor & 0x7f;
        --*remaining;
        *cursor = (void far *)((unsigned long)*cursor + 1);
    }
    out[0] = *(unsigned char far *)*cursor;
    --*remaining;
    *cursor = (void far *)((unsigned long)*cursor + 1);

    if (--n >= 0) {
        b = *(buf + n);
        out[0] |= b << 7;
        out[1] = b >> 1;
        if (--n >= 0) {
            b = *(buf + n);
            out[1] |= b << 6;
            out[2] = b >> 2;
            if (--n >= 0) {
                b = *(buf + n);
                out[2] |= b << 5;
                out[3] = b >> 3;
            }
        }
    }
}
void far Extract24BitVal(void far * far *cursor, unsigned long far *value,
                         long far *remaining)
{
    *value = 0;
    *(struct ThreeBytes far *)((unsigned long)value + 1) =
        *(struct ThreeBytes far *)*cursor;
    *value = FlipLong(*value);
    *cursor = (void far *)((unsigned long)*cursor + 3);
    *remaining -= 3;
}

static char far * far songFile[] = {
    "antthme1", "antthme2", "antthme3", "attack", "badnews", "blackq",
    "call2arm", "call2arm", "defeat", "gamethme", "happy1", "happy2",
    "hmanawar", "hmanthme", "jolly1", "jolly2", "jolly3", "jolly4",
    "jolly5", "newbody", "newcoln2", "omnious1", "qn4day", "redq",
    "sad1", "sad2", "sad3", "sad4", "victory", "victqndd", "victqndd"
};
static int far songID[] = {
    10003, 10004, 10005, 11018, 11007, 11020, 11013, 11014,
    10010, 10001, 20000, 20001, 10006, 10007, 20002, 20003,
    20004, 20005, 20006, 11005, 11004, 20007, 11006, 11021,
    20008, 20009, 20010, 20011, 10008, 11016, 11017, -1
};
struct OpenParams {
    unsigned long callback;
    unsigned device, reserved;
    const char far *type, far *element, far *alias;
};
struct StatusParams { unsigned long callback, result, item, track; };
struct SetParams { unsigned long callback, timeFormat, audio, tempo, port, slave, master, offset; };
struct PlayParams { unsigned long callback, from, to; };
#define ADVANCE(n) cursor = (void far *)((unsigned long)cursor + (n))
#define BYTE_AT_CURSOR (*(unsigned char far *)cursor)
#define READ_LENGTH(v) ExtractVariableLen(&cursor, (unsigned char far *)&(v), (long far *)&length)

void far myBeginSong(int song)
{
    unsigned block;
    int shift;
    {
        unsigned descriptor;
        unsigned short far *info;
        int index, file;
        unsigned oldCursor;
        if (!snd_interface_initialized || !songsOnFlag)
            return;
        WinPrintf("myBeginSong(find)(%d)\n", song);
        descriptor = db_LoadObject(song, 18, 1);
        if (!descriptor)
            return;
        info = mem_Lock(descriptor);
        file = FlipWord(info[0]);
        shift = FlipWord(info[3]);
        for (index = 0; songID[index] != -1; ++index)
            if (songID[index] == song)
                break;
        mem_Unlock(descriptor);
        db_ReleaseHandle(descriptor);
        if (songID[index] == -1)
            return;
        WinPrintf("myBeginSong(shift=%d)(id=%d)(file=%s)\n", shift, songID[index], songFile[index]);
        if (moduleHandle && !waveInstalled) {
            if (soundInstalled) {
                MciProc send = (MciProc)GetProcAddress(moduleHandle, "mciSendCommand");
                if (send) {
                    struct OpenParams open;
                    struct StatusParams status;
                    struct SetParams set;
                    struct PlayParams play;
                    char path[128], filename[64];
                    oldCursor = SetCursor(LoadCursor(0, WAIT_CURSOR));
                    if (midiHandle)
                        StopSong();
                    open.type = 0;
                    GetModuleFileName(hInst, path, sizeof path);
                    strrchr(path, '\\')[1] = 0;
                    sprintf(filename, "%ssound\\%s.mid", path, songFile[index]);
                    open.element = filename;
                    WinPrintf("Midi: %s\n", filename);
                    if (!send(0, 0x803, 0x200, &open)) {
                        midiHandle = open.device;
                        WinPrintf("MultiMedia Open: SUCCESS\n");
                        send(midiHandle, 0x814, 0x4003, &status);
                        if (status.result == -1L)
                            WinPrintf("Midi Mapper: YES\n");
                        else {
                            WinPrintf("Midi Mapper: NO\n");
                            set.port = -1L;
                            if (!send(midiHandle, 0x80d, 0x20000L, &set))
                                WinPrintf("Midi Mapper: INSTALLED\n");
                            else
                                WinPrintf("Midi Mapper: INSTALL FAILED\n");
                        }
                        WinPrintf("Midi: Set Time\n");
                        set.timeFormat = 0;
                        send(midiHandle, 0x80d, 0x400, &set);
                        WinPrintf("Midi: Start Play\n");
                        play.from = 0;
                        send(midiHandle, 0x806, 4, &play);
                    } else
                        WinPrintf("MultiMedia Open: FAILURE\n");
                    SetCursor(oldCursor);
                } else
                    WinPrintf("Unable to get address: mciSendCommand.\n");
            } else {
                OpenProc open = (OpenProc)GetProcAddress(moduleHandle, "musOpenDevice");
                unsigned error, midi;
                if (musicBlock)
                    StopSong();
                if (open) {
                    error = open(rootWnd);
                    if (error) {
                        WinPrintf("SBPro Error(musOpenDevice)(%u)\n", error);
                        return;
                    }
                    midi = db_LoadObject(file, 20, 1);
                    if (midi) {
                        MMCloseProc transpose = (MMCloseProc)GetProcAddress(moduleHandle, "musTransposeNote");
                        PlayMusicProc play = (PlayMusicProc)GetProcAddress(moduleHandle, "musPlayMemMidi");
                        void far *data = mem_Lock(midi);
                        musicBlock = GlobalAlloc(2, mem_Size(midi));
                        musicData = GlobalWire(musicBlock);
                        _fmemcpy(musicData, data, (unsigned)mem_Size(midi));
                        GlobalPageLock((unsigned)((unsigned long)musicData >> 16));
                        if (transpose)
                            transpose(shift);
                        if (play && (error = play(musicData)) != 0) {
                            musSoundBlasterClose();
                            if (play)
                                WinPrintf("SBPro Error(musPlayMemMidi)(%u)\n", error);
                        }
                        mem_Unlock(midi);
                        db_ReleaseHandle(midi);
                    }
                }
            }
            return;
        }

        StopSong();
        if (!OpenSound())
            return;
        block = db_LoadObject(file, 50, 1);
        SetVoiceQueueSize(1, 5120);
    }
    if (block) {
        {
            unsigned short format, tracks, division;
            void far *cursor;
            unsigned long length, delta, tempo;
            int command, velocity, lastNote, result, duration, note, strength;

            cursor = mem_Lock(block);
            WinPrintf("myBeginSong: %c%c%c%c\n", ((char far *)cursor)[0], ((char far *)cursor)[1],
                      ((char far *)cursor)[2], ((char far *)cursor)[3]);
            if (memcmp(cursor, "MThd", 4) == 0) {
                ADVANCE(4);
                ExtractDWord(&cursor, &length);
                WinPrintf("Length = %#lx\n", length);
                ExtractWord(&cursor, &format);
                ExtractWord(&cursor, &tracks);
                ExtractWord(&cursor, &division);
                WinPrintf("Format = %#x, NTrks = %#x, Division = %#x\n", format, tracks, division);
                if (memcmp(cursor, "MTrk", 4) == 0) {
                    ADVANCE(4);
                    ExtractDWord(&cursor, &length);
                    while (length > 0) {
                        READ_LENGTH(delta);
                        WinPrintf("DeltaTime: %lu\n", delta);
                        switch (*(char far *)cursor) {
                        case -1:
                            --length;
                            ADVANCE(1);
                            switch (*(char far *)cursor) {
                            case 0x51:
                                ADVANCE(2);
                                length -= 2;
                                Extract24BitVal(&cursor, &tempo, (long far *)&length);
                                WinPrintf("SetTempo: %lu %#lx\n", tempo, tempo);
                                break;
                            default:
                                --length;
                                ADVANCE(1);
                                {
                                    int count = BYTE_AT_CURSOR;
                                    cursor = (void far *)((unsigned long)cursor + count + 1);
                                    length -= count + 1;
                                }
                                break;
                            }
                            break;
                        default:
                            WinPrintf("Unknown command\n");
                            break;
                        }
                    }
                    if (memcmp(cursor, "MTrk", 4) == 0) {
                        command = velocity = 0;
                        ADVANCE(4);
                        ExtractDWord(&cursor, &length);
                        ADVANCE(length);
                        if (memcmp(cursor, "MTrk", 4) != 0) {
                            WinPrintf("Unable to skip track.\n");
                            ADVANCE(-length);
                        } else {
                            ADVANCE(4);
                            ExtractDWord(&cursor, &length);
                        }
                        while (length > 1) {
                            READ_LENGTH(delta);
                            if (BYTE_AT_CURSOR & 0x80) {
                                command = BYTE_AT_CURSOR;
                                ADVANCE(1);
                                --length;
                            }
                            switch (command) {
                            case 0x90: case 0x91: case 0x92: case 0x93: case 0x94:
                            case 0x95: case 0x96: case 0x97: case 0x98: case 0x99:
                            case 0x9a: case 0x9b: case 0x9c: case 0x9d: case 0x9e:
                            case 0x9f:
                                note = BYTE_AT_CURSOR - 30;
                                --length;
                                ADVANCE(1);
                                strength = BYTE_AT_CURSOR;
                                ADVANCE(1);
                                --length;
                                if (delta > 0) {
                                    duration = (division * 4) / delta;
                                    if (!duration)
                                        duration = 1;
                                    if (duration > 32)
                                        duration = 32;
                                    if (!velocity)
                                        result = SetVoiceNote(1, 0, duration, 0);
                                    else
                                        result = SetVoiceNote(1, lastNote + shift, duration, 0);
                                }
                                switch (result) {
                                case -7: WinPrintf("Invalid Dot Count.\n"); break;
                                case -6: WinPrintf("Invalid Note Length.\n"); break;
                                case -5: WinPrintf("Invalid Note.\n"); break;
                                case -4: WinPrintf("Sound Queue Full.\n"); break;
                                }
                                lastNote = note;
                                velocity = strength;
                                break;
                            case 0x80: case 0x81: case 0x82: case 0x83: case 0x84:
                            case 0x85: case 0x86: case 0x87: case 0x88: case 0x89:
                            case 0x8a: case 0x8b: case 0x8c: case 0x8d: case 0x8e:
                                ADVANCE(2);
                                length -= 2;
                                if (delta > 0) {
                                    duration = (division * 4) / delta;
                                    if (!duration)
                                        duration = 1;
                                    if (duration > 32)
                                        duration = 32;
                                    if (!velocity)
                                        result = SetVoiceNote(1, 0, duration, 0);
                                    else
                                        result = SetVoiceNote(1, lastNote + shift, duration, 0);
                                }
                                switch (result) {
                                case -7: WinPrintf("Invalid Dot Count.\n"); break;
                                case -6: WinPrintf("Invalid Note Length.\n"); break;
                                case -5: WinPrintf("Invalid Note.\n"); break;
                                case -4: WinPrintf("Sound Queue Full.\n"); break;
                                }
                                velocity = 0;
                                lastNote = 0;
                                break;
                            case 0xb0: case 0xb1: case 0xb2: case 0xb3: case 0xb4:
                            case 0xb5: case 0xb6: case 0xb7: case 0xb8: case 0xb9:
                            case 0xba: case 0xbb: case 0xbc: case 0xbd: case 0xbe:
                                WinPrintf("Set Parameters\n");
                                ADVANCE(2);
                                length -= 2;
                                break;
                            case 0xc0: case 0xc1: case 0xc2: case 0xc3: case 0xc4:
                            case 0xc5: case 0xc6: case 0xc7: case 0xc8: case 0xc9:
                            case 0xca: case 0xcb: case 0xcc: case 0xcd: case 0xce:
                                WinPrintf("Program Change\n");
                                ADVANCE(1);
                                --length;
                                break;
                            case 0xff:
                                WinPrintf("Meta Event\n");
                                ADVANCE(1);
                                --length;
                                READ_LENGTH(delta);
                                cursor = (void far *)(delta + (unsigned long)cursor);
                                length -= delta;
                                break;
                            default:
                                WinPrintf("Unknown command: %#x\n", command);
                                break;
                            }
                        }
                        StartSound();
                    } else
                        WinPrintf("Midi Track 1 missing\n");
                } else
                    WinPrintf("Midi Track 0 missing\n");
            } else
                WinPrintf("Midi Header missing\n");
        }
        mem_Unlock(block);
        db_ReleaseHandle(block);
    }
}

void far MciOutWave(unsigned block)
{
    WaveProc prepare = (WaveProc)GetProcAddress(moduleHandle, "waveOutPrepareHeader");
    unsigned char far *packed = mem_Lock(block);
    struct WaveHeader far *header;
    unsigned size;
    unsigned long far *length;
    vocBufLocked1 = GlobalAlloc(0x2002, sizeof *header);
    header = GlobalLock(vocBufLocked1);
    size = ((unsigned)mem_Size(block) - 16) * 2;
    vocBufLocked2 = GlobalAlloc(0x2002, size);
    header->data = GlobalLock(vocBufLocked2);
    UncompressDACInstrument(packed, header->data, size);
    header->recorded = 0;
    header->user.value = (int)vocBufLocked1 | ((unsigned long)vocBufLocked2 << 16);
    header->flags = 0;
    header->loops = 0;
    length = &header->length;
    *length = size;
    WinPrintf("myBeginSound:  WaveHeader(%lu)(%#x)\n", *length, rootWnd);
    ++refCount;
    if (prepare && !prepare(waveHandle, header, sizeof *header)) {
        WaveProc write = (WaveProc)GetProcAddress(moduleHandle, "waveOutWrite");
        if (write && write(waveHandle, header, sizeof *header)) {
            WaveProc unprepare = (WaveProc)GetProcAddress(moduleHandle, "waveOutUnprepareHeader");
            WinPrintf("myBeginSound: Error trying to out mci wave.\n");
            WinPrintf("MciOutWave(flags)(%#x)\n", header->flags);
            if (unprepare)
                unprepare(waveHandle, header, sizeof *header);
            vocMciClose(vocBufLocked1, vocBufLocked2);
        }
    } else {
        WinPrintf("myBeginSound: Unable to prepare wave header.\n");
        vocMciClose(vocBufLocked1, vocBufLocked2);
    }
    mem_Unlock(block);
}

void far myBeginSound(int a, int b, int c)
{
    static long near waveEnd = 0;
    unsigned block;
    if (!snd_interface_initialized || !effectsOnFlag)
        return;
    block = db_LoadObject(a, directSound ? 51 : 5, 1);
    if (block) {
        WinPrintf("Sound loaded: SUCCESS(%d)\n", a);
        if (moduleHandle) {
            if (soundInstalled) {
                unsigned error;
                struct MSG msg;
                WaveOpenProc open;
                unsigned formatHandle;
                struct WaveFormat near *format;
                while (PeekMessage(&msg, 0, 0x3bd, 0x3bd, 1)) {
                    TranslateMessage(&msg);
                    DispatchMessage(&msg);
                }
                if (waveHandle && vocBufLocked1 && vocBufLocked2) {
                    MMCloseProc reset;
                    WaveProc unprepare;
                    struct WaveHeader far *header;
                    WinPrintf("Wave device still in use.\n");
                    if (GetTickCount() <= waveEnd)
                        return;
                    reset = (MMCloseProc)GetProcAddress(moduleHandle, "waveOutReset");
                    unprepare = (WaveProc)GetProcAddress(moduleHandle, "waveOutUnprepareHeader");
                    reset(waveHandle);
                    header = GlobalLock(vocBufLocked1);
                    WinPrintf("myBeginSound(flags)(%#x)\n", header->flags);
                    if (!(header->flags & ~31UL)) {
                        unprepare(waveHandle, header, sizeof *header);
                        GlobalUnlock(vocBufLocked1);
                        vocMciClose(vocBufLocked1, vocBufLocked2);
                    } else {
                        GlobalUnlock(vocBufLocked1);
                        vocBufLocked1 = vocBufLocked2 = 0;
                        vocMciClose(vocBufLocked1, vocBufLocked2);
                    }
                }
                open = (WaveOpenProc)GetProcAddress(moduleHandle, "waveOutOpen");
                formatHandle = LocalAlloc(2, sizeof *format);
                format = LocalLock(formatHandle);
                format->tag = 1;
                format->channels = 1;
                format->rate = 4096;
                format->bytesPerSecond = 4096;
                format->align = 1;
                format->bits = 8;
                error = open(&waveHandle, -1, format, (unsigned)rootWnd, 0, 0x10000L);
                if (!error)
                    MciOutWave(block);
                else {
                    SndPlayProc play = (SndPlayProc)GetProcAddress(moduleHandle, "sndPlaySound");
                    WinPrintf("myBeginSound: Unable to open wave device(%u).\n", error);
                    if (play) {
                        unsigned size;
                        struct WaveFile far *riff;
                        unsigned char far *packed;
                        struct WaveFormat far *pcm;
                        packed = mem_Lock(block);
                        size = (unsigned)db_GetObjectSize(a, 5);
                        size = (size - 16) * 2;
                        vocBufLocked2 = GlobalAlloc(0x2002, size + 44);
                        riff = GlobalLock(vocBufLocked2);
                        strcpy(riff->riff, "RIFF");
                        riff->size = size + 8;
                        strcpy(riff->wave, "WAVE");
                        strcpy(riff->fmt, "fmt ");
                        riff->formatSize = sizeof riff->format;
                        pcm = &riff->format;
                        pcm->rate = 4096;
                        pcm->bytesPerSecond = 4096;
                        pcm->tag = 1;
                        pcm->channels = 1;
                        pcm->align = 1;
                        pcm->bits = 8;
                        strcpy(riff->data, "data");
                        riff->length = size;
                        UncompressDACInstrument(packed, riff->samples, size);
                        if (play(riff, 0x14))
                            WinPrintf("Play Sound(success)\n");
                        else
                            WinPrintf("Play Sound(failure)\n");
                        GlobalUnlock(vocBufLocked2);
                        GlobalFree(vocBufLocked2);
                        vocBufLocked2 = 0;
                        mem_Unlock(block);
                    }
                }
                LocalUnlock(formatHandle);
                LocalFree(formatHandle);
                if (waveHandle) {
                    struct WaveTime time;
                    PositionProc position = (PositionProc)GetProcAddress(moduleHandle, "waveOutGetPosition");
                    time.type = 1;
                    position(waveHandle, &time, sizeof time);
                    waveEnd = GetTickCount() + time.milliseconds;
                }
            } else {
                unsigned error;
                OpenProc open = (OpenProc)GetProcAddress(moduleHandle, "vocOpenDevice");
                if (voiceBlock) {
                    error = GetProcAddress(moduleHandle, "vocStopVoice")();
                    if (error)
                        WinPrintf("SBPro Error(vocStopVoice)(%u)\n", error);
                    vocSoundBlasterClose();
                }
                error = open(rootWnd);
                if (error)
                    WinPrintf("SBPro Error(vocOpenDevice)(%u)\n", error);
                else {
                    unsigned size;
                    PlayVoiceProc play = (PlayVoiceProc)GetProcAddress(moduleHandle, "vocPlayMemUnFormat");
                    unsigned char far *packed = mem_Lock(block);
                    size = ((unsigned)db_GetObjectSize(a, 5) - 16) * 2;
                    voiceBlock = GlobalAlloc(2, size);
                    voiceData = GlobalWire(voiceBlock);
                    UncompressDACInstrument(packed, voiceData, size);
                    GlobalPageLock((unsigned)((unsigned long)voiceData >> 16));
                    WinPrintf("vocPlayMemUnFormat(start)(%ld)\n", size);
                    error = play(voiceData, 4096, size);
                    if (error) {
                        WinPrintf("SBPro Error(vocPlayMemUnFormat)(%u)\n", error);
                        vocSoundBlasterClose();
                    }
                    mem_Unlock(block);
                    WinPrintf("vocPlayMemUnFormat(done)\n");
                }
            }
        } else if (directSound) {
            PlaySoundProc play = (PlaySoundProc)GetProcAddress(directSound, "PlaySound");
            if (play) {
                unsigned char far *packed;
                unsigned oldCursor = SetCursor(LoadCursor(0, WAIT_CURSOR));
                StopSong();
                packed = mem_Lock(block);
                GlobalPageLock(block);
                play(packed, (unsigned)db_GetObjectSize(a, 51), b, 50L, 4);
                GlobalPageUnlock(block);
                mem_Unlock(block);
                SetCursor(oldCursor);
            }
        }
        db_ReleaseHandle(block);
    } else
        WinPrintf("Sound loaded: FAILURE(%d)\n", a);
}

int far mySoundIsDone(void)
{
    return 1;
}

void far myBeginSoundReverse(int a, int b, int c)
{
    myBeginSound(a, b, c);
}

int far mySongIsDone(void)
{
    if (snd_interface_initialized && songsOnFlag)
        return snd_IsSongDone();
    return 1;
}

int MultiMediaSong(void)
{
    if (songsOnFlag == 0)
        goto inactive;
    if (moduleHandle == 0)
        goto inactive;
    if (soundInstalled == 0)
        goto inactive;
    if (waveInstalled != 0)
        goto inactive;
    if (midiHandle == 0)
        goto inactive;
    return 1;
inactive:
    return 0;
}

void far myServiceSong(void)
{
    struct MSG message;
    if (MultiMediaSong())
        PeekMessage(&message, 0, 0, 0, 0);
}
