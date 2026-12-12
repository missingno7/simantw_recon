/* DGROUP words named by the admitted Unpack assembly's EQU expressions.
 * Existing extern references use the address of the first word as base.
 * The embedded byte buffer starts immediately after the mode word. */
struct UnpackState {
    unsigned char far *input;
    unsigned readCount, ringPointer;
    unsigned stateCC, stateCE, stateD0;
    unsigned copyRemaining, mode;
    unsigned char buffer[256];
    unsigned capacity;
    unsigned char far *next;
};
extern unsigned char __based(__segname("PACK")) pack_buf[];
static unsigned char far * __based(__segname("DGROUP")) packBuffer = pack_buf;
unsigned __based(__segname("DGROUP")) pack_threshold = 2;
static struct UnpackState __based(__segname("DGROUP")) unpack = {
    0, 0, 0, 0, 0, 0, 0, 1, {0}, 256, unpack.buffer
};
