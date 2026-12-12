/* Win16 client for the record database gateway. */
#define WM_DDE_INITIATE 0x3e0
#define WM_DDE_ACK      0x3e4
#define WM_DDE_DATA     0x3e5
#define WM_DDE_POKE     0x3e7

#define RbNull                  0
#define RbCreate                1
#define RbOpen                  2
#define RbClose                 3
#define RbAdd                   4
#define RbSetType               5
#define RbGetData               6
#define RbGetRecordData         7
#define RbGetType               8
#define RbCreateSortedIndex     9
#define RbShow                  10
#define RbDump                  11
#define RbAddRecord             12
#define RbSearchSorted          13
#define RbFindFirstRecord       14
#define RbFindLastRecord        15
#define RbFindNextRecord        16
#define RbFindPrevRecord        17
#define RbFindEmptyRecord       18

typedef unsigned Handle;
typedef long (far pascal *WindowProc)(Handle, unsigned, unsigned, long);
typedef struct {
    unsigned style;
    WindowProc windowProc;
    int classExtra, windowExtra;
    Handle instance, icon, cursor, background;
    unsigned long menuName;  /* Win16 menu resource, zero for none */
    char far *className;
} WndClass;

typedef struct {
    int command, reserved, source;
    char name[32];
    int inputKind;
    unsigned long inputValue;
    int resultKind, resultCode;
    unsigned long length;
    char data[1];
} Request;

typedef struct { char fields[26]; } Record;
typedef struct {
    unsigned flags, format;
    unsigned long length;
    union {
        int status;
        unsigned type;
        long index;
        Record record;
        char data[1];
    } value;
} Reply;

extern Handle far pascal LoadIcon(Handle, unsigned long);
extern Handle far pascal LoadCursor(Handle, unsigned long);
extern int far pascal RegisterClass(WndClass far *);
extern Handle far pascal CreateWindow(char far *, char far *, unsigned long,
    int, int, int, int, Handle, Handle, Handle, void far *);
extern int far pascal DestroyWindow(Handle);
extern long far pascal DefWindowProc(Handle, unsigned, unsigned, long);
extern long far pascal SendMessage(Handle, unsigned, unsigned, long);
extern unsigned far pascal GlobalAddAtom(char far *);
extern unsigned far pascal GlobalDeleteAtom(unsigned);
extern Handle far pascal GlobalAlloc(unsigned, unsigned long);
extern Handle far pascal GlobalFree(Handle);
extern void far * far pascal GlobalLock(Handle);
extern int far pascal GlobalUnlock(Handle);
extern char far * far pascal lstrcpy(char far *, char far *);
extern int far WSPRINTF(char far *, char far *, ...);
extern void far DebugWinPrintf(char far *, ...);
extern void far MaMemCpy(void far *, void far *, unsigned long);
extern Handle far MaAllocHandle(unsigned long);
extern void far * far MaLock(Handle);
extern void far MaUnlock(Handle);
extern Handle __based(__segname("PACK")) theDDEDataH;

/* The public commandStr table is already admitted separately.
 * Its 19 far pointers refer to the strings below in order. */
extern char far * near commandStr[19];
static int near initiating = 0;
static Handle near server = 0;
static Handle near client = 0;

static char near commandNames[] =
    "RbNull\0"
    "RbCreate\0"
    "RbOpen\0"
    "RbClose\0"
    "RbAdd\0"
    "RbSetType\0"
    "RbGetData\0"
    "RbGetRecordData\0"
    "RbGetType\0"
    "RbCreateSortedIndex\0"
    "RbShow\0"
    "RbDump\0"
    "RbAddRecord\0"
    "RbSearchSorted\0"
    "RbFindFirstRecord\0"
    "RbFindLastRecord\0"
    "RbFindNextRecord\0"
    "RbFindPrevRecord\0"
    "RbFindEmptyRecord";

long far pascal __export GTCLIENTWNDPROC(Handle hwnd, unsigned message,
                                         unsigned wParam, long lParam)
{
    char buffer[256];

    switch (message) {
    case WM_DDE_DATA:
        DebugWinPrintf("Client: WM_DDE_DATA\n");
        theDDEDataH = (Handle)lParam;
        break;
    case WM_DDE_ACK:
        DebugWinPrintf("Client: WM_DDE_ACK\n\r");
        if (initiating) {
            server = wParam;
            WSPRINTF(buffer, "Client: WM_DDE_ACK: Initate ack. %#x\n\r", wParam);
            DebugWinPrintf(buffer);
        } else {
            return DefWindowProc(hwnd, message, wParam, lParam);
        }
        break;
    default:
        return DefWindowProc(hwnd, message, wParam, lParam);
    }
    /* The two handled paths leave the return registers as they are. */
}

int far GtRegisterClass(Handle instance)
{
    WndClass wc;

    wc.style = 0;
    wc.windowProc = GTCLIENTWNDPROC;
    wc.classExtra = 0;
    wc.windowExtra = 0;
    wc.instance = instance;
    wc.icon = LoadIcon(0, 0x7f00L);
    wc.cursor = LoadCursor(0, 0x7f00L);
    wc.background = 13;
    wc.menuName = 0;
    wc.className = "ClientDDEClass";
    return RegisterClass(&wc);
}

int far GtInitiateDDE(Handle parent, Handle instance)
{
    char buffer[256];
    unsigned app, topic;

    if (!client) {
        client = CreateWindow("ClientDDEClass", "ClientDDE", 0x40000000UL,
                              0, 0, 0, 0, parent, 0, instance, 0);
        WSPRINTF(buffer, "Client: Initiate %#x\n\r", client);
        DebugWinPrintf(buffer);
        if (client) {
            app = GlobalAddAtom("WinDB");
            topic = GlobalAddAtom("Topic");
            initiating = 1;
            SendMessage(0xffff, WM_DDE_INITIATE, client, ((unsigned long)topic << 16) | app);
            initiating = 0;
            GlobalDeleteAtom(app);
            GlobalDeleteAtom(topic);
            if (!server) {
                DestroyWindow(client);
                client = 0;
                return 0;
            }
        } else {
            return 0;
        }
    }
    return 1;
}

long far GtAppToGateway(int command, int source, char far *name,
                        int inputKind, unsigned long inputValue,
                        int resultKind, int resultCode,
                        unsigned long length, void far *buffer)
{
    Handle handle;
    struct Poke { unsigned flags, format; char data[1]; } far *poke;
    Request far *request;
    Reply far *reply;
    int status;
    unsigned type;
    unsigned long size;
    long index;

    if (!server) {
        DebugWinPrintf("Client ERROR: Server window handle is NULL.\n\r");
        return -1;
    }
    if (!client) {
        DebugWinPrintf("Client ERROR: Client window handle is NULL.\n\r");
        return -1;
    }
    handle = GlobalAlloc(0x2042, length + sizeof(Request) + 4);
    poke = GlobalLock(handle);
    request = (Request far *)poke->data;
    request->command = command;
    request->source = source;
    if (name)
        lstrcpy(request->name, name);
    request->inputKind = inputKind;
    request->inputValue = inputValue;
    request->resultKind = resultKind;
    request->resultCode = resultCode;
    request->length = length;
    if (length)
        MaMemCpy(request->data, buffer, length);
    GlobalUnlock(handle);
    DebugWinPrintf("Client: WM_DDE_POKE(%#x): %s\n", server, commandStr[command]);
    theDDEDataH = 0;
    SendMessage(server, WM_DDE_POKE, client, (long)handle);
    /* The original reads the request again after unlock and send. */
    switch (request->command) {
    case RbCreate: case RbOpen: case RbAdd:
    case RbCreateSortedIndex: case RbAddRecord:
    {
        status = ((Reply far *)GlobalLock(theDDEDataH))->value.status;
        GlobalUnlock(theDDEDataH);
        GlobalFree(theDDEDataH);
        return status;
    }
    case RbGetData: case RbGetRecordData:
    {
        reply = GlobalLock(theDDEDataH);
        size = reply->length;
        if (size) {
            Handle result = MaAllocHandle(size);
            MaMemCpy(MaLock(result), reply->value.data, size);
            MaUnlock(result);
            *(Handle far *)buffer = result;
        } else {
            *(Handle far *)buffer = 0;
        }
        GlobalUnlock(theDDEDataH);
        GlobalFree(theDDEDataH);
        return size;
    }
    case RbGetType:
    {
        type = ((Reply far *)GlobalLock(theDDEDataH))->value.type;
        GlobalUnlock(theDDEDataH);
        GlobalFree(theDDEDataH);
        return type;
    }
    case RbSearchSorted:
    {
        index = ((Reply far *)GlobalLock(theDDEDataH))->value.index;
        GlobalUnlock(theDDEDataH);
        GlobalFree(theDDEDataH);
        return index;
    }
    case RbFindFirstRecord: case RbFindLastRecord:
    case RbFindNextRecord: case RbFindPrevRecord: case RbFindEmptyRecord:
    {
        reply = GlobalLock(theDDEDataH);
        if (reply->length == sizeof(Record)) {
            *(Record far *)buffer = reply->value.record;
            GlobalUnlock(theDDEDataH);
            GlobalFree(theDDEDataH);
            return 1;
        }
        GlobalUnlock(theDDEDataH);
        GlobalFree(theDDEDataH);
        return 0;
    }
    case RbClose: case RbSetType: case RbShow: case RbDump:
        return 0;
    }
    /* Unrecognized commands reach the epilogue without a result. */
}
