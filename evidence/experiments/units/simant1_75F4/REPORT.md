# SIMANT1_MODULE, yellow player ant

## PROVEN - strict whole member

**STRONGLY_SUPPORTED_MEMBER**, 15/15 functions, 2,439/2,439 aligned opcodes, no issues, stand-ins or scaffolds. The five prior admissions remain exact and all ten open publics now match in the same object. The supervisor owns admission. No ledger, profile or image was changed.

The final build was confirmed once by real MSC 7.00 in a private Windows 3.1 session under DOSBox-X. Its 12,312-byte OMF is byte-identical to the emulated result. Both reported C4713 in GetMyDis at reg86.c line 1022, restarted the function and succeeded. The harness allows just this warning and retains the logs.

- Source SHA-256 `4f0ccc2e9456461b5bb9b20ccd04d4dfedbee08b70a5e77f33e25cdeaf5dc39e`
- Object SHA-256 `c9f2242901c2ae19871a8c658396fcb55ba996110e3dbe3041d774cd19b1c65a`
- Real invocation `CAPCL /c /FoOUTPUT.OBJ /AL /G2 /Gs /Oeglw /NTSIMANT1_MODULE /Ob2 /Oz INPUT.C`
- From the root, `python -B build/workers/p-yellowant/reproduce.py` generates `yellow_ant.c`, checks the toolchain lock, scores seven settings, confirms the selected object with real CL and writes `yellow_ant.obj` and `RESULTS.json`. The script reads the pinned driver arguments and the fixed-source matrix in this directory.

DOS overlay 25, segment 3BA4, maps to one Win16 object. The DOS definition order matches SYM segment 6 entries 89 through 103, zero-based. The preceding public is _GetOutR. The following public is _FillHolesBN at 91DE. This agrees with the more precise four-way division in docs/build-topology.md inside the larger candidate range in docs/build-topology-units.md. The six open xver pairs in the assignment sum to 4,514 bytes. Four additional open functions in this unit total 1,600 bytes. The five admitted functions total 1,022 bytes. The 7,136 function bytes plus 10 padding bytes fill the code range.

| Contribution | Half-open range | Size | Literal bytes equal | Fixups equal |
|---|---|---:|---:|---:|
| SIMANT1_MODULE | 0006:75F4-91DE | 7146 | 5384/5384 | 717/717 |
| _DATA | 000A:22F6-230B | 21 | 21/21 | 0/0 |
| CONST | 000A:C3AC-C3FC | 80 | 0/0 | 37/37 |
| Total | | 7247 | 5405/5405 | 754/754 |

The matcher validated 37 LINK translations. _DATA contains the three DOS WinPrintf strings in order. CONST holds 37 selector words and an uninitialized interval at relative offsets [60,66). The oracle has six zero bytes at 000A:C3E8-C3ED. The reproducer checks that separately. The gap receives no literal credit. All initialized private contributions compare cleanly.

The final source gives these results. Unplaced members lack LINK normalization, so only placed opcode totals can be interpreted as a full comparison.

| Optimization | Inline | Code | Object | Aligned opcodes | Member |
|---|---|---:|---:|---:|---|
| /Oelw | default, /Ob1 | 5916 | 10873 | 1839/2443 | RULED_OUT_MEMBER |
| /Oelw | /Ob2 | 7130 | 12471 | 2237/2443 | RULED_OUT_MEMBER |
| /Oeglw | default, /Ob1 | 5932 | 10784 | 1875/2439 | RULED_OUT_MEMBER |
| /Oeglw | /Ob2 | 7148 | 12314 | 2315/2439 | RULED_OUT_MEMBER |
| /Oeglw /Oz | /Ob2 | 7146 | 12312 | 2439/2439 | STRONGLY_SUPPORTED_MEMBER |

The next table uses /Oeglw for both columns and adds /Ob2 /Oz in the final column. Sizes exclude padding.

| Offset | Symbol | Prior | Default | Final | Opcodes | Fixups |
|---|---|---|---:|---:|---:|---:|
| 75F4 | _DoAntMoveY | open | 1645 | 1793 | 562/562 | 233 |
| 7CF6 | _DoAntSimY | admitted | 351 | 351 | 114/114 | 46 |
| 7E56 | _AnimYellowFight | open | 548 | 545 | 185/185 | 38 |
| 8078 | _AnimYellowInsane | open | 454 | 454 | 158/158 | 39 |
| 823E | _YellowFight | open | 457 | 457 | 161/161 | 49 |
| 8408 | _EnterNest | admitted | 155 | 155 | 45/45 | 26 |
| 84A4 | _ExitNest | open | 477 | 477 | 155/155 | 66 |
| 8682 | _GetMyDis | open | 421 | 421 | 125/125 | 52 |
| 8828 | _GetMyBestDirs | admitted | 256 | 256 | 90/90 | 17 |
| 8928 | _GetMyRandDirs | open | 536 | 536 | 192/192 | 26 |
| 8B40 | _CheckMyBestDirs | admitted | 169 | 169 | 68/68 | 10 |
| 8BEA | _GetMyNextRandDirs | open | 107 | 244 | 98/98 | 18 |
| 8CDE | _GetMyInitialRandDir | admitted | 91 | 91 | 36/36 | 11 |
| 8D3A | _GetMyBestDir | open | 134 | 399 | 154/154 | 28 |
| 8ECA | _GetMyDir | open | 122 | 788 | 296/296 | 58 |

All five admitted controls from `src/recovered/tu_simant1_75F4_DoAntSimY_5_reviewed-4c5876fc17.c` are clean inside this object. The in-memory build uses ordinary functions throughout. No selector fillers or private helper substitutions were retained.

## STRONG - inlining and DOS delta

/Ob2 plus /Og and /Oz is the strongest reproducing hypothesis. All functions also have out-of-line bodies. Call sites in the validated portions of the object support these expansions.

- DoAntMoveY expands EnterNest. ExitNest, GetMyDir and YellowFight stay calls.
- GetMyNextRandDirs expands CheckMyBestDirs. Its calls to GetMyBestDirs and GetMyRandDirs remain.
- GetMyBestDir expands GetMyInitialRandDir and GetMyNextRandDirs, including the latter's CheckMyBestDirs expansion.
- GetMyDir expands GetMyBestDir at its routing sites. GetMyNextRandDirs and GetMyInitialRandDir expand within those paths. Here the compiler retains calls to CheckMyBestDirs. Shared tails leave four CheckMyBestDirs, four GetMyBestDirs, four GetMyRandDirs and two GetDir calls.

The generator retains DOS definition order, array bounds and gameplay decisions. Complete changes follow.

1. Replace DOS commentary and includes with the six referenced definitions from audio_ids.h, windows_ids.h and ant_ids.h. Remove stale DOS-only comments about eliminated locals and the missing return. Normalize blank lines.
2. Keep all fifteen functions far. Use near declarations for JamScentRT, AlarmHere and GetWinner. Keep JamScentBT far as supported by LINK translation. Change win_IsWinInFront from DOS fastcall to far C. Replace the DOS song hook with myServiceSong in the declaration and both animations.
3. Put MePlane, MeLocX, MeLocY, MeType, MeDir, MeScent, MeColor, HealthB, MeHealth, MapPlane and MapA in near DGROUP. Use SIMANT_DATA_GROUP based declarations for the X, Y and T arrays of all three ant lists. The selected pointers stay far.
4. Move MapPlane just before MePlane. The target loads MapPlane into AX and compares MePlane at DoAntMoveY +0474 hex. Move the four LastNew landmark declarations as a group to the beginning, preserving their internal order. This changes GetMyDis call evaluation without editing the sums.
5. ExitNest keeps the initial direction in dir from the outset. Remove the copy from d and initialize i in the for header. The trial direction still uses d. The target keeps the initial heading at BP-8 through the search.
6. GetMyRandDirs reuses i for the scan's x coordinate and then for the turn count. Both use BP-6. GetMyInitialRandDir explicitly returns GetMyRandDirs. The DOS omission loses the AX stores in both inlined callers.
7. AnimYellowFight now retains the entire DOS body. In AnimYellowInsane use an if/else to set count to 32 or 8 and materialize the loop condition in more before breaking on false. The timing tests, tick increments and animation operations stay as in DOS.

## PROVEN - one-at-a-time matrix on the prior delivery

`delivered.c` is the unmodified previous delivery, SHA-256 `3eb7ec875dff70b154265076a99bbde5022edd5a538b5aca9a61f16439c44850`. No later exploratory edits were present in it. The prior /Oeglw /Ob2 object was 7,146 code bytes, with 13 clean functions. `unit_check.py` with explicit `--profile og --extra /Ob2` reproduced its hash in `uc/`. The matrix held /AL /G2 /Gs /NTSIMANT1_MODULE /Ob2 /Oz and changed /Oeglw one choice at a time. Each animation column gives signed span delta in bytes followed by differing ordinary bytes. A smaller difference count is favorable but can reflect a shifted run. The two numbers are diagnostics, with strict credit reserved for a complete match.

| Change | Code | Agree /15 | Fight | Insane | Effect relative to /Oz |
|---|---:|---:|---:|---:|---|
| /Oeglw /Ob2 /Oz | 7144 | 13 | 0, 15 | -2, 117 | Reference |
| Add a | 7144 | 13 | 0, 15 | -2, 117 | Identical object |
| Add c | 7144 | 13 | 0, 15 | -2, 117 | Already on |
| /Oc- | 7144 | 13 | 0, 15 | -2, 117 | Identical object |
| Remove g | 7136 | 7 | 0, 15 | -2, 274 | Insane worse, six regressions |
| Add i | 7144 | 13 | 0, 15 | -2, 117 | Both unchanged |
| Remove l | 7088 | 7 | -20, 331 | -16, 253 | Both worse, six regressions |
| Add n before /Oz | 7144 | 13 | 0, 15 | -2, 117 | /Oz wins |
| Remove e | 8292 | 1 | +8, 403 | -2, 307 | Both worse, twelve regressions |
| Remove w | 7154 | 10 | +4, 113 | 0, 78 | Fight worse, Insane closer, three regressions |
| Replace /Oeglw with /Ox | 7154 | 10 | +4, 113 | 0, 78 | Same tradeoff as removing w |
| Add /Gy | 7134 unpacked | 13 | 0, 15 | -2, 117 | Same bodies in COMDAT records |
| /On last, separate control | 7146 | 13 | 0, 15 | 0, 41 | Reverts to original object, disables /Oz |

The 13 clean spans are all rows except the two animations in the public table. With /Oz on the prior source, Fight still spills cell to BP-12, and Insane loads y into DI at +0006 hex. The latter shortens the span by two bytes and shifts all subsequent public starts. No candidate flag improved either animation while retaining /Oz and keeping all 13 clean. The Windows calling sequence and frame setup agree, so /Gw and /GA were unnecessary.

`python -B build/workers/p-yellowant/matrix.py` replays the matrix from `pass-options.json` with c2_emu and writes `MATRIX.json`. `RESULTS.json` includes the control summary and each public's prior /Oz row. For inconsistent bases, the diagnostic compares spans at each public, skipping relocation fields and far-call opcodes. For /Gy the strict parser stops at CEXTDEF record BC hex. The read-only COMDAT check verifies record checksums, symbol names, lengths and equality with the /Oz control outside the latter's fixup positions. It reports 7,134 function bytes without inter-public padding, equivalent to 7,144 bytes with alignment. This diagnostic cannot establish a linked /Gy layout.

`pass_options.py` adapts the yard driver's argument logger. It uses a tiny separate input for driver observation only. The matrix uses the unmodified compiler passes. CL enables -Oc by default and emits -Oz instead of -On in C1 and C2. The last of /On and /Oz wins. C3 stays unchanged for that toggle.

## STRONG - why the two source changes work with /Oz

`python -B build/workers/p-yellowant/trace_anim.py` captures the three full-unit cases in `ANIM.json`. Neither animation expands a same-file callee. The sibling units' local-lifetime mechanism applies here without any inline locals.

- **AnimYellowFight**. The old named pointer weighs 401C hex and occupies BP-12, pushing all five saved words and n down by one word. With /Oz, direct DOS indexing suffices. The compiler hoists the address to +00B9 hex, stores it at BP-24 and uses it at +0151. The allocator places n at BP-22 and the five saved variables at BP-12 through BP-20. The address has no named home in the trace, consistent with MSC7-A13. This fixes all 15 displacements and preserves 38/38 fixups. With both DOS loops restored the member is 7,152 bytes because Insane still duplicates the count test.
- **AnimYellowInsane**. The DOS for loop gives 460 bytes. Both saved coordinates win registers and count spills. The previous single-test version with a ternary count gives 452 bytes under /Oz. Its preheader use counts for count, y and svX are 4, 3 and 2. DI goes to y. Keeping the single test and writing the count selection as if/else extends that region from blocks 1-2 to 1-5. Count, svX and svY all have four uses and are considered in that order. Count wins SI and svX wins DI. The X load now occurs at +003C hex and its spill at +0076. All 39 fixups agree, including MeType, win_IsWinInFront and MacTickCount. No extra timing logic was needed.

## HYPOTHESIS - provenance and integration

For conservative EXACT_STEERED review, disclose the two declaration moves for operand ranking, the i reuse for sharing BP-6, the explicit if/else for count to preserve X in DI, and the more/break form to keep a single count test. All preserve the intended computation. The named cell workaround has been removed. The ExitNest and return changes are natural lifetime and return corrections. The matrix supports this effective option set but cannot establish unique historical command-line spelling.

The assigned baseline in this checkout is /Oelw. The selected flags pass the member proof but lack a catalog profile, as recorded under profile_check. The supervisor should register /Oeglw /Ob2 /Oz for this unit and account for the specific C4713 restart during admission. The strict object contains the expected selector gap. No general warning suppression was applied.

## NEGATIVE - controls

- Without /Ob2 the four callers in the inlining map are too small. Baseline /Ob2 still changes several bodies. Merely dropping -On without adding -Oz did not fix the animations. Removing -Ol also disturbed previously matching functions.
- Reversing the GetMyDis addends did not reverse the first two calls. A C2 sort trace at 432CE4 showed the final argument driving the key, with the far array expression outranking y2 when the declarations were close. Moving the landmark declarations earlier reverses that ranking. Retaining long GetDis agrees with the admitted definition. An int prototype removed C4713 but grew the span by 128 bytes and lost the six-byte CONST gap. Staged sums lost the gap too. This supports a compiler restart as the source of the original gap, without proving the original diagnostic.
- A separate scan index or reusing the turn counter for the direction scan failed to reproduce the GetMyRandDirs homes. Merging the scan x and turn counter restored all 192 rows. The C2 allocation model was more useful here than source declaration order.
