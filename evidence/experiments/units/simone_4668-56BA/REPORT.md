# SIMONE_MODULE spider and digging

## PROVEN | Both whole members pass

MSC 7.00 under Windows 3.1 produced the same raw OMF bytes as the three emulated passes for each unit. Both comparisons returned STRONGLY_SUPPORTED_MEMBER. The matcher inferred private placements. Every public, alignment byte, literal and semantic fixup passes. No issue, scaffold, helper stand-in or remaining blocker. All nine previously admitted functions still match. The two units cover 15 open functions and 7,850 open body bytes in the ledger at this run. No promotion or image build was performed.

Run `python -B build/workers/q-spiderdig/reproduce.py` at the repository root. An optional argument selects spider or digging. The shared generate.py has one generator per unit. It reads the DOS checkout and expands only the referenced header defines. Both generated files use ASCII and LF. The only compiler setting tested was the updated global command.

~~~text
CAPCL /c /FoOUTPUT.OBJ /AL /G2 /Gs /Oegilwz /Ob2 /GA /NTSIMONE_MODULE INPUT.C
~~~

The script verifies the toolchain lock, runs c2_emu in memory, then invokes real CL once per winning source in an isolated DOSBox-X session using private copies of Windows and MSC. It checks completion, rejects warnings, compares raw objects and scores the real objects with omf.parse and library_match.compare_member. TMP and TEMP are W:\. RESULTS.json records both hashes, compiler arguments and logs, complete comparison totals, prior ledger sources and per-public codegen_diff.diagnose output. Offsets in the public rows are NE addresses. Candidate offsets are relative to the OMF contribution. The diagnostic opcode totals have no independent proof credit. All first differences are null. Intervals below are half-open and offsets are hexadecimal.

| Unit | NE contribution | Bytes | Literals matched | Fixups matched |
|---|---|---:|---:|---:|
| spider | 0005:4668..56DA code | 4,210 | 3,188 | 450 |
| spider | 000A:C436..C472 CONST | 60 | 0 | 30 |
| digging | 0005:16AE..2A16 code | 4,968 | 3,954 | 413 |
| digging | 000A:230C..2314 _DATA | 8 | 8 | 0 |
| digging | 000A:C3FC..C424 CONST | 40 | 0 | 20 |

## Spider

### PROVEN | 7 of 7 exact

DOS simulation/spider.c (0CDB) maps in order to MAPSYM segment 5, indices 105 through 111. _InitSpider follows _AddRock3. _SGetDis ends the unit before _IsValidLocation, the start of life_tiles. The selector-free last function belongs here despite the candidate range split in docs/build-topology-units.md. The 4,205 body bytes include 65 previously admitted bytes in _KillSpider and _SGetDis. The five open functions include the 387-byte _SpiderScan, reported MEDIUM by xver show and omitted from the four-function shortlist. This raises the open total from 3,753 to 4,140 bytes. The code includes five additional alignment bytes. All 1,475 opcode rows and 41 LINK translations pass.

The 7,232-byte spider.obj has SHA-256 9a429d5cadece949771f6f2e574cadba243d33ce269de090ef752c67722c53cb in both builds.

### STRONG | Inline calls and complete DOS delta

_MoveSpider expands _ScanForAnts, _KillSpider and both uses of _SGetDis. It still calls _SFoundAnt and _SpiderScan three times each. All seven definitions remain public and far.

1. Expand constants from yard_ids.h, audio_ids.h, pictures_ids.h and strings_ids.h. Declare SpidDir, SpidX, SpidY, MeLocX, MeLocY, MePlane, LifeA, MeType, MeDir and MapA near. Give AlistT, AlistX and AlistY a common SIMANT_DATA_GROUP based declaration. Keep the other DOS distances and array dimensions.
2. _SpiderScan tests SMode for SPIDER_STATE_DYING and returns -1 before initializing the scan. Move the dir, sx, sy, found and killed initializers below this test. Win16 +0006 through +0019 contains this guard, including the early return and alignment. The remaining DOS scan, including its kill counter, is unchanged.
3. In _MoveSpider when the pursued ant changes identity under player control, write SuserX and SuserY directly from the shifted positions, then copy them to MeLocX and MeLocY. The old x and y values have no later use on this path. This restores the DS load at +05F2, the shared autotrack test at +021A, and all four position bindings.
4. In _ScanForAnts place i and j before x, y and count and declare the loop indices register int. Keep the loop and all expressions unchanged.

### NEGATIVE | Emulated controls

With declarations alone _MoveSpider grew six bytes and _SpiderScan lost 20. The guard restored the latter. Chaining through the DOS locals or using a positive MeMode guard left the six extra bytes. An explicit shared autotrack label made _MoveSpider 42 bytes short. Direct coordinate copies in Y then X order were four bytes short or placed the wrong coordinate bindings. The X then Y source order reproduced the emitted Y then X loads.

With the corrected _MoveSpider and ordinary DOS loop declarations, the only bad literal bytes were the two BP displacements at _ScanForAnts +0037 and +003A. Declaring the indices first moved the difference into the inline copy at _MoveSpider +031E and +0321. Commuting the expression had no effect. Register indices in the DOS order left both pairs wrong. Declaring them first with register matched both. These comparisons concern the order of the two operands of x + i. The same stack homes and register roles survive.

### HYPOTHESIS | Provenance

For conservative EXACT_STEERED review, disclose the i and j declaration order and register hints for the standalone and inline operand orders. The direct Suser assignments model the observed data flow and enable the common tail. Their spelling is uncertain. This is a narrow A11 observation about inlining, with no evidence that register generally chooses physical registers.

## Digging

### PROVEN | 17 of 17 exact

DOS simulation/digging.c (14EE) maps in order to MAPSYM segment 5, indices 48 through 64. _DigMyNewHole follows _SRand256. _FloodNestB ends immediately before _CompactListA. The topology candidate range also includes later list and map routines. The DOS boundary, the inlined routines, the private table and the shared selector of both exit maps support this narrower member. The unpaired _FloodNestB matches the DOS file's final definition without body edits. Its 60 bytes bring the nine listed open functions to ten and 3,650 open bytes to 3,710. The seven admitted functions are _DigMyNewHole, _CanBeHouseHole, both _DigTileThem functions, _RIsItDirt and both _FixExitMap functions. They account for 1,252 of the 4,962 body bytes. The remaining six code bytes are alignment. All 1,990 opcode rows and 77 LINK translations pass.

The 7,778-byte digging.obj has SHA-256 191a0455bd2da16770983cfd642c73f8ac8ba2024c902fc172c23993a8e93f1a in both builds.

### STRONG | Inline calls and complete DOS delta

_CreateNewHole and both _MakeNewHole functions expand _HoleBorder. Both _MakeNewHole functions expand _CanBeHouseHole. _CreateNewHole, _DigMyTile, _MakeNewHoleR and _DigTileB expand _DigTileR. Each _SmoothEdges function expands all four _RIsItDirt calls. _DigTileB, the smoothers and exit-map updates remain calls where used. All 17 definitions remain public and far.

1. Expand the referenced world_ids.h constants. Use near MapA, MapB and MapR and SIMANT_DATA_GROUP based ExitMapB and ExitMapR. Make the eight DOS hole_border_tile_ids bytes static near. The table has no MAPSYM public and is addressed at DGROUP 230C. All dimensions and values are unchanged.
2. In _DigMyTile give each colony an explicit y == 1 dig inside the y <= 1 arm and an else dig for deeper tiles. The compiler joins the two black calls. Red has separate inlined paths after the row test, with a shared tail. The DOS early return had only one red expansion.
3. In _CanBeHouseHole return zero below 0x5E after testing values 0, 2 and 3. Flatten the following upper bound and equality tests. The standalone function stays identical.
4. In _HoleBorder compute nx before ny as the two _FixExitMap bodies do. Read MapA[nx][ny] into unsigned char v before comparing it with WORLD_YARD_HOLE. This preserves the direction table lookup and eliminates the extra address spill at +0041.
5. In both _SmoothEdges functions accumulate the north bit with |= in both paths, as for the other three directions. Bits starts at zero. This produces the zero in DX at +007B and the delayed store at +0082. All other bodies are unchanged.

### NEGATIVE | Emulated controls

With the three near maps and private table, the first build emitted 4,848 code bytes. _DigMyTile was 152 padded bytes short and each smoother was two bytes long. Those differences disappeared with edits 2 and 5. The original _HoleBorder order added ten bytes in the separate function and both _MakeNewHole callers, and lost two in _CreateNewHole. Reversing the coordinate calculations fixed all three callers, leaving one redundant three-byte store in the standalone body. An explicit tile pointer changed the frame. Positive guards and continue forms retained the store. A named value removed it, with int and unsigned char giving the same object.

Separate far exit maps emitted 42 selector bytes and conflicting placements. Both original exit-map loads require C422. The shared based declaration emits 40 bytes. A compound range check in _CanBeHouseHole still left 101 literal mismatches in the callers despite all 433 fixups passing. The early return places the zero case directly after the lower bound in both inline copies and resolves these mismatches.

### HYPOTHESIS | Provenance

The branch forms, common direction-bit accumulation and named tile value are plausible natural source. For conservative steering review, disclose the equivalent _DigMyTile branches for duplicated inline sites, the early _CanBeHouseHole rejection for block order, _HoleBorder coordinate order and v for index allocation and spill elimination, and the north |= spelling for zero reuse. None requires an extra runtime action. Historical spelling and exact command-line uniqueness remain unknown.

## Tool friction and integration

The local CLFlags front end rejects z. The reproducer uses the captured full_ga pass arguments from i-flags/MATRIX.json with only the segment substituted, verified by real CL object equality. A public placement conflict prevents strict comparison of all later functions. Padded span deltas separated common helper changes from the first bad caller. When the CONST base conflicted, comparing each reference's OMF addend with its original slot exposed the two exit maps sharing one selector. No changes were made to the shared tools or ledger.

The supervisor can review the steering disclosures and integrate each complete member in place of its prior individual and scaffolded sources under the global flags.
