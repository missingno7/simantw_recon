# q-strategy | Three SIMTWO_MODULE units

## PROVEN

MSC C/C++ 7.00 under Windows 3.1 in a private DOSBox-X session produced the same raw OMF bytes as the three emulated passes for each source. All three are STRONGLY_SUPPORTED_MEMBER. The matcher inferred private placements. It found no issues, stand-ins or scaffolds. The 44 exact extents include all 33 prior admissions and 11 previously open bodies (3,799 bytes). No canonical admission or linked-image check was run. All ends below are exclusive.

| Source | NE 0007 | Code incl. padding | Prior exact / open | Now exact / open | Literals | Fixups | LINK translations | Aligned opcodes |
|---|---|---:|---:|---:|---:|---:|---:|---:|
| strategy.c | 0000..1378 | 4,984 | 16 / 6 | 22 / 0 | 4,024 / 4,024 | 436 / 436 | 5 | 1,973 / 1,973 |
| tutorial.c | 78CA..8176 | 2,220 | 1 / 3 | 4 / 0 | 1,586 / 1,586 | 309 / 309 | 7 | 820 / 820 |
| world_generation.c | 5A70..6EFE | 5,262 | 16 / 2 | 18 / 0 | 4,102 / 4,102 | 585 / 585 | 11 | 1,849 / 1,849 |
| Total | | 12,466 | 33 / 11 | 44 / 0 | 9,712 / 9,712 | 1,330 / 1,330 | 23 | 4,642 / 4,642 |

### Reproduction

Run `python -B build/workers/q-strategy/reproduce.py` from the Win16 root. Optional arguments select units by basename. Use `--emu` for diagnostics only. The shared generate.py has one generator for each source, in descending order of actual open bytes. It reads D:/Prog/simant_recon/src/simulation and the referenced DOS headers. All generated files stay beside the script.

The only command is `CAPCL /c /FoOUTPUT.OBJ /AL /G2 /Gs /Oegilwz /Ob2 /GA /NTSIMTWO_MODULE INPUT.C`. The real builds use fresh mounted copies and verify the toolchain lock. The in-memory builds use the corresponding CL driver arguments captured in i-flags/MATRIX.json, reproduced in RESULTS.json. Both consume identical LF source. The script compares whole objects, checks every public against MAPSYM, and scores with omf.parse and library_match.compare_member against the original EXE, SYM and SDK imports. codegen_diff.diagnose supplies the extents and diagnostic instruction counts. RESULTS.json records prior ledger status, both object hashes, contributions and individual results. An exact function requires the complete member and its matching known extent.

| Object | Bytes | SHA-256 from both engines |
|---|---:|---|
| strategy.obj | 8442 | 5c32432e4845d3c9a3fdcc16fd007fee37b75cd46cff3b4260917c1363eeabe8 |
| tutorial.obj | 4225 | 3ac32e375e000fd5687c85030d136bb98c47eed7f628c5e12ec3ff69fd336b00 |
| world_generation.obj | 10345 | 01f3a6880608c0269fb537da3375db12f41f5f49d11da8fa815716111134f198 |

### Scope correction

The LOW _DoUserButton pair reuses DOS RandYard on the evidence of a single constant, 0x7bc. The CONFIRMED Win16 _RandYard at 0007:6086 has the DOS call sequence and occupies the corresponding third position. All 18 DOS bodies including RandYard compile strictly in order in one SIMTWO object. _DoUserButton (0001:04C4..08A6) calls SetUserButton, SetMenuEntries and SetPause and imports USER services. It shares DGROUP selector BE70 with MAINWNDPROC and BE78 with UpdateWindows. This places it in the shell component covered by the q-shell and q-controls assignments, outside the three simulation translations. No match is claimed for that separate UI function. The assignment's tutorial list omits the CONFIRMED _LessonDone. Its open 627 bytes are included here.

## STRONG | Source and inlining evidence

All units retain DOS definition order and far calls/returns. Each replaces the DOS introduction and includes with a module comment and referenced constants from the named headers. Other declarations, dimensions, and bodies remain as in DOS except as listed. The inlining map compares source calls with surviving calls and the verified LINK transformations. Each expanded helper also retains a public definition.

### strategy

- SYM #0..21, GetStrategy through Bounce, followed by InitSimYard. The code includes 8 alignment bytes, 4,024 literals and 408 fixups. CONST occupies 000A:C4BE..C4F6 with 28 selector fixups. Prior open bodies were GstrR, ForceModeA, ForceModeB, GetNewMode, GetNestDir and GetAlarmDir (1,743 bytes).
- Near DGROUP variables are MePlane, MeLocX, MeLocY, SpidX, SpidY, HealthB, BpopT, CastePopB, CastePopR, HealthR, RpopT and MapA. A/B/R list and pheromone arrays use SIMANT_DATA_GROUP based declarations.
- GetNestDir uses i for the initial Bounce result and value for both GetDir results. GetAlarmDir uses r for both Bounce and the subsequent scent sample, dropping value. These are the only body edits.
- GetStrategy expands GstrB. GstrR expands StartAttack. GetNewMode expands GetNewModeB and GetNewModeR. GetNestDir, GetAlarmDir, GetRandDir, GetDefendDir and GetRedDefendDir expand Bounce. The two defence routines still call GetNestDir.

### tutorial

- SYM #98..101, Feedback through LessonDone, between OverlayInsideTiles and db_Exists. Code has 2 alignment bytes, 1,586 literals and 292 fixups. CONST at 000A:C65C..C67E has 17 selector fixups. Feedback, RunTutor and LessonDone were open (1,270 bytes). GiveLesson remains exact.
- Spell Point as two ints x,y. Near DGROUP variables are MeHealth, HealthB, BpopT, MeLocX, MeLocY, MePlane, MapA, MeType, MapPlane and YardMode. Declare MeLocX before MeLocY to recover the load order in sums. Use far cdecl for win_IsWinInFront. Bind AdviceFeedbackEnabled to OptionStates[4] (0008:85FA, base 85F2). PherMapA stays far and byte indexed.
- GiveLesson case 43 advances TutLesson and falls through to the help buttons dialog at 44. LessonDone tests LessonTemp separately in lessons 8, 30, 43, 46 and 50 in lesson order. Each false case breaks to the final return 0. Case 30 also preserves the conditional alarm reset. Removed DOS-specific formatting note.
- Feedback expands RunTutor. Both copies retain calls to GiveLesson and LessonDone. MSC generates the two cached far addresses from unmodified DOS RunTutor. The byte loop in GiveLesson produces the target word stores.

### world_generation

- SYM #65..82, InitSimVars through ClrArrays, between PillFoodTile and goStepRight. The 8 padding bytes, 3,982 literals and 518 fixups in code are covered. Four near tutorial tables occupy 000A:25F0..2668 (120 literal bytes), CONST at 000A:C5A8..C62E has 67 selector fixups. AddFood and ClrArrays were open (786 bytes).
- Make DOS public scalar definitions external. Declare QueenStorageR/B, MapA/B/R, LifeA/B/R, HealthB/R, ForSaleState, MapPlane, YardMode, MePlane, MeLocX/Y, MeBase, ELayerMode, MeColor and MeType near. Use SIMANT_DATA_GROUP based declarations for both ExitMaps, pheromone arrays, YMapSeeds and all ant list arrays. YMapPopB/R remain far. Bind the sine resource pointer to FracSineTab. Mark the four static tutorial arrays near.
- Remove DOS-only frame comments and unused RandWorld y. In both PlaceBlackQueen and PlaceRedQueen advance x by two before the final queen constructor call. All other bodies, including the seed loop, fracCOS, AddFood and ClrArrays, use the DOS expressions.
- RandWorld expands PlaceRedQueen but calls PlaceBlackQueen. Both placement routines expand their corresponding constructor, including MakeRedQueen in RandWorld. fracCOS expands fracSIN. AddFood expands both trigonometric calls, including the nested sine. RandYard retains ClrArrays and RandWorld. GenerateTutorial retains RandYard and both ant additions.

## HYPOTHESIS | Provenance

No artificial steering constructs were introduced. The proposed sources use ordinary locals, declaration order and equivalent control flow. For review, the two strategy scratch-variable reuses change stack allocation, tutorial coordinate declaration order changes commutative operand order, repeated lesson tests affect branch sharing, and the queen x update affects reuse of an inlined argument. The exact original spelling and uniqueness of the compiler command remain unknown.

## NEGATIVE | Controlled observations and tool friction

- Strategy with platform edits alone was 4,976 bytes. GetNestDir lacked the stores at +0137 and +0172. Reusing value for GetDir restored those stores. Keeping nx for Bounce still required a 16-byte frame. Using current gave 14 bytes but BP-2 at +0098 instead of BP-4. The C2 home trace places i at BP-4 and value at BP-2, explaining the successful reuse of i. GetAlarmDir with a separate value used ENTER 6 instead of 8.
- Tutorial with grouped DOS markers yielded 631 bytes for LessonDone. Changing the shared false return to a break yielded 629, with the shared test at +0133 instead of +01E8. Restoring one condition per numbered lesson produced 627. Early placement errors for CONST disappeared with the code corrections.
- World generation with x + 2 in the calls was 5,292 bytes. PlaceBlackQueen +00AB stored the argument to BP-10 instead of SI. Both queen placements and the inlined red placement in RandWorld each cost ten additional bytes. Updating x before the calls fixed all three. Dropping the unused DOS y left the member strict.
- The catalogue and local CLFlags do not support the entire explicit command in this checkout. The captured pass arguments avoid profile substitution. The strict matcher rejects inconsistent public bases before individual comparisons, so inspect padded spans first. The pairing list can duplicate a DOS address and omit a real open member. Joining the contiguous SYM range to recipes() resolved both. No remaining blocker in these units.

