# q-patches | SIMONE_MODULE

## PROVEN | Three strict members

The three DOS modules each reproduce one contiguous Win16 member. All 64 bodies match, including 42 admitted controls and 22 previously open functions (6,451 unpadded bytes). All three real MSC 7.00 objects equal the emulated objects byte for byte. All return STRONGLY_SUPPORTED_MEMBER because the matcher infers private placements. No issues, scaffolds, helper stand-ins or blockers remain. These are worker results. The supervisor owns admission and whole-image validation.

Run `python -B build/workers/q-patches/reproduce.py` from the Win16 repository root. The shared generate.py contains one generator per unit. It reads src/simulation in D:/Prog/simant_recon, substitutes only referenced constants from its headers, updates the unit comments and normalizes blank lines. It retains function order, far calling conventions and all DOS declarations and bodies except the changes below. The program verifies the toolchain lock, builds each source in memory and with CAPCL under Windows 3.1 in a private DOSBox-X session, then requires raw object equality. Each real build used INPUT.C, /c /FoOUTPUT.OBJ and only the updated global command:

```
/AL /G2 /Gs /Oegilwz /Ob2 /GA /NTSIMONE_MODULE
```

All passes succeeded and real CL logs were clean. RESULTS.json includes both hashes, contribution and prior-status details and per-public codegen_diff diagnostics under settings.global. Offsets in the public rows are NE addresses, candidate offsets are member-relative and sizes exclude inter-public padding. Exact requires a passing library_match.compare_member result with a known equal extent. The 4,593 aligned opcodes are diagnostic. Use --emu-only [unit ...] for diagnostics without DOSBox or changes to RESULTS.json.

| Unit | NE 0005 range, end exclusive | Prior exact/open | Now exact/open | Code incl. padding | Literal bytes equal | Fixups equal | LINK translations | Opcodes |
|---|---|---:|---:|---:|---:|---:|---:|---:|
| map_patches | 3100..4668 | 12/11 | 23/0 | 5480 | 4781/4781 | 305/305 | 83 | 2314/2314 |
| food_water_counts | 04DE..147C | 15/9 | 24/0 | 3998 | 3298/3298 | 324/324 | 30 | 1574/1574 |
| ant_lists | 2A16..3100 | 15/2 | 17/0 | 1770 | 1350/1350 | 208/208 | 3 | 705/705 |
| Total | | 42/22 | 64/0 | 11248 | 9429/9429 | 837/837 | 116 | 4593/4593 |

The ranges use MAPSYM indices starting at zero, DOS module order, xver evidence and the strict placements. The larger selector-based ranges in docs/build-topology-units.md combine adjacent modules, sometimes splitting off selector-free prefixes. No extra Win16-only bodies were required. Inlining below is inferred from source calls, target disassembly and verified calls in each complete object. Every inline helper also retains a standalone body.

## map_patches

**PROVEN.** DOS S18/384C corresponds to indices 82..104, _MakeMap through _AddRock3, followed by _InitSpider. _MakeMap precedes the first selector at _MakeHousePatch. Body bytes total 5470, including 3364 previously open. Code has 4698 literal bytes and 302 fixups. DGROUP _DATA at 2314 has 83 initialized bytes in 85 bytes. OMF initialized ranges relative to that base are [0,65), [66,75), [76,85). The two alignment holes have no initialized byte claim. CONST at C430..C436 holds three selectors. OMF SHA-256 is `d73bffca4d9eac33144d2f1bd4c0849715990df85b71bd7571027b9faeebfdc9`.

**STRONG.** MapA is near, RT3 and RT5 are based in SIMANT_DATA_GROUP. The five private plug, knob, penny and clip templates are near with unchanged shapes and contents. In AddRock5 and AddRock3 the first pass assigns the mask byte to the existing int t and tests it for nonzero, mirroring the drawing pass. All other bodies are unchanged.

MakeHousePatch expands FillMap, MakePenny and MakeClip. Both carpet routines expand FillMap and MakeLint2. MakeKitchenWall expands FillMap. MakeSink expands FillMap and MakeKnob. Both TileFrame routines and FillMapLegs expand FillMap. The two MakeOutlet routines expand FillMap and the corresponding MakePlug. AddRocks keeps six calls to each rock helper.

**NEGATIVE / steering.** With only data edits, AddRocks grew 1632 bytes and both AddRock offsets shifted. OMF SHA-256 was `50e03e7f57f7216eb4039157336678c69b746e9bd72e3bca21f0b0975e164c81`. The two first-pass assignments restored the calls and every placement. Conservatively review as EXACT_STEERED for using t in the two validation tests to suppress inlining. The assignments change no observable result. The precise inline cost formula is unknown.

## food_water_counts

**PROVEN.** DOS 0BE8 corresponds to indices 5..28, _CountAnts through _TryAntTheme, between _CreateSimPats and _SGIRand. Body bytes total 3991, including 2519 previously open. Code has 3290 literal bytes and 302 fixups. DGROUP _DATA at 22BE..22C6 contains both four-byte direction arrays. CONST at C2D2..C2FE holds 22 selectors. OMF SHA-256 is `e5c7e92b45c595507b87fb18299c4b2b3b1a12228c1d9cbc3ece1c7f5fb051ca`.

**STRONG.** Use near MapA/B/R, LifeB/R, BpopT, RpopT, RainOn, ColonyTotalRed, MeType, MeColor and CastePopB/R. AlistT, BlistT, RlistT, all six PherMap arrays and ExitMapB/R are based in SIMANT_DATA_GROUP. RxTab, RyTab, BpopT and RpopT become extern as Win16 allocates those publics elsewhere. Both food_walk arrays become static near, preserving unsigned 0xff. CountAnts references YMapPopR[8][16] at segment 8 offset 0164. The DOS tail starts two rows later, so the index becomes SRand1(6) + 2. The resulting displacement is 0184. The stale DOS confidence comment is removed.

FullCount expands CountUpdate and retains CountAnts. DoWater expands AddWater and DropWater and retains PlaceDrop. DropFoodA expands FoodFall. Both PlaceEgg functions expand InNestBounds.

**NEGATIVE / provenance.** The DOS yard branch in DropFoodA yielded 296 bytes. It reloaded BX from BP-12 at +006C before the shared map increment and aligned the following branch. A shared FoodA increment with the original high-tile arm first yielded 294 bytes and a separate increment at +0114. Reversing the arms with duplicated returns still yielded 296. With the low tile first, assign 0x48 for v below 0x48, otherwise increment the tile, then increment FoodA and return 1 once. This gives 292 bytes and the original backward branch to +006C. Other controls including a shared label, early rejection, a floor local, a pointer local, combined house conditions and recomputing from v missed that layout. The single successful yard update is ordinary factored C. No artificial temporaries. For conservative EXACT_STEERED review the only equivalent control-flow choice is the low-tile-first shared yard success path in DropFoodA.

## ant_lists

**PROVEN.** DOS 0EC1 corresponds to indices 65..81, _CompactListA through _ClearListR, between _FloodNestB and _MakeMap. All three CompactList bodies precede the first selector. Body bytes total 1760, including 568 previously open. Code has 1350 literal bytes and 202 fixups. The only other contribution is DGROUP CONST at C424..C430 with six selectors. OMF SHA-256 is `b9b73e96ae8c7a214b597ee27bbeb3b5cef95733d371ac3b49c8bdc564742697`.

**STRONG.** MapA and LifeA/B/R are near. All fifteen list arrays are based in SIMANT_DATA_GROUP. RemoveFromAList reads AlistX and AlistY into int x and y before clearing LifeA[x][y]. ExitHole increments ListIndexA directly if below capacity. Otherwise it compacts and increments only if the resulting length permits. The preceding slot write and success return remain unchanged. ExitHole expands CompactListA. GetFromAlist retains the call to RemoveFromAList.

**NEGATIVE / steering.** Data edits alone left ExitHole six bytes short at the capacity branch (+00C4) and GetFromAlist 232 bytes long from expanding RemoveFromAList. Repeating index + 1 in the copy arguments shortened the standalone removal by 14 bytes and still allowed expansion. The two coordinate locals retain the original removal body and keep the call out of line. The capacity split restores the two distinct increment paths. For EXACT_STEERED review list these locals, the capacity split, and the twelve checked forward prototypes before CompactListA. The prototypes repeat the signatures for CompactListA/B/R, RemoveFromAList, FindInAList/BList/RList, DrownBList/RList, ExitHole and ClearListB/R. Their specific subset steers the inlined addition order. No fabricated externs or dummy operations occur.

### HYPOTHESIS | MSC7-A11 and inlined symbol order

Run `python -B build/workers/q-patches/inline_order.py` after reproduction. INLINE_ORDER.json records the four fixed-flag whole-unit controls. A read-only alloc_trace hook records the symbol sequence word at sym+6 for the two loop ranges at C2's final allocation snapshot. The index stays in SI and shift stays in DI in all cases.

| Declaration control | Standalone i, shift | Inlined i, shift | Literal mismatches |
|---|---|---|---|
| No forward declarations | 212, 213 | 453, 454 | 2 |
| Omit ClearListR prototype | 254, 255 | 485, 486 | 2 |
| Delivered | 255, 256 | 487, 485 | 0 |
| Also declare BuildAntListA | 256, 257 | 486, 487 | 2 |

The target standalone addition starts at CompactListA+0026 with DI then SI. The inline copy starts at ExitHole+00EA with SI then DI. Both failed bytes are ModR/M operands at 0005:2EA1 and 2EA3. Reversing i and shift declarations alone moves the mismatch into the standalone function. Commuting the sum, changing initialization, using a compound addition or indexing without j did not solve both. Declaring all functions up front with named or unnamed parameters also left the original ordering.

I propose refining MSC7-A11. When a standalone addition and its expanded copy need opposite operand orders, inspect both symbol pairs before editing the expression. Here the inline order reverses when the standalone IDs straddle 255/256. A low-byte ordering effect is plausible. This experiment establishes the specific crossing only. It does not identify a general modulus, original headers or historical command line.

## Tool friction and integration

The local CLFlags parser lacks z. reproduce.py uses its option formatter and replaces -On with the captured -Oz ordering for C1 and C2, matching i-flags/MATRIX.json full_ga. Real CL receives the explicit command unchanged. Public placement failures can hide caller growth, so --emu-only prints all spans before any opcode interpretation. The extra trace is useful when only a commutative operand pair differs.

The supervisor should review the disclosed steering and run the canonical whole-unit gate on all three sources. Preserve the ant-list declaration context during integration. No worker publication, shared ledger edits or image claims were made.
