# r-gateway | Scope and disposition

I joined the opening `context.py --list --open` snapshot (open.json, 121 open game functions) to MAPSYM in address order. Ranges are half-open and addresses are hex. The two requested segments had 37 open functions. Six fell within this assignment.

**Taken**

- 0004:7D3E..81B8 gateway. GTCLIENTWNDPROC 7D3E, _GtRegisterClass 7DC8, admitted _GtInitiateDDE 7E26 and _GtAppToGateway 7EEA.
- 0001:45E4..4C24 palette. _SetDevicePalette 45E4, _SetUpPalette 469E, admitted _MyPow 48D4, _InitPalette 493E and admitted _ClosePalette 4C0C.

**Left with the designated units**

| Range | Open symbols at inventory time and reason |
|---|---|
| 0001:0000..45E4 | Shell excluded by assignment. 0050 _CleanUp, 04C4 _DoUserButton, 08A6 _DoBookMark, 0BC2 _DoEvent, 0E8C _DoKeyDown, 13F6 _DoMouse, 1876 _DoMenuEntry, 1A6E _AdjustWndMinMax, 1DBF _ProcessPost, 2224 _UpdateWindows, 2440 MYTIMERFUNC, 2930 MAINWNDPROC, 3FDA WINMAIN. |
| 0001:8A6A..92C0 | History window already covered in i-integrate QUEUE2. 8B6C _ToggleHistButton, 8E78 _drawHistGraph, 9182 _HistUpdate. |
| 0001:B324..CDA8 | q-controls colony controls already strict. B3BC _win_CasteControlChanged, B5B0 _win_ModeControlChanged, B7A4 _UpdateCasteWindow, B9C8 _UpdateModeWindow, C07A _ProcModeEvent, C5C0 _win_ModeControlClosed, C72E _win_CasteControlClosed, C7C4 _DrawControlLevels, CA7A _GetTriLatDist. |
| 0001:CDA8..D504 | Intro covered by q-shell. CF3A _AboutDialog. |
| 0004:52D8..67DE | Excluded info cards. 5368 _win_PrintStyleTextInRect, 5830 _win_GetStyleTextHeight, 5A1C _DisplayCard, 610C _PopUpInfoWindow, 65DC _ProcInfoEvent. |

Scenario dialogs, view commands, session and menu had no remaining open public in this snapshot. No other open SIMANT_MODULE function was left over.

## PROVEN | Both full objects

Only `/AL /G2 /Gs /Oegilwz /Ob2 /GA /NT<segment>` was used. The segment names are _TEXT and SIMANT_MODULE. Both results are STRONGLY_SUPPORTED_MEMBER with zero issues, stand-ins or scaffolds. The locked real MSC 7.00 compiler in private Windows 3.1 under DOSBox-X produced no warnings and matched the emulated OMF byte for byte. All individual diagnostics have empty differences. The counts below are local before and after acceptance, with no ledger publication here.

| Unit | Admitted/open to exact/open | Literal bytes | Semantic fixups | Aligned opcodes | New body bytes |
|---|---|---|---|---|---|
| gateway | 1/3 to 4/0 | 1375/1375 | 100/100 | 434/434 | 950 |
| palette | 2/3 to 5/0 | 1370/1370 | 80/80 | 604/604 | 1468 |

- gateway.obj SHA-256 `7311d0748a95b6d9ee3bab91571e9574563f3cec5b78d78af1c577c2790823b8`
- palette.obj SHA-256 `94af731911ce63e9ab961aa229f331f9f416a96994f11f34698b435176e284f9`

### Reproduction

Run `python -B build/workers/r-gateway/reproduce.py` from the repository root. It regenerates both C files, checks the toolchain lock, runs the three in-memory passes, compiles each final input once in a synchronous private DOSBox session, compares whole file contents, and scores the real objects using omf.parse, library_match.compare_member with SDK 3.00 LIBW, and codegen_diff.diagnose. The private runner and captured arguments are adapted from q-shell and i-flags. RESULTS.json has both hashes per object, input identities, logs, flags, full contribution records, prior state from open.json, function extents, candidate offsets and first differences. `--emu-only` skips the real builds and leaves RESULTS.json and the real objects intact.

`python -B build/workers/r-gateway/generate.py` regenerates source alone. All nine xver queries returned no byte-exact DOS pair. There is no DOS body delta. The .in files are the Win16 C transcriptions using the local .lst disassembly, the preserved drafts and admitted neighbors. The generator expands one ordered command list into both IDs and text. It reads no executable bytes. `python -B build/workers/r-gateway/controls.py` verifies the delivered objects again in memory and writes CONTROLS.json for the focused comparisons below.

### Gateway

The code occupies 1,146 bytes. The preceding NetBIOS member ends with _NbCheck and the allocator group begins at _MaAlloc. Both endpoints use the same private state, and GTCLIENTWNDPROC and _GtAppToGateway share the single _theDDEDataH selector at 000A:C2AA. All four functions use the packed DGROUP data contribution at 000A:2066..2269, 515 initialized bytes. It ends one alignment byte before the next unit. There are no same-file function expansions. The five translated far calls are two MaMemCpy calls and one each to MaAllocHandle, MaLock and MaUnlock.

The separately admitted public _commandStr occupies 000A:201A..2066. gateway.c leaves that definition external. Its 19 far pointers refer to commandNames immediately after the three private state words. These strings are live via the outside table. Reproduction checks the low word of every original pointer, the nonadditive DGROUP selector relocation at each high word, and the complete named string at its inferred private destination. See gateway.command_links under units. No duplicate data claim or pointer credit in the 100 fixups.

### Palette

The five functions occupy 1,600 code bytes between WINMAIN and _SetMenuEntries. They own the two selectors at 000A:BEC6 and BEC8 between the shell and menu pools and 76 bytes of uninitialized storage at 000A:CA64 for 19 saved colors. The uninitialized range earns no literal bytes. _paletteH and the named color tables remain external. SetDevicePalette expands in both halves of SetUpPalette. MyPow expands into InitPalette. The one LINK-translated InitPalette call remains in SetUpPalette. ClosePalette uses the same paletteH and ends at the proven menu boundary.

## STRONG | Reconstruction choices

- GTCLIENTWNDPROC uses the exported far Pascal ABI. The DATA case precedes ACK in source, consistent with the literal order. The uninitiated ACK and default each return DefWindowProc. Handled DATA and ACK paths leave the return registers untouched by an explicit result assignment. GtRegisterClass needs one WndClass local, with the original 004E frame in this context. GtInitiateDDE uses named shared words and real strings in place of offsets through commandStr. The admitted fragment's volatile parent qualifier is unnecessary here. The successful CreateWindow branch contains atom setup and broadcast. The two failures share the zero exit.
- GtAppToGateway checks the server and client first. Its movable block has a four-byte poke header followed by the request. The command is at request +0, source at +4, optional string at +6, length at +30h and payload at +34h. The compiler-generated size constant is 3Ah including the header. After unlock and SendMessage the original reads the request again, then dispatches commands 1..18. The disassembly distinguishes signed status, unsigned type, long index, handle-valued data transfer and a 26-byte record copy. A single reply pointer covers the two cases needing multiple accesses. Scalar cases use the lock result directly. Unknown commands reach the epilogue without an explicit return value. The reconstruction preserves these original behaviors including unchecked allocation results.
- SetDevicePalette uses the escape query word as its loop index and packs the channels with a DWORD green shift. SetUpPalette's low-depth arms save or restore the system colors independently of the query. Only the palette-mode fallback depends on GetDeviceCaps after a failed query. The two inlined calls use separate query storage from their caller. InitPalette uses the admitted unsigned MyPow loop, a signed low-word count for the modulo-15 fill, both ends of the RGB range, and EGA at the next 16 positions on both ends when the remaining count is at least 32. The fallback creates 16 RGB entries. ClosePalette retains the admitted delete and reset.
- Proposed provenance is EXACT_NATURAL for both. No steering constructs, inline assembler, volatile declarations, padding locals, profile changes or modified objects. The command name storage is an ownership split required by the existing table definition.

## NEGATIVE | Whole-unit controls

- The SDK RGB macro's WORD shift on green reduces the SetDevicePalette span from 186 to 156 and SetUpPalette from 566 to 552. With the DWORD green shift both spans and both RGB loops agree. Making both color arrays explicitly based on SIMANT_DATA_GROUP shortens InitPalette from 718 to 710. The missing DS restore at +01B1 and selector reload at +01E0 show reuse across the loops. An ordinary far egargb and based rgb reproduce the observed separate regions. Both names still resolve to segment 8.
- Letting uninitiated ACK fall into default emits a jump at +0014 in place of the first argument push. Its aligned span grows by two. Replacing the typed poke and data field with a byte-pointer addition gives DI to command at +0030 and grows GtAppToGateway by eight. Separate block reply pointers introduce two dead stores starting at +0275, growing the same body by six.
- Defining the 19 public pointers directly with literal initializers does give all four correct code spans. The matcher rejects the 19 F1/T0 location-3 data fixups and the resulting uncovered relocation and literal verdicts. The delivered unit relies on the already admitted table and proves its entire private target pool independently. No verifier exception was necessary.

## HYPOTHESIS | Scope of the evidence and tool friction

Historical filenames, the exact declaration spelling, the unused request word and the internal fields of the 26-byte record remain unknown. Object equality proves the measured extents and bindings. It cannot prove a unique historical source. No remaining matching blocker. No promotion, publication, whole-image rebuild or game execution was attempted.

Despite the factory's read-only description, context.py writes a cached packet on a symbol query. I moved the new GtAppToGateway.json packet from build/context into this worker directory after verifying its contents and directed subsequent packet writes here. No shared packet was left by this run.

For supervisor intake use `gateway.c` with `--component text:7D3E --profile unit` and `palette.c` with `--component simant:45E4 --through simant:4C0C --profile unit`. The latter spans five topology components.
