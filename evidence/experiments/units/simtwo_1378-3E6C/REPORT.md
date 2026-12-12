# SIMTWO yard and surface creatures

## PROVEN

Adding `/Oz` to each fixed-source `/Ob2` control restores both loop-invariant far addresses. Both objects pass `library_match.compare_member` as **STRONGLY_SUPPORTED_MEMBER**. All 43 publics match, including all 30 prior admissions and the 13 open functions. There are no issues, stand-ins or scaffold contributions. Nothing has been published.

| Unit | NE 0007, end exclusive | Code | Prior exact / open | In object | Prior body bytes exact / open | Literal match | Fixup match | LINK translations |
|---|---|---:|---:|---:|---:|---:|---:|---:|
| yard | 1378-3EF8 | 11,136 | 14 / 10 | 24 / 0 | 2,973 / 8,148 | 9,120 / 9,120 | 1,261 / 1,261 | 8 |
| yard_creatures | 3EF8-5A70 | 7,032 | 16 / 3 | 19 / 0 | 2,925 / 4,101 | 5,550 / 5,550 | 652 / 652 | 3 |

Body sums exclude 15 and 6 bytes of padding respectively. Prior status is joined by SYM name against src/recovery.json. Beyond the four high-confidence open yard pairs the same range includes open SimKidOutside, GetMowDir, MowerFall, Reproduce, StartMigrate and EndMigrate. The second range includes the three open pairs DoAntLions, DoPillar and MakeAPill.

### Winning recipes and raw OMF SHA-256

Both engines produced identical objects. Common switches are `/c /FoOUTPUT.OBJ /AL /G2 /Gs` with `INPUT.C`.

- **yard** `/Oegilwz /NTSIMTWO_MODULE /Ob2`, 18,972 bytes, `d419e41a44cfbe4d666b9a211f6540887f0cadf646f5f45bbde3a805f9d8d55b`
- **yard_creatures** `/Oeglwz /NTSIMTWO_MODULE /Ob2`, 10,793 bytes, `cd5dddb5963cc863f5fcb9985fb92cec47cae478950b6d4bc13cd0e5a186a4eb`

| Contribution | Location | Bytes | Literals | Fixups |
|---|---|---:|---:|---:|
| yard SIMTWO_MODULE | 0007:1378 | 11,136 | 8,482 | 1,198 |
| yard tables, _DATA | 000A:236A | 638 | 638 | 0 |
| yard selectors, CONST | 000A:C4F6 | 126 | 0 | 63 |
| yard_creatures SIMTWO_MODULE | 0007:3EF8 | 7,032 | 5,542 | 626 |
| lionRing, _DATA | 000A:25E8 | 8 | 8 | 0 |
| creature selectors, CONST | 000A:C574 | 52 | 0 | 26 |

### Fixed-source flag experiment

All rows use MSC 7.00 under Windows 3.1 in a private DOSBox-X session. Reference flags are `/Oegilw` for yard and `/Oeglw` for yard_creatures, both with `/Ob2` last and `/NTSIMTWO_MODULE`. Each change starts from its reference. Both source SHA-256 values are pinned to the preceding round. The `/Ox` row replaces the entire optimization string and retains `/Ob2`.

The two blocker columns give signed padded byte delta from target and aligned opcode matches. Zero is exact in the winning row. A repeated reference delta and opcode count here means the ordinary blocker bytes stayed unchanged. Counts of agreeing publics use public-relative span length and ordinary bytes, excluding relocation fields and far call opcodes. Only the winning row also passes all strict relocation and layout checks. Other settings fail whole-member placement, so their opcode alignments can include untranslated LINK calls. RESULTS.json lists every differing public, first difference and opcode count per setting.

| Change | Yard code | Agree | SimKidInside vs 2,036 | Creature code | Agree | DoAntLions vs 1,758 |
|---|---:|---:|---:|---:|---:|---:|
| Reference | 11,128 | 23/24 | -8, 635/645 | 7,026 | 18/19 | -6, 620/626 |
| Add /Oa | 11,128 | 23/24 | -8, 635/645 | 7,026 | 18/19 | -6, 620/626 |
| Replace /Ow with /Oa | 11,124 | 21/24 | -8, 635/645 | 6,998 | 17/19 | -10, 617/626 |
| Remove /Ow | 11,170 | 14/24 | -4, 633/645 | 6,996 | 15/19 | -10, 616/626 |
| Explicit /Oc | 11,128 | 23/24 | -8, 635/645 | 7,026 | 18/19 | -6, 620/626 |
| /Oc- | 11,128 | 23/24 | -8, 635/645 | 7,026 | 18/19 | -6, 620/626 |
| Explicit /On | 11,128 | 23/24 | -8, 635/645 | 7,026 | 18/19 | -6, 620/626 |
| **/Oz replaces default /On** | 11,136 | 24/24 | **0**, 645/645 | 7,032 | 19/19 | **0**, 626/626 |
| Remove /Ol | 11,046 | 16/24 | -20, 629/645 | 6,964 | 8/19 | -30, 580/626 |
| Remove /Og | 11,280 | 10/24 | +54, 586/645 | 7,062 | 8/19 | -22, 568/626 |
| Toggle /Oi (off, on) | 11,128 | 23/24 | -8, 635/645 | 7,026 | 18/19 | -6, 620/626 |
| /Ox | 11,170 | 14/24 | -4, 633/645 | 6,996 | 15/19 | -10, 616/626 |

CL passes `-Oc` and `-On` by default. Explicit `/Oc` and `/On` leave the raw reference objects unchanged. `/Oc-` removes the C2 option with no object change. `/Oz` removes `-On` and adds `-Oz` in C1 and C2 for both units. C3's command stays identical. Thus the effective n/z toggle is a single driver change. CL warns D4002 on `/On-` and `/Oz-`, ignoring the trailing minus. Both malformed probes are recorded under rejected and excluded from scoring.

**Only /Oz restores either hoist.** Every other valid row has two offset references in the affected public and no corresponding selector immediate. The winning row has one offset and one selector at the pre-loop save in each public. No flag fixes the hoist at the expense of another public. Removing /Ow makes the yard size deficit smaller but loses two aligned opcodes in SimKidInside and nine other agreeing spans. Replacing /Ow with /Oa loses SimKidOutside and GetMowDir in yard and MakeAPill in creatures.

- **SimKidInside** starts at 0007:20B6. The first difference was ENTER 1Eh instead of 22h. At +072B the winning build saves Tindex (PACK:9B6A) at BP-20h through BP-1Eh. The two fixups are +072C and +072F. LES at +0762 and +0788 uses the saved pointer. The redundant Tindex selector at CONST+54h disappears, restoring the 63-word pool.
- **DoAntLions** starts at 0007:43FA. ENTER grows from 2Ah to 2Eh. At +0161 the winning build saves AntsEatenByLions (PACK:9C6E) at BP-1Ah through BP-18h. The fixups are +0162 and +0165. LES at +055B and +056D uses it. InitAntLions still needs the selector in CONST.

Profile and /Ob1 are identical in the emulated controls. Yard emits 8,730 code bytes with 2,744/3,693 opcodes and creatures emits 4,118 with 1,324/2,618. Under /Ob2 the reference scores are 3,662/3,693 and 2,603/2,618. The winning builds reach 3,693/3,693 and 2,618/2,618.

### Reproduction

Run `python -B build/workers/p-yard/reproduce.py` from the Win16 root. It regenerates and checks the fixed C, verifies the toolchain lock, builds the flag matrix with real CL, runs the profile and inline controls in c2_emu and checks exact object equality across engines for both reference and winner. It scores the complete OMF via omf.parse and library_match.compare_member and records codegen_diff.diagnose for every public. The saved real builds of this round are under runs in the worker directory. The reference row corresponds to reference.obj and the winner to add_z.obj.

The in-memory wrapper replays the measured C1 and C2 command strings for /Oz. To recapture them, run `python -B build/workers/p-yard/pass_options.py` first. It uses a separate tiny C input and an argument logger for the driver only. No scored build uses a replacement pass. See pass-options.json for the raw strings and warnings.

## STRONG

### Unit boundaries and inlining

SYM 22-45 runs from InitSimYard through EndMigrate between Bounce and InitSow. The catalogue switches from ogi to baseline after GetNearbyPatches, but SimColonies expands Reproduce four times. No call to Reproduce remains. StartMigrate and EndMigrate adjoin it in DOS and SYM, have no selector-pool words to separate them, and match strictly under the same flags. I kept all 24 together. The whole range passes with one flag set despite the catalogue boundary.

- DoSimYard expands SimRain, including SendBoyMsg. It retains calls to SimKidInside, SimKidOutside, SimBird, SimCat, SimDog and SimColonies.
- SimRain and SimKidInside expand SendBoyMsg. SimKidOutside expands SendBoyMsg, GetMowDir, InitGrassMap and MowerFall. GetMowDir expands IsValidYard, NotMowed and SendBoyMsg. Both kid routines still call FootFall.
- SimDog expands FollowCatDir, FollowBoyDir and MakeBark. FollowBoyDir also expands MakeBark.
- SimColonies expands MaintainSwarm, GetNearbyPatches and Reproduce.

SYM 46-64 runs from InitSow through PillFoodTile, followed by InitSimVars. The historical scaffold split at DoPillar does not require separate sources. InitPillar expands InitSow and shares all five sow selector slots. All 19 definitions are retained in DOS order. Repeated helper patterns, the /Ob1 to /Ob2 size changes and same-segment targets support these inferences.

- InitAntLions expands AddRandAntLion, which expands AddAntLion. DoAntLions expands both, SetAntLion and KillAntLion.
- DoPillar calls DoSow, MakeAPill and MakePillFood. It expands PillGetLife, IsPillDead, ReplacePillarMap, StorePillarMap and PlacePillTile.
- MakeAPill expands StorePillarMap and PlacePillTile. IsPillDead expands PillGetLife. MakePillFood expands PillFoodTile with its nested ReplacePillarMap.

All 43 definitions use far returns. The matching call destinations are consistent with LINK translating far calls to NOP, PUSH CS and a near call. Strict comparison verifies eleven translations across the two objects.

### Complete source delta

Both generators replace introductory DOS notes and includes with the referenced constants from the DOS headers. Definitions stay in order. All other distances, types, arrays, initializers, services and executable statements remain as in DOS except as listed. The DOS comments preserved in the generated source describe the original DOS work where they discuss compiler home choices.

**yard**

- Strip DOS address comments on the private tables. Rename main_iteration_count to gameCycles. Use near DGROUP for BoyX, BoyY, DogY, DogX, BoyFrame, BoyHere, BirdOn, CatFrame, CatOn, DogFrame, RainOn, BirdFrame, ForSaleState, YardMode, RpopT, BpopT, LifeA, SpidX, SpidY, MePlane, BirdX, BirdY, QueenStorageB, QueenStorageR, CatX, CatY, ColonyTotalBlack, ColonyTotalRed and CastePopB. AlistT, AlistX and AlistY use __based(__segname("SIMANT_DATA_GROUP")).
- Declare DogX before DogY and BpopT before RpopT. Move CurYardPnt before BoyPx and BoyPy for the order of comparisons in both kid routines. Give it the admitted two-int Point layout and use x/y fields. StartMigrate takes a Point by value, matching the same two argument words and the reload of y. EndMigrate retains the DOS form.
- SimKidOutside computes BoyPy before BoyPx, matching the order already in SimKidInside. The earlier X-first form made MSC cache a BoyPx pointer, added four frame bytes and changed DS and ES usage.
- SimCat names the unsigned long distance returned by GetDis before the test and returns explicitly after the second sound. The first restores the BP frame and the second matches the shared sound tail. FollowBoyDir sets dx before dy, restoring the register and home choices there and in SimDog.

**yard_creatures**

- MapA, LifeA, MeDir and MeType become near. Declare AntsEatenByLions and InitialLions extern far, as Win16 PACK owns them. Bind snd_antlion_effect_noop to myBeginSoundSection, preserving the arguments.
- DoAntLions initializes dir before the search and advances count in the for update on the empty-tile path. The successful path still jumps to next. Use j for the obstacle search counter and the active-state direction scan as well as the ant-list index. This separates the count and j homes at BP-4 and BP-2. The DOS form shared BP-2 and shifted the other homes by two bytes.
- IsPillDead spells out the true and false returns. Its separate body still agrees. In DoPillar the inline expansion now materializes DX as 1 or 0 before testing it against 1.

**Steering disclosure.** No unused workarounds, volatile objects, fabricated inputs or steering-only extra operations in the delivered sources. The explicit return after the second cat sound and the reused j lifetimes are equivalent source choices selected for code generation. For conservative steering review, identify those as steering the shared sound tail and home interference respectively. The Point formal and local spellings are inferred.

## HYPOTHESIS

The two DOS boundaries work unchanged. Inlining across the catalogue split and contiguous private pools support these groupings. The results require neither a split at GetNearbyPatches nor a local optimization pragma. Exact historical boundaries and uniqueness of the flags remain unproven. In particular, toggling /Oi on the reference alone leaves ordinary code unchanged. The fixed-source success resolves the proposed loop investigation at the driver level. No further C2 tracing, DOS object comparison or loop rewriting was needed.

## NEGATIVE

- The first declaration pass reversed the two DogX/DogY operand references in SimDog and BpopT/RpopT in both SimKidInside loop tests. Checking offsets by name exposed what byte masking missed. Reordering those declarations fixed the four population and two dog references before this experiment.
- SimKidInside remained eight bytes short after separating the final loop locals, using a PACK-based Tindex, extracting only the loop, removing the large switch in a diagnostic, folding the assignment into the test, separating zero stores, changing loop syntax or using only a pointer alias. Staging the call result made the compiler save the pointer inside the conditional, two bytes short. Mixing alias and direct access caused the desired pre-loop save with extra reloads and shifted homes. No alias variant is in the delivered C.
- DoAntLions retained direct selector access with the DOS far definitions restored, explicit addition in place of increment or a break out of the scan. Restoring count and j lifetimes solved the allocator difference independently of that motion.
- The DOS IsPillDead boolean expression folded the caller test straight to a branch, leaving DoPillar 16 bytes short. Reordering FollowBoyDir corrected both its own four-byte excess and the six-byte excess in SimDog.

## Tool friction

unit_check.py reproduces the /Ob2 reference objects. Yard requires an explicit ogi profile because of the internal catalogue switch. The checked emulator accepts /Ob2 directly but lacks /Oz in its optimization-letter set. A useful shared change would implement the captured -On to -Oz switch for C1 and C2 and test it against both hashes. Strict comparison stops at inconsistent public anchors for losing builds. Null comparison counts indicate unavailable totals. No shared tools were changed.
