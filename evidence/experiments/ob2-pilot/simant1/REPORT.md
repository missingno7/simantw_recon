# SIMANT1 - surface ants

## PROVEN -- whole member

The DOS-based source compiled with MSC 7.00 and `/Ob2` matches all **31** functions, their padding, both private contributions and every semantic fixup. The strict result is `STRONGLY_SUPPORTED_MEMBER`. The matcher uses that name for a complete match with inferred private placements. It reported no issues, stand-ins or scaffolds. The unit accounts for 20 previously admitted bodies (3,453 bytes) and 11 previously open bodies (8,133 bytes). These counts come from joining SYM names to `src/recovery.json` and summing unpadded target sizes. No admission, publication or whole-image check was performed.

### Reproduce from the Win16 repository root

```powershell
python -B build/workers/pilot-simant1/reproduce.py
```

The script regenerates `simant1.c` from the read-only DOS checkout, checks its SHA-256, runs the three real builds and three emulated builds, compares the results and writes `RESULTS.json`. The report below interprets that file. No write outside the worker directory is needed.

- **Real compiler.** The script verifies the toolchain lock and boots Windows 3.1 under DOSBox-X. It mounts temporary copies of WINDOWS and MSC 7.00 and a clean work drive. Each invocation uses the exact LF bytes of `simant1.c` as `INPUT.C`, TMP and TEMP at `W:\`, and `CAPCL /c /FoOUTPUT.OBJ /AL /G2 /Gs /Oeglw /NTSIMANT1_MODULE [extra] INPUT.C`. The extra switch is absent, `/Ob1` or `/Ob2`. It checks errorlevel, completion and logs, reads each object, reaps DOSBox and removes the private volumes. No compiler cache or persistent host participates.
- **Emulated control.** `tools/c2_emu.py` runs C13216, C23216 and C33216 with the same input and filenames in memory. Its profile already passes `-Ob 1` to C1. A temporary Python wrapper changes only that C1 option for the explicit tests. C2 and C3 retain the profile flags. The three returns are zero for each setting. The script requires byte-for-byte equality of the raw objects with their corresponding DOSBox outputs before scoring. The DOSBox comparisons independently test what CL does with an omitted switch.
- **Scoring.** `omf.parse` and `library_match.compare_member` score each complete real object against the original EXE, SYM and SDK imports. The OMF file length and SEGDEF code length are different quantities. Summed opcode counts are from `codegen_diff.diagnose` over the 31 publics. It aligns instruction shapes, including switch-table rows, and uses the larger row count in each pair as denominator. These counts are diagnostic. Only the member matcher establishes byte and relocation equality.

| Extra | OMF bytes | Code bytes | Aligned opcodes | Strict member |
|---|---:|---:|---:|---|
| none | 15,123 | 8,494 | 2,601 / 4,005 | RULED_OUT_MEMBER |
| /Ob1 | 15,123 | 8,494 | 2,601 / 4,005 | RULED_OUT_MEMBER |
| /Ob2 | 19,378 | 11,598 | 4,005 / 4,005 | STRONGLY_SUPPORTED_MEMBER |

SHA-256 values for the raw DOSBox objects, independently reproduced by c2_emu

- Profile and /Ob1 -- `8dbe7a8fff8aa4a85b80b30b0874450b2102f16b819beb22c402d774a1e14c70`
- /Ob2 -- `8bce43c62f79c3e58ed20cd9f2951cfde865a28753707f378921c72c06b1fcd9`
- Source -- `27e41b0bde02d4b27a1c7d05f1795977ddaba8aad3799124a6fb9c0b0b9d21b6`

The /Ob2 contribution records give the following placements. Length includes relocation fields. Literal counts exclude those fields. Fixups are counted as records. The matcher also verified 17 same-segment LINK call translations. For example, the isolated DoAttackAnt pilot's far YellowFight call now resolves in the full unit.

| Contribution | NE start | Length | Literal bytes equal | Fixups equal |
|---|---|---:|---:|---:|
| SIMANT1_MODULE | 0006:0000 | 11,598 | 8,800 | 1,245 |
| _DATA, combat tables | 000A:22C6 | 32 | 32 | 0 |
| CONST, selectors | 000A:C2FE | 80 | 0 | 40 |
| Total | | 11,710 | 8,832 | 1,285 |

### Win16 function order

`mapsym.parse` gives the first 31 entries of segment 6 in the same order as DOS. The next is DoAntSimB at 2D4E. The selector run ends at C34E exclusive. Both boundaries agree with `docs/build-topology.md` for simant1:0000. The inferred range in `docs/build-topology-units.md` combines several such units. All 31 have separate bodies. No helper exists only inline.

Offsets are hexadecimal. Sizes are decimal CFG extents excluding inter-function padding. The target bodies sum to 11,586 bytes, leaving 12 bytes in the verified contribution. The profile and /Ob1 columns coincide. Prior status is the admission ledger at the time of this run.

| Offset | Symbol | Prior | Target and /Ob2 | Profile and /Ob1 | /Ob2 opcodes |
|---|---|---|---:|---:|---:|
| 0000 | `_DoAntSim` | open | 762 | 294 | 232/232 |
| 02FA | `_DoSmells` | admitted | 79 | 79 | 30/30 |
| 034A | `_ClrModePop` | admitted | 67 | 67 | 26/26 |
| 038E | `_TallyModePop` | admitted | 230 | 230 | 59/59 |
| 0474 | `_FeedAnts` | admitted | 100 | 100 | 28/28 |
| 04D8 | `_DoAntSimA` | open | 1348 | 525 | 447/447 |
| 0A1C | `_SimEggA` | admitted | 88 | 88 | 31/31 |
| 0A74 | `_SimQueenA` | admitted | 169 | 102 | 61/61 |
| 0B1E | `_LostHeadA` | admitted | 87 | 87 | 39/39 |
| 0B76 | `_DoRestAnt` | open | 168 | 108 | 66/66 |
| 0C1E | `_DoRepoLoit` | admitted | 91 | 91 | 36/36 |
| 0C7A | `_DoRepoExit` | open | 208 | 208 | 68/68 |
| 0D4A | `_DoRepoFly` | admitted | 172 | 172 | 60/60 |
| 0DF6 | `_DoDefendNest` | admitted | 112 | 112 | 43/43 |
| 0E66 | `_DoRandAntA` | open | 974 | 727 | 336/336 |
| 1234 | `_DoRandAntAA` | open | 588 | 399 | 215/215 |
| 1480 | `_DoDigOutAntA` | admitted | 502 | 482 | 164/164 |
| 1676 | `_DoToNestAnt` | open | 915 | 631 | 313/313 |
| 1A0A | `_DoToAlarm` | open | 682 | 481 | 248/248 |
| 1CB4 | `_DoReturnFoodAnt` | admitted | 398 | 322 | 142/142 |
| 1E42 | `_DoForageAnt` | open | 1126 | 879 | 401/401 |
| 22A8 | `_DoRecruitAnt` | open | 722 | 511 | 263/263 |
| 257A | `_GoInNest` | admitted | 240 | 240 | 77/77 |
| 266A | `_StartFightA` | admitted | 137 | 137 | 48/48 |
| 26F4 | `_GetWinner` | admitted | 241 | 241 | 79/79 |
| 27E6 | `_DoFightA` | admitted | 217 | 217 | 73/73 |
| 28C0 | `_DeadAntHere` | admitted | 353 | 353 | 118/118 |
| 2A22 | `_RandTurn` | admitted | 30 | 30 | 12/12 |
| 2A40 | `_DoAttackAnt` | open | 640 | 423 | 228/228 |
| 2CC0 | `_IsItHole` | admitted | 89 | 89 | 40/40 |
| 2D1A | `_IsItFood` | admitted | 51 | 51 | 22/22 |

In RESULTS.json each function has its original offset, `size` and next-public `span`. The per-setting offset is relative to the OMF code contribution. `status` is the enclosing member result. `exact` requires a passing member and equal known function extents. `opcodes` is [matched, total]. `first_difference` records the first differing aligned row for rejected members, including operand differences. `first_shape_difference` filters to instruction shape. Row offsets are function-relative. Null means no difference of that kind. An inconsistent public layout prevents strict placement of the entire object, so neither rejected build yields individual strict admissions. Their unresolved addresses may differ immediately, and LINK translations cannot be normalized. TallyModePop and DoFightA show that effect even at equal sizes.

### Regression controls

On **this source**, the three already admitted functions whose body sizes change with /Ob2 are SimQueenA (102 to 169), DoDigOutAntA (482 to 502) and DoReturnFoodAnt (322 to 398). All three regain target size and bytes. Relative placement and selector order also change, so equal body length alone is insufficient. Every previously admitted function passes in the new /Ob2 member.

On **the three old admitted sources**, separate c2_emu builds at profile and /Ob2 compare raw public spans within each OMF segment and run the strict matcher. All profile hashes equal their archived promotion receipts. The DeadAntHere and SimQueenA single-function scaffold objects remain byte-identical. In the 18-function DoSmells_18 source only StartFightA's span changes. Inlining GetWinner grows its body from 137 to 367 bytes (padded 138 to 368), with 37/108 aligned opcodes and first shape mismatch at target +10 hex versus candidate +12 hex. GetWinner and DoFightA shift by 230 bytes. RUN8_TEXT then implies conflicting bases 257A and 2494. This is a reason to migrate the complete source together. See `old_sources` for filenames, hashes and matcher issues.

## STRONG -- inlining and source evidence

Of the three tested settings, only /Ob2 reproduces this whole unit. The ordinary definitions may follow callers. The inlining map below compares calls in the DOS-based C with the original call targets (including LINK-translated calls) and the successful whole-object build. This is evidence for a reproducing setting. It does not uniquely identify Maxis's historical command line.

- DoAntSim expands FeedAnts, DoSmells, ClrModePop and TallyModePop. DoAntSimA remains a call.
- DoAntSimA expands SimEggA, SimQueenA, DoDefendNest, DoRestAnt, DoRepoLoit and DoRepoFly. SimQueenA expands LostHeadA. DoRestAnt expands IsItHole. These nested expansions also appear in DoAntSimA.
- DoRandAntA, DoRandAntAA, DoToNestAnt, DoToAlarm, DoForageAnt, DoRecruitAnt and DoAttackAnt expand IsItHole, RandTurn and StartFightA. DoRandAntA, DoToNestAnt and DoForageAnt also expand IsItFood.
- DoDigOutAntA expands RandTurn. DoReturnFoodAnt expands IsItHole and RandTurn. StartFightA retains the near call to GetWinner, including in its expanded copies.

### Complete delta from DOS surface_ants.c

The script applies only the following edits to the DOS translation unit. The original definition order, switch order, signedness of the remaining declarations, combat data, constants and gameplay decisions are retained.

1. Replace the DOS introductory comment and `ant_ids.h` include with a source note and the referenced ANT_ defines copied from the DOS header. Replace `point.h` with its horizontal-first pair of int fields x and y. Preserve the Point typedef.
2. Change definitions and matching forward declarations to near for every member in the order table except DoAntSim, DeadAntHere, IsItHole and IsItFood. Those four retain far returns. Return instructions and translated call sites distinguish the two conventions.
3. Change the following external service declarations from far to near based on direct same-segment calls -- SmoothAlarm, FillHolesBN, FillHolesRN, ColonySmellBN, ColonySmellBT, ColonySmellRN, ColonySmellRT, AlarmHere2, JamScentRN, JamScentBN, JamScentRT and DecTSmell. JamScentBT stays far. A leading NOP and PUSH CS distinguish a translated far call from an ordinary near call.
4. Use near DGROUP declarations for HealthB, HealthR, QueenStorageB, QueenStorageR, MeColor, MapA and LifeA. Retain the two 128 by 64 byte arrays. Replace far with `__based(__segname("SIMANT_DATA_GROUP"))` on AlistT, AlistY, AlistX, AlistM, AlistS, PherMapRN, PherMapBN and PherMapA. Keep each pheromone map 64 by 32. These bindings agree with SYM segment membership and the validated selector fixups.
5. Declare `extern int far OptionStates[]` in place of SillySoundsOptionStorage and read OptionStates[5] in DoAntSim, DoRestAnt and DoFightA. The latter is also the binding used by the admitted DoFightA.
6. SimEggA uses an int local for type instead of unsigned char. The AlistT load is still unsigned byte data. The word value permits the same reuse in the inlined egg arm as the target.
7. DoToNestAnt and DoForageAnt each declare int occupant immediately after int tile. Keep tile for MapA. Use occupant for the LifeA load, empty test, IsYellowAnt argument and colony comparison. Distinct lifetimes affect stack homes.
8. GetWinner retains its fixed two-int near signature and two static near tables. Extract both three-bit shifts of the masked castes into casteA and casteB before the combatLevel lookups. Extract the colony tests into colorA and colorB in the two normal outcome branches. Leave the invincibility path alone.

## HYPOTHESIS -- provenance

The four GetWinner temporaries appear to move the function past an inline eligibility threshold. The precise cost model and original names are unknown. For a conservative EXACT_STEERED review, disclose casteA, casteB, colorA and colorB as suppressing inlining into StartFightA and its copies. The separate GetWinner body still matches. The SimEggA width and two occupant locals model natural data lifetimes. No artificial call, unused parameter, volatile access, directive or inserted instruction is present.

## NEGATIVE -- controlled failures

These comparisons use **c2_emu only** under /Ob2, the same standard pass flags, and the same strict matcher. See `emulated_variants` for hashes and offsets. A placement failure means the matcher cannot score literal differences.

- Platform edits 1-5 alone give 13,490 code bytes. GetWinner expands into StartFightA and seven callers. All eight padded spans grow, the first at DoRandAntA. Adding only edits 6-7 to that baseline leaves the same eight size deltas.
- Platform edits plus edit 8 alone give 11,598 bytes with every public correctly placed, 1,285 successful fixups and 8,785 of 8,832 literal bytes equal. The 47 differences are one byte in DoAntSimA at +01DB hex (inlined SimEggA, BP-14 versus target BP-12 decimal), 12 stack displacements in DoToNestAnt and 34 bytes in DoForageAnt including ENTER 22 versus target 20 decimal. Adding edits 6-7 yields the verified source.
- Earlier exploratory emulation found that moving the tables to block scope or using an old-style GetWinner declaration still allowed expansion. A variadic declaration prevented expansion but lacked ABI evidence. Reusing caste for the occupant still produced different stack homes. None of these exploratory alternatives is in the delivered C.

## Recipe for another DOS module

1. Use xver and the DOS pair inventory to locate the complete module. Cross-check DOS order against SYM, the following public, selector ownership and build topology. Record original extents separately from alignment. Keep the DOS repo read-only.
2. Start from DOS bodies. Use admitted declarations, MAPSYM names, return instructions and call encodings to select data and code distances. Retain array dimensions. A near call following PUSH CS can represent a far prototype.
3. Compile the whole source under one assigned profile, then run explicit inline controls. Compare all public offsets before considering register allocation. When multiple callers grow together, inspect the shared callee and its nested calls. Once offsets agree, group literal divergences by public and inspect the first affected definition or inline site.
4. Run compare_member on the entire object, including private segments. Use diagnose for each public, allowing only validated LINK transformations. Test the old admitted recipes independently before proposing a unit replacement. Preserve the raw object hashes and declare any steering.
5. Have the integrator review a unit-specific profile and complete the fresh nonpublishing unit gate. The current `promote.check_source` accepts this C at the catalogue profile and rejects the added /Ob2 as uncatalogued. The CLI would also require a registered unit and writable shared output paths. No promotion command was run.

### Tool gaps

- search.py uses the assigned profile. The single-symbol pilot prints one diagnostic and its compiler backend can write outside the specified output path. context.py also writes a packet to build/context. This worker used in-memory inputs and a private DOSBox session. A shared scratch-root option should cover context packets, locks, Windows volume, compiler jobs and reports.
- c2_emu.CLFlags treats /O as a single optimization string and hardcodes C1 -Ob 1. An independent inline-level field would remove the local wrapper. The catalogue needs evidence-backed /Ob2 support for this unit before the admission gate can use it.
- A whole-unit comparison command should emit one strict result, a table of padded size deltas, per-public diagnostics and separate admitted-source controls. A placement rejection currently obscures which shared callee changed. The script demonstrates the necessary data without weakening the matcher.
