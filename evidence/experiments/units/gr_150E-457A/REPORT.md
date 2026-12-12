# GR_MODULE bitmap recovery, r-bitmaps

## PROVEN

All 16 requested functions (11,765 bytes of function extents) pass in their original SYM order. The counts below are local proof results against the starting admission inventory. No publication was performed. q-gfx had already solved startup and balloons, including the three assigned names in those units. Its _MakeBalloon is an out-of-scope neighbour and contributes to the table only. The new work accounts for 13 requested functions in gdi and ralloc.

| Source | 0002 range, end exclusive | Prior admitted/open | Strict exact/open | Literal bytes | Semantic fixups | Opcodes |
|---|---|---|---|---|---|---|
| startup.c | 0000..0B18 | 5/2 | 7/0 | 2443/2443 | 237/237 | 1112/1112 |
| gdi.c | 150E..45FA | 33/12 | 45/0 | 11269/11269 | 517/517 | 4908/4908 |
| ralloc.c | 5684..59E4 | 13/1 | 14/0 | 818/818 | 59/59 | 343/343 |
| balloons.c | 59E4..608A | 1/2 | 3/0 | 1729/1729 | 71/71 | 698/698 |

All four objects are STRONGLY_SUPPORTED_MEMBER with no issues, stand-ins or scaffold segments. All 52 admitted controls retain exact extents and fixups. All 69 per-public comparisons have zero span delta and no first difference. No GAME_ASM exception was needed. Both compiler paths used only the global command line.

    /AL /G2 /Gs /Oegilwz /Ob2 /GA /NTGR_MODULE

The real MSC 7.00 batch in a private Windows 3.1 DOSBox session completed successfully. Its objects match c2_emu byte for byte, including object metadata. Object SHA-256 values for both paths follow.

    startup   fd187749f892adcdd0d7888ff7a4ce7a59d8fd987238a10284a48f6abc5cbee7
    gdi       95eb826028d05ecd152c8e08539a868e9c0323a5a2e66671d0bb2abda8a28dd0
    ralloc    0b9b4f501dcb0ba6f05118e784b7b489bc1ab851be64831683f643b705a792bd
    balloons  b2cdcb1893bae96b21b0d658f4e3ef5eb71ead0b11b85db35c80e53b0c84fff9

Run from the repository root with Python assertions enabled.

    python -B build/workers/r-bitmaps/verify.py
    python -B build/workers/r-bitmaps/reproduce.py

The first command rechecks both sets of saved objects, the source hashes, strict scores and diagnostic rejection cases without running DOSBox. The second regenerates all four sources, scores c2_emu and runs a new private real batch. RESULTS.json has the flags, source and object hashes, compiler logs, placements, literal and relocation coverage and all per-symbol results. generate.py also accepts individual unit stems for emulated checks. inputs.json fixes the original paths of admitted controls and draft references. startup_port.py and balloons_port.py retain the q-gfx generators locally. The sibling DOS repository is read-only. Diagnostic .dif files show aligned comparisons. No captured instructions are inputs to source generation.

## STRONG unit boundaries and source evidence

### gdi.c

_WindowsMemCpy through _MyGetCapture. _GRectPartialMixedOutline ends immediately before it, and _ms_CheckKeyState starts at 45FA. q-gfx found that merging the rectangle and startup ranges with GDI expands calls that the image preserves. The 12,524-byte GDI contribution has 512 code fixups. DGROUP _DATA BA34..BAE2 ends at the next menu data. The 10-byte CONST selector pool C6B2..C6BC adds five fixups and meets the menu selector pool. The six bytes of _BSS CC52..CC58 hold clipPalette, savedFont and the two private metric bytes. The two other metric bytes reside in PACK at 7220. Clip and paint use the very same saved selection as the font routines. The fatal caption belongs in the string pool. The monochrome lookup tables are initialized near data.

No whole DOS translation unit supplies these Windows DIB paths. The source combines the Win16 control bodies with disassembly-derived conversions, copies and dispatch. The Windows-specific changes and inlining map are as follows.

* CreateMonoSolidBrush takes a word. It expands into both GBoxFill and GPatBox. The word argument preserves the switch in the callers. GSetBigFont remains a call from MSClipStart and PaintStuff. The GPutPic and GPutImg entry points and their S variants pass a single far image pointer and keep their calls to the device routines.
* The four planar converters build packed pixel pairs by shifting in individual bits from planes 3 through 0 twice. The macros preserve a single expression tree. Plane length rounds up to a byte and pitch rounds up to a DWORD. The scanline order is reversed. ConvertMaskBitmap takes a fifth plane and extracts it separately before packing. It alone uses word row and column indices. The other three use long indices. The pitches, base and offset are unsigned long. ConvertMaskBitmap2 tests two mask bits per destination byte, retaining the untouched nibble for a one-pixel write. The clipped forms use signed shifts of x and clipping bounds.
* CalcBitmapStuff expands in ConvertMaskBitmap2, ConvertBitmap2 and CopyBitmap2. Subtract the origin directly into the output, keeping the input limit intact. The packed CopyBitmap2 has separate far destination, far source and unsigned length locals assigned in that order inside the row loop. The target frame is 5Ah. The aligned path in CopyMonoBitmap uses a scoped minimum length and two far row pointers. Its shifted loop and final byte use separate windows. Preserve both the unusual zero first mask pair and the inner last-column check even though the normal loop bound excludes that case. Its frame is 1Ah.
* CopyMonoMaskBitmap has its own clipping and tail logic. Negative x cancels the shift and right clipping suppresses the tail. The shifted path uses long offsets, adjacent mask and pixel rows, and a signed char XOR temporary. The aligned path uses word indices. With unsigned char the first mismatch is ENTER 4Ch instead of 4Eh. The high-byte XOR moves past the mask load, losing a spill and shortening the function by ten bytes. With char, +019E loads BP-1, +01A1 XORs the destination, +01B2 spills CX at BP-3Ch and +01CB reads the low mask byte before the high one. All 434 instructions match. CopyMonoBitmap retains its own unsigned char temporary.
* BitmapImageSize expands in DoBitmap, DoMonoBitmap and DoFastBitmap. WindowsMemCpy expands in both non-fast device routines. DoBitmap calls ConvertBitmap. DoMonoBitmap absorbs ConvertMonoBitmap, whose indexed rows and ordinary memcpy reproduce the standalone public as well. The color input and local pixel buffer are huge. The mono input is far and only the pixel buffer is huge. Device setup allocates the pixels with a 32-byte margin and 104- or 48-byte info blocks, initializes the header and BGR entries, and calls SetDIBitsToDevice. Fast variants use the caller buffer directly. In the color versions the palette source is selected inside the entry loop. The ordinary form reads egaPaletteFlag, the fast form uses its argument.
* GUnpackPic snapshots the size before allocating, uses far pointers, consumes the 12-byte header and passes the second Unpack result directly to WinPrintf. It expands into DrawBitMapToBuffer. Keep separate switches for unpacked and ordinary resources, with kinds 0 and 3, display type and flag 80h choosing the six conversion or copy calls. CopyMaskBitmap2 is external to this unit. Direct data starts 12 bytes into the locked block. Only the unpacked arm releases a temporary allocation. Both arms return width then height and share the resource release.

### ralloc.c

_ralloc_CompressMemory through _RallocFreed, after _mem_DebugDump and before _MakeBalloon. Ralloc, RallocRealloc and RallocFree all retain calls to RallocFindMem. DGROUP _DATA 085C..08F2 contains the shared live count at 085C, six zero bytes at 0860, the RallocInfo message at 0866, three separate words at 087C/087E/0880 and the free-space, fatal and pause messages in that order. There is no selector contribution.

DOS memory/ralloc.c uses a movable heap with paragraph metadata and a software clock. Windows replaces this with GlobalAlloc, GlobalLock, GlobalReAlloc, GlobalUnlock, GlobalFree, GlobalCompact and GetFreeSpace. The 16-byte header holds a far data pointer, handle, size, tick and tag. Allocation adds 17 and advances data by 16. Age sign-extends the low word of the tick difference. Free preserves the handle across unlock, decrements the shared count and requests replenishment with -1L.

RallocFindMem establishes the 50,000-byte soft block and conditionally reserves 100,000 bytes. It clears the warning flag only inside the reserve allocation path. The sentinel and sufficient-space paths return directly. A shortage frees the reserve, compacts and either pauses once or reports the error and terminates. Write the fatal arm first for the string pool. MSC lays the pause code first in the executable. Final compaction belongs only to that last conditional.

### startup.c and balloons.c

The byte-identical q-gfx results remain valid. _SetHelpCursor through _ReadConfig ends before _GBoxFillOutline. _DATA B91E..BA07 precedes the aligned rectangle strings. CONST at C69C holds eleven selectors and PACK at 76AC holds the 256-byte path. The first three Win16 helpers use the admitted declarations and a direct DetectDisplay call. DetectDisplay expands into InitGraphics, which expands along with SetHelpCursor into IBMInitStuff. ReadConfig stays a call. SkipWords and ReadWord expand into their callers.

The DOS startup/dos_config.c relative supplies the last four bodies. The Windows version takes the program line, scans backslash options, adds W and w modes 10 and 9, uses a million-byte memory threshold and displays errors with MessageBox. It retains the scanner's failure to advance on a space. Configuration uses _lopen, _lclose and _lread for the two settings while word scanning uses CRT read. The database choices remain, DOS setup goes away and Windows palette selection, flush, menu, clipping, background fill, centered bitmap table, initialization and redraw replace the DOS display path.

_MakeBalloon through _ConvertMonoMaskToColor ends before _font_CharWidth. DGROUP _DATA starts at 1C6E with 257 bytes, and the curFontPtr selector is at C288. Both conversion calls remain in MakeBalloon. The DOS graphics/balloons.c relative and picture header supply all three routines and eleven glyphs. Windows uses private near glyphs, a far font global, one-argument font_StringWidth, word handles, ordinary strcpy and memcpy, and mem_Alloc with unsigned sizes widened to long. Initialize lines directly, free the text before conversion and unlock separately on each path. Display 10 shares the Tandy branch with display 2, rounds rows to DWORDs and sets mode 84h. The other case sets mode 4. Color inversion tests displayType against 10.

## HYPOTHESIS and source provenance

* The exact contributions establish viable whole sources and placements. The original filenames, declarations and physical file boundaries are inferred. The six zero bytes at 0860..0865 between the known count and diagnostic string are modeled as three private initialized words (allocatorState). Their historical names, types and uses are unknown. No code references the words in this unit. The DOS allocator also places word state after a long, but the roles diverge. Treat this storage as an inferred private data declaration.
* Recommend EXACT_STEERED for ralloc. The repeated !lowMemoryReported guard on the pause arm is redundant after the first condition. MSC eliminates the duplicate branch and uses MOV DX,[0880] followed by OR DX,DX at +00C4. The saved handle and direct record field read for GlobalUnlock keep the handle and record separate across the call without changing the value passed.
* Recommend EXACT_STEERED for gdi. The local coordinate pairs in the GPut wrappers and the pointer aliases in GPutImg/GPutImgS preserve coordinate homes without volatile. The inherited common zero local in PaintStuff controls register reuse at cleanup. Separating CopyBitmap2's pointer and count assignments and scoping the two CopyMonoBitmap windows and aligned count control frame reuse. The common free_handle exits in the two fast device functions preserve the branch layout. These forms implement the same operations. The signedness choice in CopyMonoMaskBitmap is ordinary C.
* Retain q-gfx's EXACT_NATURAL recommendation for startup and EXACT_STEERED for balloons. Declaring i last in MakeBalloon creates a second live range for lines and gives the 70h frame. No new credit for this previously solved neighbour.

## NEGATIVE results and integration

Splitting the planar expression into incremental stores changes allocation across siblings. Making the DoMonoBitmap input huge adds segment restores. An extra far destination pointer in CopyMonoMaskBitmap recovers the early XOR but spills a second address at +01C9, yielding frame 52h and a two-byte excess. Changing the signedness of the intermediate byte alone solved this. A plain else in RallocFindMem tests the flag in memory, and a switch selects AX.

Both compilers emit exactly two successful C4713 restarts for gdi.c. See gdi.msc.log and gdi.emu.log. CopyBitmap2 at input.c(451) and CopyMonoBitmap at input.c(510) report compiler file '@(#)grammar.c:1.147', line 155. The remaining three units have clean logs. The current tools/unit_check.py RESTART recognizes only GetMyDis and its substitution removes at most one diagnostic. Consequently its real log gate will reject gdi even though the object is exact. The supervisor should recognize this specific pair in order, require both compilers to agree including source lines and compiler location, reject other errors or duplicate retries, and retain full object equality. reproduce.py checked_log and verify.py provide a worker-local example and rejection tests. No shared tool was modified.
