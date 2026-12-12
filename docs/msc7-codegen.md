# MSC 7.00 code-generation fact register

The knowledge base for how the locked Microsoft C/C++ 7.00 compiler turns source into the bytes we must reproduce. It is modelled on the useful parts of `../stunts_recon/docs/msc510-codegen.md`. Workflow advice stays in [grinder-lessons.md](grinder-lessons.md); this file holds compiler, object-format, linker and resource-tool behaviour.

**Rules of this register**
- Every claim has a stable ID, a status, a minimal reproducer, the exact profile/flags, evidence, the functions where it was observed, counterexamples, and the validation date/commit.
- Statuses:
  - **VERIFIED**: reproducer plus an admitted control or admission that depends on it.
  - **SUPPORTED**: reproducer or several real functions, but no decisive control yet.
  - **FALSIFIED**: tested and shown not to hold in our environment.
  - **OPEN**: a hypothesis under study.
- Negative results stay here so that nobody re-runs them.
- Evidence is produced with `tools/probe.py SPEC.json --record ID`, which enforces the function's assigned profile. It lands in `evidence/codegen-facts/ID/` (spec plus report: bytes, instructions, frame, homes, registers, fixups). Use the assigned profile for fragment evidence. A controlled option experiment records the assigned profile and changed command lines explicitly. Whole-unit and LINK/RC entries cite the saved reproducer, complete comparison and negative controls for the claimed scope.
- Only the supervisor changes a status. Workers propose entries in their REPORT.md.

Profiles: `baseline` = `/AL /G2 /Gs /Oelw`; `og` adds `/Og`; `ogi` = `/Oegilw`; `oi`/`-ga` variants per `layout/compiler-profiles.json`.

`unit` means locked MSC C/C++ 7.00 `/AL /G2 /Gs /Oegilwz /Ob2 /GA /NT<segment>`. `/NT` takes the segment named in the entry.
`unit-zi` adds `/Zi` and is the MSC 7.00 profile used in the exact whole build.

## Contents
1. Frame and locals: F1, L1, L6, L7
2. Registers: R1
3. Expressions and CSE: E15, E16, S1, S2
4. Control flow: C1, C12, C13, C27–C29
5. Far pointers: P1, P2
6. Data, literals, LINK/RC and OMF: D1–D3, D5, LINK-D1–D2, RC-D1, OMF-D1–D2
   - Toolchain and profile: T1–T6, I1–I2, M1–M7
7. Unexplained: U1 and later
8. Invalid evidence (must not be cited)

## 1. Frame and locals

**MSC7-F1: home assignment for named locals. SUPPORTED, refined by F1A–F1G and A5–A14.**
- The frame-model corpus (`evidence/experiments/frame-model/`) and f-study-forder (2026-09-27, `baseline /Oelw /NT_TEXT` toys and assigned-profile admitted controls) establish the narrow controls below.
- Names and declaration order left homes unchanged in the plain and address-taken controls of L1 and F1G. Volatile locals have their own declaration-identity rule (F1D). Under `unit /NTGR_MODULE`, MakeBalloon is a plain-declaration counterexample (F1G).

**MSC7-F1A: for same-width address-taken locals, static reference count ranks the homes (nearest BP first), and equal counts follow the first lexical reference. A later store order does not override it. SUPPORTED.**
- `evidence/codegen-facts/MSC7-F1A/`.
- Controls: `_AnimYellowFight` and `_win_ClearGroupAreas` declaration permutations compile identically.

**MSC7-F1B: F1A holds when the first references sit inside a branch or a loop body; loop weight is not needed to explain the order. SUPPORTED.**
- `evidence/codegen-facts/MSC7-F1B/`.

**MSC7-F1C: size classes in one small `baseline` frame put char at BP-1, word at BP-4, and long/far pointers in 4-byte homes (BP-8, BP-12). Equal-width 4-byte locals swap when their first-reference order swaps. SUPPORTED, one frame only.**
- `evidence/codegen-facts/MSC7-F1C/`.

**MSC7-F1D: volatile word locals follow declaration identity (the first declared is deeper: a at BP-4, b at BP-2); store order does not move them. SUPPORTED.**
- `evidence/codegen-facts/MSC7-F1D/`.
- A distinct allocation class from address-taken locals.

**MSC7-F1E: two volatile word locals in disjoint sibling blocks do not share a home. SUPPORTED, narrow.**
- `evidence/codegen-facts/MSC7-F1E/`.
- The admitted `_MakePillFood` keeps block-local x,y in its exact frame.

**MSC7-F1F: static-use weight outranks first use. Extra static references move a local nearer BP even when its first reference is later. SUPPORTED.**
- `evidence/codegen-facts/MSC7-F1F/`.
- This is the lever for WRONG_STACK_SLOT residues: an extra or missing use of one local, or a different allocation class (volatile, address-taken), swaps homes.

**MSC7-F1G: plain-local declaration reordering can change which ranges the allocator sees. VERIFIED for MakeBalloon.**
- Reproducer: `build/workers/q-gfx/frame_check.py`, `balloons.c` and `FRAME.json` in the same directory, `unit /NTGR_MODULE`. Report: `build/workers/q-gfx/REPORT.md`.
- Move `i` from after `n` to last, keeping statements fixed. C2 creates a second 40-byte `lines` range, eliminates the `buf`/`q` home overlap, and changes ENTER `56h` to `70h` plus 105 other BP-relative bytes. A10 explains the homes given the new ranges. The earlier optimization that introduces the range is unknown.
- Counterexamples: moving only `n` or `lines` last, or adding a block around the original list, failed. An inner scope for `buf, lines, i, n` also matches. Earlier `og` _MakePillFood permutations stayed byte-identical (219/219, 560 bytes, `evidence/codegen-facts/MSC7-F1G/`).
- Validated 2026-12-12, admitted `src/recovered/tu_gr_59E4_5F0E_MakeBalloon_3_reviewed-43bd9cfb66.c`.

**MSC7-L1: the MSC 5.10 identifier-hash rule for local homes transfers to MSC 7.00. FALSIFIED.**
- Hypothesis: bucket = sum of name bytes & 15, walked newest-first. `evidence/codegen-facts/MSC7-L1/l1-local-home-order.spec.json`, `baseline`: 54 name/declaration permutations of three longs gave one identical object. Moving statements in `l1-control-first-use` changes code.
- Scope corrected 2026-12-12: the unchanged `baseline` objects support the hash negative. F1G gives a `unit /NTGR_MODULE` declaration-order counterexample, and A11A gives `unit /NTSIMANT_MODULE` name-dependent inline IDs. Those results do not establish the MSC 5.10 hash rule.

**MSC7-L6: unused locals do not keep a frame slot (stunts L6). FALSIFIED.**
- Reproducer: `evidence/codegen-facts/MSC7-L6/l6-unused-local`, `baseline`. An unused `int`, `long`, `int[4]`, two-member `struct` or `register int` all leave the object identical (frame 2).
- Consequence: an untouched hole in a target frame is not explained by a merely declared local. See L7.
- Validated 2026-09-27.

**MSC7-L7: a used automatic array keeps its full declared extent, including elements that are never referenced. VERIFIED.**
- Reproducer: `evidence/codegen-facts/MSC7-L7/l7-admitted-pct-array-tail`.
- Admitted control `_SetCasteProd` (`og`, `/Oeglw /NTSIMTWO_MODULE`): `pct[5]` gives frame 26 (exact member). Changing only the bound to `[4]` or `[6]` gives frame 24 or 28, with the same 74/74 opcodes.
- Toy (`og`): a volatile array whose elements 0..3 are used gives ENTER 10, 8 or 12 for bounds 5, 4 or 6.
- Consequence: an untouched word at the deep end of a target frame can be the tail of a used array.
- Validated 2026-09-27 (f-study-fhole).

**MSC7-L8: a used automatic struct keeps storage for members that are never referenced. VERIFIED.**
- Reproducer: `evidence/codegen-facts/MSC7-L8/l7-admitted-struct-unused-member.spec.json`. _ConvertMonoBitmap (`ogi /Oegilw /NTGR_MODULE`): the exact `struct { int spare; int value; }` has ENTER 16 and 124/124 matched bytes. Removing `spare` gives ENTER 14. A three-word toy struct with only fields 2–3 used has frame 6 with BP-6 untouched. Two scalars give frame 4.
- Counterexamples to inferring a struct from a hole: _MakeLint2's three-member trial fits the homes but drops from 42/48 to 32/48 opcodes. Under `unit /NTGR_MODULE` MakeBalloon gains a second allocated range for the same array without adding or resizing a declared aggregate (F1G). M5 gives another route to a dead aggregate home. L6 still rules out a merely unused declaration in its tested forms.
- Validated 2026-09-27 (f-study-fhole). Diagnostic scope updated 2026-12-12 from `build/workers/q-gfx/REPORT.md` and `balloons.c`.

**Cluster note (F-HOLE, 17 functions, 2026-09-27):** in most of these the frame hole is not the earliest divergence. A branch destination (`_MakeOutletH/V`, `_Reproduce`, `_DoSow`, `_ProcModeEvent`), a register choice (`_FillMap`, `_CloseIndex`, `_DigTileB`, `_ch_DumpOldest`) or a home order (`_LoadStringAnt`, `_LoadMonoPats`, `_win_DrawTitle`, `_DrawMapFoot`) comes first. See build/workers/f-study-fhole/REPORT.md.

**MSC7-F2: at most two competing mutable word locals get SI/DI; a third equally used one gets a 2-byte BP home. `register` is only a hint. SUPPORTED.**
- `evidence/codegen-facts/MSC7-F2/` (`baseline` and `ogi` toys).
- Admitted control `_FloorTiles` (`ogi`): changing `sum` to `register int` gives the identical object (80/80).
- Consequence: a draft frame one word LARGER than the target usually has one more competing local than the original. Remove a variable (reuse a parameter, merge temporaries) rather than rearranging.

**MSC7-F3: loop-weighted uses decide which of three competing locals gets SI/DI. The same number of uses after the loop does not. SUPPORTED.**
- `evidence/codegen-facts/MSC7-F3/` (`baseline`).
- Agrees with docs/regalloc-lessons.md.

**MSC7-F4: a far call alone does not force a live scalar into a home; taking its address and passing it does. SUPPORTED.**
- `evidence/codegen-facts/MSC7-F4/`.
- Consistent with the admitted `_win_YardClosed` and `_DoFastMonoBitmap`.

**MSC7-F5: a far pointer is one offset/segment object, not two word candidates. `T far * volatile p` forces a 4-byte home and an LES reload at every use. SUPPORTED.**
- `evidence/codegen-facts/MSC7-F5/`.

**MSC7-F6: a word local copied once from a parameter can be register-held (SI) like the parameter itself. SUPPORTED.**
- `evidence/codegen-facts/MSC7-F6/`.

**MSC7-F7 / MSC7-F8: local declaration order and a `register` hint do not change home assignment in a crowded frame. FALSIFIED as causes.**
- Tested on `_AnimYellowFight` (24-byte frame, 185/185 opcodes, 15 home operands differ). Both variants compile to the identical object, and a 1,010-evaluation home-order permuter run found nothing.
- Home order there comes from something other than declaration order, e.g. the role or lifetime structure.
- Reproducers: `evidence/codegen-facts/MSC7-F7/`, `MSC7-F8/`.

**MSC7-F9: inlined arguments and temporaries participate in caller home reuse. VERIFIED.**
- Reproducer: `build/workers/t-tails/REPORT.md`, `simtwo.c` and `third.py`, `unit /NTSIMTWO_MODULE`. Compare `build/workers/q-winobj/simtwo_C0B2.c` and `REPORT.md`. In _win_ClearObjToEOL, a noninterfering inlined ObjAddr pointer home shares BP-4..BP-1 with later coordinates (ENTER 12h, selector at BP-2). Drawing directly with `top` changes interference and restores ENTER 16h and the selector at BP-8. A separate `int` palette result moves the frame to 18h and changes store order.
- Independent inline-formal control: `build/workers/p-yellowcmd/REPORT.md` and `yellow_commands.c`, `/AL /G2 /Gs /Oeglw /Ob2 /NTSIMANT_MODULE` (also strict under `unit` in T3). Repeated ResetYellowVars formal reads keep more inline arguments live. YellowCommandKey's frame is six bytes instead of two. Reading the newly assigned globals restores the frame and removes +10/+2/+4 padded bytes from three callers. ResetYellowVars's standalone span alone does not distinguish the two.
- Validated 2026-12-12, admitted _win_ClearObjToEOL in `src/recovered/tu_simtwo_C0B2_E322_MyGetTopWindow_41_reviewed-a21449d7db.c`.

**MSC7-F10: caller-local records can enable C3 dead-store tracking for an inlined slot. VERIFIED.**
- Reproducer: `build/workers/p-editview/REPORT.md`, `trace_store.py`, `matrix/typed.c` and `antedit.c` in that directory, `unit /NTANTEDIT_MODULE`. Both sources emit the anonymous BoundEditPosition height store in C2. Negative BP-local records enable C3's tracking, even when optimized code has no access to the named locals.
- Extract shared ResizeEdit and ScrollToCenter to remove the records from _win_EditChanged and _CenterEdit. C3's tracking counts fall 22→0 and 14→0 and the five-byte `mov word ptr [bp-2],64` survives. Alignment makes the net gain four bytes each. UpdateEditBuffers retains its own record (22) and still deletes the store. Standalone BoundEditPosition has neither an argument nor that store.
- Validated 2026-12-12, admitted `src/recovered/tu_antedit_0000_00F4_ZapEuMapAt_42_reviewed-ae16a4a5e8.c`.

## 2. Registers

**MSC7-R1: SI/DI choice among two word register candidates. SUPPORTED, refined by R2/R3.**
- The parameter with more static uses gets SI. On a tie, the one used last usually gets SI (6 of 7 straight-line probes). An `M[x][y]` index use moves y into SI.
- Probes: `build/supervisor/slotprobe.py` runs of 2026-09-27; not yet recorded with tools/probe.py.
- Observed as residues: `_DigTileR`, `_GetMowDir`, `_GetSmellT`, `_DoNestingR`, `_FloodNestB`.
- Counterexample: the `_DigTileR` draft stays swapped under goto, if-block and assignment-in-condition rewrites, so the weights are incomplete.
- Validated 2026-09-27 (probes only).

**MSC7-R2: refines R1. An extra static use moves a value into SI. With equal counts, final-use order sometimes decides, but not reliably. SUPPORTED, narrow.**
- Reproducers: `evidence/codegen-facts/MSC7-R7/` (`r1-straight-tie-and-count`), `MSC7-R10/` (`r1-tie-first-held-last-swapped`); `baseline`.
- Counterexample: R10 swaps the final two calls without changing the assignment.
- Observed as insufficient for `_GetSmellT`, `_AddRock3`, `_IsItYellow`, `_FloodNestB`.
- Validated 2026-09-27 (f-study-r1).

**MSC7-R3: in a row-major 2-D byte map `M[x][y]` with two equal-use word locals, the scaled first subscript gets SI and the second gets DI; transposing the subscripts swaps them, and one extra use of the second overrides it. SUPPORTED, narrow.**
- Reproducers: `evidence/codegen-facts/MSC7-R3/`, `MSC7-R2/`; `baseline`.
- Admitted control `_PlaceEggR` (`baseline /NTSIMONE_MODULE`): row in SI, column in DI.
- Counterexample: `_GetSmellT` stays swapped when its assignments are reordered.

**MSC7-R5: for `long d = GetTickCount() + word`, MSC keeps the call result in CX:BX and adds the sign-extended word into it; operand order does not matter. A split update (`d = call(); d += w;`) adds into the home through AX:DX. SUPPORTED, this shape only.**
- Admitted control `_ms_Delay` (`baseline /NTGR_MODULE`): both combined forms are strict (18/18).
- `evidence/codegen-facts/MSC7-R5/`.
- Does not solve `_WaitHundredths`: the split forms drop to 16/22, and the reversed split is identical to the combined form (`build/probes/r5-waithundredths-split`, 2026-09-27).

**MSC7-R6: loop repetition alone gives a value SI over an equally used value outside the loop. OPEN.**
- The probes could not separate loop weight from instruction constraints: `evidence/codegen-facts/MSC7-R6/`, `MSC7-R9/`.
- F3 (loop weight among three competitors for SI/DI) is the related SUPPORTED observation.

**MSC7-R13: declaration order or a `register` hint picks SI/DI for equally used integer values. FALSIFIED (narrow).**
- Reversing declarations or assignments, or adding `register`, left the object identical.
- What did move values: call order, which swaps the parameter-to-SI/DI loads, and 2-D index transposition, which swaps the scaled and base operands.
- Positive control MSC7-R14 (admitted `_PlaceEggR`); negative control MSC7-R15.
- Reproducer `evidence/codegen-facts/MSC7-R13/`.

**MSC7-R16: in a flat nested induction pair, the inner index gets DI and the outer CX; interchanging the nesting swaps them. SUPPORTED (narrow).**
- Seen in `_FloodNestB` (evidence/codegen-facts/MSC7-R16/).
- It is not the complete allocator: the target uses row DI and cell BX in row-outer order.
- Steering lever: loop structure and value roles, not declarations.

**MSC7-X2: rank word locals by lexical read count, tie-break by later last reference then name; SI, then DI, then homes. SUPPORTED for simple shapes; FALSIFIED as a general rule.**
- Lab: `tools/alloc_lab.py`, docs/msc7-allocator-lab.md. 555 controlled cases under baseline, og, oi and ogi gave 2,220 observations.
- The rule fits 5,872 of 5,928 placements (99.06%). Every miss is in the loop-depth family, and a loop-read multiplier did not help.
- On 30 admitted functions it gets only 45 of 90 named placements right (build/workers/sup-allocx/). Real code adds generated temporaries, pointer and addressing roles, 32-bit arithmetic, and call and branch lifetimes that source counts cannot see.
- Use the rule as a local clue for simple shapes only. The real allocator must be read from C23216 (f-study-c2).

**MSC7-A5..A12: the global register/home allocator read out of C23216 (emulated passes). VERIFIED unless noted. This SUPERSEDES MSC7-X2's read-count rule and refines F1A/F1F, F2/F3, R1-R3 and R13/F7/F8.**
- Method: `tools/c2_emu.py` runs the unmodified C1/C2/C3 passes under Unicorn. Its objects are byte-identical to the DOSBox compiler service on 406/406 admitted sources, at about 0.2 s per compile (A5).
  - `tools/alloc_trace.py SOURCE FLAGS --symbol NAME` prints C2's own candidate table and decisions.
  - `tools/regalloc_model.py` re-implements the allocator; `--homes` covers stack homes.
  - Full rule: docs/msc7-allocator.md. Evidence: evidence/codegen-facts/MSC7-A-emu/.
- A6 weight: `uses*16*4**depth(last block)//(degree+1) + 0x8000`, where degree counts the overlapping ranges that have uses.
- A7 (SUPPORTED) use increments per IL reference:
  - a read counts 2 (1 for a shared node, 0 for a copy source), a definition 2, a compound or `++` 3;
  - +1 when nested in an address or assignment;
  - `&var` as a value makes the variable non-allocatable;
  - a use inside an address sets the index flag.
- A8 ties: equal weights go to the range created first (first reference in the block/statement/left-subtree walk). It is coloured first and gets SI. An 80% window lets a range with more uses jump ahead.
- A9 register order:
  - index-use ranges take SI, DI, DX, CX; other ranges DX, CX, SI, DI;
  - a whole variable is re-picked to BX when BX is free in every block of its ranges;
  - SI/DI are dropped when their boundary moves outweigh the uses.
- A10 homes are coloured like registers: averaged weight per byte, descending, first fit from BP. Homes that do not interfere share a slot.
- A11 (SUPPORTED): commutative operands are ordered by a key over the symbols' declaration sequence numbers, so declaration order can swap `a+b` and, with it, the tie walk. Example: `_SubtractFood` under og needs `int column, row;`.
- A12: `/Oe` reaches C2 through the IL (EX header bit 0x10), not through `MSC_CMD_FLAGS`.
- Validation (all admitted sources, every profile):
  - colouring 781/781 function/class instances and 4,177/4,177 ranges;
  - final registers 933/936 (the 3 misses are an unmodelled range split);
  - homes 849/849 slots in 482 functions (home selection uses C2's own spill list).
- Payoff:
  - Admitted: `_SubtractFood` (parked), `_ColonySmellRT` and `_GrabMap`, exact under og after the evidence-backed og assignments asg-simant-9d04-og, asg-simant1-9344-og and asg-simtwo-6dac-og. `_KillSomeAnts` followed through unit composition.
  - `_XferPatch` is body-exact under og.
  - Parked ties with a concrete structural fix: DigTileR, DoDigOutB, DoFoodInR, DoRandAntAA (exact weight ties: reference the other variable first, or give it one more use), FillMap (BX must be free across `row`), AnimYellowFight (mapCell's home weight must fall below tileVariant's).

**MSC7-A13: CSE temporaries get their homes after the colour-allocated homes. SUPPORTED.**
- A far global read twice, like a far-address temporary, lives in a C2 temporary whose home lies below every weight-ordered home (farthest from BP).
- A named local holding the same value is a colour candidate placed by weight instead.
- Consequence: a target home below all weighted homes (`?` in `tools/alloc_search.py --explain`) is an unnamed CSE temporary; delete the named local.
- Reproducer: `_UpdateEdit` (ogi) reads `TERRAINset` twice instead of `currentTerrain = TERRAINset`, and the temporary lands at [bp-0x14] as in the target. Evidence: build/workers/f-alloc-inverse (Opus agent, 2026-09-30).

**MSC7-A14: almost all local spellings are canonicalised before allocation. VERIFIED by measurement.**
- 102,237 permuter-catalogue variants on 57 allocation targets gave only 3,348 distinct functions (3.3%).
- Near-zero yield (0-0.5%): register_toggle, swap_commutative, incdec_style, index_pointer, cond_zero, demorgan, compound_assign, decl_move, mirror_comparison.
- Productive (30-59%): stmt_swap, invert_if, param_copy, inline_temp(_multi), inline_local, unvolatile_decl, hoist_over_if, sink_into_if, split_aggregate, strip_volatile_cast.
- Statement order, location of uses and variable identity had the highest measured yield in this corpus. Under `unit /NTGR_MODULE`, MakeBalloon's declaration reorder changes the range set (F1G). Under `unit /NTSIMANT_MODULE`, renaming inlined helper locals changes the cloned IDs and operand bytes (A11A). See `build/workers/q-gfx/balloons.c` and `build/workers/q-controls/colony_controls.c` and their reports, 2026-12-12.
- Aggregates: a local struct gets one home for all its members; splitting it into scalars gives per-variable homes (`_SimQueenR/B`).
- Homes merge per variable, so splitting a variable's web lets two values share a slot (`_SimQueenR/B`: split_web targetY -> eggY).
- The permuter's earlier low yield (MSC7-R0 probe) was partly five tool bugs, fixed on 2026-09-30 in tools/permuter_mutations.py.
- Tool: `python tools/alloc_search.py SYMBOL --explain` gives the location map and home order, `--whatif` names the one use-count/order change, and a plain run does the allocation-objective search on emulated compiles.

**MSC7-R0 (documentation): /Oe allocates registers to "variables or subexpressions according to frequency of use" and ignores `register`. SUPPORTED (C6 manual, consistent with C7 observations).**
- Source: C6 *Advanced Programming Techniques* §1.5.8, summarised in docs/research/msc7-online-research-2026-09-29.md.
- Common subexpressions (address arithmetic, repeated index expressions, far-pointer halves) compete with named locals for SI/DI.
- That explains why source-level variable counts (X2), declaration order (R13/F7) and `register` (F8) do not predict the choice.
- Consequence: when a residue is a register choice, look at which EXPRESSIONS the original repeats, and how often, not only at the named variables.
- Automated probe (2026-09-29, `tools/permuter_queue.py --families CSE_SUBEXPRESSION,LOCAL_LIFETIME`): 15-minute permuter runs restricted to temporary/CSE and lifetime mutations on the 15 parked allocation functions and 10 background-lane tails.
  - One gain: `_DoRandAntAA` 206 → 213/216 via `inline_temp_multi`, which recomputes `attribute & 7` at its 4 uses instead of keeping the named temporary `dirlow`.
  - 17 runs were neutral; the rest were compiler-timeout aborts, since fixed.
  - The effect is real but rare as a single random mutation. The remaining residues need a targeted count of the repeated expressions on the target side, not more blind mutation.

**MSC7-A11A: declaration order and inline symbol IDs can change ordered operands and side-effect-free call evaluation. VERIFIED, narrow.**
- Extern order changes operand fixups with the expression unchanged. In `build/workers/p-rednest/red_nest.c` (`/AL /G2 /Gs /Oeglw /Ob2 /NTSIMANT1_MODULE`, also `unit` in T3), put CastePopR before RpopT. The DOS order preserves public offsets but reverses six operand pairs (883/895 versus 895/895 fixups). `build/workers/p-yard/yard.c` has the same effect for DogX/DogY and BpopT/RpopT. Reports in the respective directories.
- In `build/workers/p-yellowant/yellow_ant.c` (`unit /NTSIMANT1_MODULE`), move four LastNew externs earlier as a group. C2's sort key for _GetMyDis depends on the final argument tree, changing the order of the GetDis calls in the sum. Reversing the source addends failed. The published unit keeps the declaration order. Evidence: `p-yellowant/REPORT.md` and `i-integrate/REPORT.md` under `build/workers/`.
- Inline control: `build/workers/q-patches/ant_lists.c`, `inline_order.py` and `REPORT.md`, `unit /NTSIMONE_MODULE`. Adding or removing a forward prototype flips the two ExitHole ModR/M bytes while the standalone CompactListA and SI/DI allocations agree. The successful standalone IDs are 255/256 and the inline IDs 487/485. No general modulus follows. In `build/workers/q-controls/colony_controls.c` (`unit /NTSIMANT_MODULE`, tracing with DOS helper names), renaming seven helper locals leaves standalone IDs fixed but changes inline IDs, eight operand bytes across two events with all 609 fixups matching.
- Counterexamples: commuting the ant-list addition or declaring every prototype failed to match both copies. Older pressure/hash controls E15 and L1 still hold in their original settings. Validated 2026-12-12.

## 3. Expressions and CSE

**MSC7-E15: general symbol-table pressure changes codegen (stunts E15/E17). FALSIFIED for the tested scope.**
- Reproducer: `evidence/codegen-facts/MSC7-E15/e15-pressure-mowerfall.spec.json`, _MowerFall with assigned `ogi /Oegilw /NTSIMTWO_MODULE`. Referencing 0, 40, 120, 300 or 700 long-named externs in a preceding function leaves the body's ordinary code identical. Selector addresses shift and the score stays 53/54.
- This controls generic pressure. Specific declaration positions and names affecting IDs in inline operand ordering have positive controls under `unit` (A11A, `build/workers/q-patches/ant_lists.c` and `build/workers/q-controls/colony_controls.c` and their reports). The 2026-09-30 prepended-unused-declaration screen below is bounded to its original non-inlining inputs.
- Validated 2026-09-27. Scope corrected 2026-12-12.

**Spellings that compile identically. Do not search among these (f-study-e16, 2026-09-27, all SUPPORTED):**

- Extended 2026-09-30, prompted by the DOS reconstruction (simant_recon, MSC 6.00A), where identifier count before a function changes operand order and registers periodically mod 17:
  - 0-34 prepended unused externs gave identical objects for `_SimQueenR`, `_SimQueenB` and `_HoleBorder`;
  - 0-34 unused locals at the top of the body did too;
  - `_DigTileR`'s object changes only at 31 or more locals, with the same score.
  - These non-inlining controls did not reproduce the MSC 6 effect. Specific prototype presence and inline-local names can change operand order under `unit` (MSC7-A11A).
  - Evidence: build/workers/sup-symcount (run.py, run_locals.py).

**MSC7-E27: far-array DS region. SUPPORTED (71 admitted functions show it; 86 open functions show it, many of them large authoring targets).**
- When a loop test or a straight-line stretch reads a far array or far global of one segment with no call in that path, MSC 7.00 loads DS with that segment once (`mov ax,SEG; mov ds,ax`) and addresses the data through DS.
- Every edge that leaves the region gets `push ss; pop ds` at its target: into a block that calls a function, out of the loop, or to the epilogue. This yields repeated `push ss; pop ds; jmp ...` / `push ss; pop ds; mov es,[pool]` sequences at the region's exits.
- Admitted example: `_GotoQueen` (unit simant_9D04_compose_b5dceafc80). `for (si = 0; si < 500; si++) if ((Dx8[si + 0x3d18] & 0xf8) == type) {...}` loads DS=SEG Dx8 for the test; the if-body (calls) and the loop exit each begin with `push ss; pop ds`.
- Consequence: a missing or extra `push ss; pop ds` exit in a draft means the region is shaped differently. Look for:
  - a call or a near-data access inside the tested path;
  - a different far object;
  - a test split differently across statements;
  - an exit edge missing from the draft's control flow (e.g. a `return`/`break` path the target has).
  Compare the target's DS-load sites and their exits with the draft's.
- Seen as the top residue of `_MoveSpider` (809/1077, f8-dosauth-1-f2).

**MSC7-E16: CSE reuses expressions that fold to the same tree. SUPPORTED.**
- Admitted control `_AddBlackAnts` (`og`, `/Oeglw /NTSIMTWO_MODULE`): writing all three occurrences of `x * 64 + y` as `(x << 6) + y`, `y + x * 64` or `x * (32 + 32) + y` gives one identical object that stays an exact member.
- Reproducer: `evidence/codegen-facts/MSC7-E16/`.

**MSC7-E17: commuted addition, removal of a double negation, `*1` and cancelling `+1-1` fold before CSE; a bitwise identity stays distinct. SUPPORTED.**
- `evidence/codegen-facts/MSC7-E17/`.

**MSC7-E18: an explicit scalar temporary (`t = a+b; ... t ...`) disappears into the repeated expression. SUPPORTED.**
- `og` toy, same 26-byte object for all three forms.
- `evidence/codegen-facts/MSC7-E18/`.

**MSC7-E21: `(a+b)`, `(int)((long)(a+b))`, `(int)((long)a+b)`, `(int)((long)a+(long)b)` and `(int)a+(int)b` compile identically for a low-word result. SUPPORTED.**
- `ogi`.
- `evidence/codegen-facts/MSC7-E21/`.

**MSC7-E22: `p[i*8+j]`, `*(p+i*8+j)`, `*(p+j+i*8)`, `(p+i*8)[j]` and `p[(i<<3)+j]` give one address tree (one far load, one address calculation). SUPPORTED.**
- `ogi`.
- `evidence/codegen-facts/MSC7-E22/`.

**MSC7-E23: a selector returned in DX by a far call stays in DX (`mov es,dx`) until a later far call forces the compiler to home the pointer and reload ES from its home. SUPPORTED.**
- `ogi` toy; an alias does not change it.
- `evidence/codegen-facts/MSC7-E23/`.
- Relevant to `_DecodeString` (69/70: the target keeps `mov es,dx`, the draft reloads from a home), whose draft has a call or pointer lifetime the original does not.
- Related: MSC7-P2 (far pointers).

**MSC7-E20: _MowerFall's exceptional zero reuse was a fragment residue. VERIFIED, resolved in the whole unit.**
- Fragment controls: chained, separate, scoped-zero-local and read-back forms, dead guards, aliases and zero temporaries stay 53/54 or regress under `ogi` (`evidence/codegen-facts/MSC7-E20/`, `MSC7-E26/`).
- Reproducer: `build/workers/p-yard/yard.c` and `REPORT.md`, fixed DOS-based body in the complete yard member, `/AL /G2 /Gs /Oegilwz /Ob2 /NTSIMTWO_MODULE` and `unit /NTSIMTWO_MODULE` (T3). The member reproduces both zero stores. The build does not isolate a universal zero-reuse trigger.
- Validated 2026-12-12, admitted `src/recovered/tu_simtwo_1378_3E6C_InitSimYard_24_reviewed-f1bd96d36a.c`.

**MSC7-S1: signed vs unsigned comparison follows the declared type of the compared variable (`jl`/`jg` vs `jb`/`ja`). VERIFIED.**
- Admission: `_MakeKitchenWall` (2026-09-27, commit e9852013). The target `jl` on the row loop required `int rowNumber`; the draft's `unsigned` gave `jb`.
- The `search.py` best.branch_destinations report shows these pairs.

**MSC7-S2: `add r, N*k` induction steps mean the original indexed inline, e.g. `M[row*64+col]`, with no temporary. VERIFIED.**
- Admission: `_MakeKitchenWall` (same commit). A separate `rowOffset = row*64` temporary instead produces `shl r,6` and an extra home.

## 4. Control flow

**MSC7-C1: an `or r,r` before the loop-exit `je`, after a decrement, marks a loop test reached from two paths. VERIFIED.**
- The source is a retry loop: `while (i) { ...; if (ok) { ...; --i; } }`.
- Admissions: `_InitSow`, `_InitPillar` (commit d1d933c9). The drafts decremented unconditionally, gave 47/48 and 81/82, and became strict on the first compile after the fix.
- Detected by `branch_destinations`.

**MSC7-C12: at a common tail that consumes several live word values, their register mapping follows the assignment order in the physically emitted predecessor block. SUPPORTED.**
- Reproducers: `evidence/codegen-facts/MSC7-C12/`:
  - `c12-which-arm-sets-join-registers` (`ogi`, `/Oegilw /NTANTEDIT_MODULE`) and `-baseline` (`/Oelw /NTSIMONE_MODULE`);
  - `c12-minimal-*`.
- Evidence: `p` and `q` meet at a tail computing `p + q*z`. Reversing the two assignments of the arm emitted directly before the tail swaps them (BX/DI); reversing the other arm changes that arm's order but not the mapping. Size and frame are unchanged.
- Admitted control `_AddMsgBalloon` (100/100): a goto form preserving the raw arm's order compiles identically. Reversing that arm's direct parameter copies changes code but keeps the register roles, so the rule applies when live values compete for roles, not to plain parameter copies.
- An early return or a duplicated tail removes the join (different schedule, no rule).
- Observed: no current residue depends on it. The WRONG_REGISTER cluster diverges at entry or before any join (R1 territory). `_MowerFall` (AL clear vs BH reuse) and `_DoNestFightR` (CL kept vs reload) are not join effects; they are E16 and assignment-scheduling cases.
- Validated 2026-09-27 (f-study-c12).

**MSC7-C13: the code physically after a loop decides its test placement (stunts C13). FALSIFIED.**
- Admitted control `_ClearBookmarks` (`oi-ga`, `/Oeilw /GA /NTSIMANT_MODULE`, 45/45): appending a call, or a two-armed conditional, after the loop leaves the loop bytes unchanged through `cmp si,0x46; jb`. The exit just falls through to the new tail.
- Reproducers: `evidence/codegen-facts/MSC7-C13/`, `MSC7-C21/`.
- The earlier `_MakeOutletH/V` loop observation is frame-confounded (ENTER 8 vs 6) and is not evidence.
- Validated 2026-09-27 (f-study-c13).

**MSC7-C15: a guarded `do` (`if (c) do ... while (c)`) and the equivalent `while` compile identically when an observable call keeps the loop. SUPPORTED, narrow.**
- Admitted control `_UpdateAllWindows` (`oi-ga`, 25/25).
- `evidence/codegen-facts/MSC7-C15/`, `MSC7-C17/`.
- An unguarded `do` has no preheader test.

**MSC7-C16: guarded `do` always equals `while`. FALSIFIED.**
- A scalar induction loop that the optimiser reduces to closed form differs: 18 vs 28 bytes.
- `evidence/codegen-facts/MSC7-C16/` (`oi-ga`).

**Control-flow spellings that compile identically. Do not search among these (SUPPORTED on admitted controls):**
- **MSC7-C18:** lexical order of switch arms. `_DoMenuEntry` (`oi-ga`) with case orders 4,5,6,8 / 8,6,5,4 / 4,6,5,8 gives one object. An if-chain form differs: 145/183.
- **MSC7-C19:** `break` to post-loop cleanup equals `goto` a label at the same point. `_ShowIntro` (`baseline`, 111/111).
- **MSC7-C20:** `continue` equals `goto` an empty label just before the `do` test. `_DrownBList` (`og`, 35/35).
- **MSC7-C23:** an early `return` carrying a duplicate of the cleanup tail merges into the shared tail. `_ShowIntro`.
- Evidence: `evidence/codegen-facts/MSC7-C18/`, `C19/`, `C20/`, `C23/`.

**MSC7-CFG2: for a two-arm conditional that assigns DIFFERENT values, inverting the predicate and swapping the arms changes the emitted branch and fall-through arm. Equal assignments collapse and polarity does not matter. SUPPORTED.**
- Admitted control `_MakeKitchenWall` (`ogi`): exact at 81/81; the inverted and swapped form gives 80/81.
- Toy (`ogi`): `if (c) a else b` and `if (!c) b else a` give different 26-byte objects.
- `evidence/codegen-facts/MSC7-CFG2/`.
- Unlike switch-arm order (C18), if/else polarity IS a search axis.
- Validated 2026-09-28 (f-cfg2-00).

**MSC7-CFG2 refinements (f-cfg2-01, 2026-09-28), all SUPPORTED, narrow:**
- **Complementary return arms:** a scalar zero test with complementary return arms (`x == 0 ? 1 : 0` vs `x != 0 ? 0 : 1`) compiles identically; only a changed truth table changes the result materialisation. `evidence/codegen-facts/MSC7-CFG2-TOY/` (`baseline`).
- **Abort/event guard:** `abort == 0 && events == 0` and the equivalent early-exit spellings canonicalise to one layout (_SpiderDialog; `MSC7-CFG2-SPIDER-01/`). An opposite branch orientation in the target is not by itself evidence of different runtime paths.
- **Guard polarity:** an early return versus a positive guard compiles identically in the admitted `_win_DrawBitMapAtObj` (`og`; `MSC7-CFG2-CTRL-GUARD/`). Guard polarity alone is not a lever; contrast CFG2, where the arms assign different values.
- **Predicate spelling:** for an unsigned value, `== 0` gives `cmp/sbb/neg` while `< 1` gives a branch plus `xor`. Admitted `_snd_IsSongDone` (`ogi`): `== 0` is exact 14/14, `< 1` is 12/14 (`MSC7-CFG2-CTRL-SONG/`). The spelling of an equivalent predicate can matter.

**MSC7-C22: in a `for` loop, `continue` reaches the increment and test while `break` leaves; a target branch into `inc si` is a `continue`. SUPPORTED.**
- `_FillHolesRN` (`baseline`): `continue` removes one of the two branch-destination mismatches.
- `evidence/codegen-facts/MSC7-C22/`.

**MSC7-C24: a dead `sizeof(action) != 16` guard before _DoMenuEntry's switch steers its shared SaveGame tail. FALSIFIED.**
- The tested object is identical (`evidence/codegen-facts/MSC7-C24/`, assigned fragment profile). The historical 181/183-opcode draft was open. The whole shell now reproduces _DoMenuEntry by restarting the timer in each successful command arm, placing the surviving call in the push-zero arm with the forward branch from +01A9 under `unit /NTSIMANT_MODULE`. See `build/workers/q-shell/REPORT.md`, `build/workers/t-tails/shell.c` and `src/recovered/tu_simant_0000_01B6_StopSimulation_33_reviewed-71a96e7664.c`. The dead guard remains a negative.
- Validated 2026-12-12 for the whole-unit resolution.

**MSC7-C26: case exits can select which predecessor retains a shared call or cleanup tail. VERIFIED, narrow.**
- Reproducer: `build/workers/t-tails/shell.c` and `REPORT.md`, `unit /NTSIMANT_MODULE`. In MAINWNDPROC, both READY arms call directly with explicit DefWindowProc forwarding after the case. The activation jump at +067A reaches the deactivation arm's call at +074A. Forwarding after the low-memory arm sends +0947 back to ADD SP,4 at +074F.
- Separate direct zero returns from post-switch zero exits to retain SetCursor in the class-cursor path at +0A05. Sending every success through `break` perturbs tracking cleanup and can change _InitApplication's frame. Among the ten q-shell controls, merely swapping if/switch arm order keeps the call in the first emitted arm (including the current source, `build/workers/q-shell/tails.py`, `ACTIVATION.json` and `REPORT.md`).
- Independent `unit /NT_TEXT` control: `build/workers/r-gateway/gateway.c` and `REPORT.md`. An explicit DefWindowProc return from uninitiated ACK lets the arm start the argument pushes at +0014. Falling into the default emits a jump and adds two aligned bytes.
- Validated 2026-12-12, shell and gateway admitted. C12 and C23 still apply to their earlier controls.

**MSC7-C27: C3 deletes an eligible visited word-register copy when both registers list each other or their equivalence lists share an operand descriptor. VERIFIED.**
- For distinct registers, C33216 at `421FB4` and `421FCC` checks both directions. If either fails, `421FFA` reports the common-descriptor test. The deletion call is at `42289E`. A copy survives this test on a visit when at least one directional lookup fails and no descriptor is shared.
- Reproducer, `unit-zi /NTFILES`: compile the complete [M87 source](../src/whole/M87.c) as SAVE.C with the [whole recipe](../layout/whole-sources.json). Use the pinned [pass emulator](../tools/c2_emu.py) for instruction traces. In a control, replace the drive query's guarded conversion with `toupper(name[0]) - '@'`. C3 turns the first spill reload into `MOV AX,BX` on walk one and deletes the same node on walk two with results `1,1`. The branch target saves one representative per register and prefers the spill for BX, leaving only the AX-to-BX direction. On both retained copies in the admitted source, the last walks return `1,0,0`.
- Independent reduction: a word-copy probe with both lists holding only the same spill deletes the copy on the fallback lookup, even with the first directional test false. A real extra predecessor retains both copies but adds a test. An impossible predecessor folded too early loses the first copy again. Validated 2026-12-13 with the complete admitted M87 and reduced C3 traces.

**MSC7-C28: a merged exit can add a C3 register walk and change equivalent register operands. VERIFIED for _win_ClearObjToEOL.**
- Reproducer: `build/workers/t-tails/simtwo.c`, `third.py`, `RESULTS.json` and `REPORT.md`, `unit /NTSIMTWO_MODULE`. After the left unlock/return fixes the C2 ranges, give the failing right guard its own unlock/return. C3 still emits one common unlock tail, but runs six register walks instead of five. The alternating equivalent-register choices fix exactly three ModR/M bytes (+A9, +BD, +CF), with the same C2 register assignments.
- One-exit control: 7,664/7,667 literals and 497/497 fixups. In the signed-prefix _SaveGame controls, an extra walk does not preserve the missing MOV (C27). Validated 2026-12-12, F9's admitted member.

**MSC7-C29: C3 local cleanup can remove a branch and label after the last register walk. VERIFIED.**
- C33216's outer loop runs jump optimization (`413885`), local peepholes and label cleanup (`41389A`), conditional liveness (`4138BA`), then conditional register walks (decision at `4138CF`). The first iteration can walk registers twice. The jump and shared liveness/register state governs the budgets. A changed jump pass can force a walk at zero register budget. Local cleanup has a separate change flag that can repeat the loop without forcing a walk.
- After convergence, C3 performs return expansion, then loop motion, byte encoding, branch sizing and padding. Ordinary line or /Zi block records did not clear register equivalence on this path.
- Reproducer, `unit-zi /NTFILES`: [M87](../src/whole/M87.c) as SAVE.C, with the C27 trace points and the pass entries above. The repeated unsigned comparisons keep an actual branch reference to the lowercase reload through four walks. Cleanup afterward drops its branch, comparison and empty label with no further walk. A shorter guard folds before the last walk and loses the copy. A changed jump pass at zero budget can also revisit and delete it. Validated 2026-12-13, [whole-build admission](../evidence/recovery/whole/build.json). The admitted source is EXACT_STEERED.

## 5. Far pointers

**MSC7-P1: copying a far parameter to a local alias before its null check emits one `LES` from `[bp+6]` and reuses `ES:BX`. SUPPORTED.**
- Control: admitted `_GRectOutline` (81/81, 186/186 bytes).
- Probes: `build/supervisor/slotprobe/f_farptr_shapes.*`.
- Counterexample: `_font_DumpFont` (`og` profile); the alias there adds a home instead.
- Validated 2026-09-27.

**MSC7-P2: a far call between testing a pointer and using it produces a BP home for the pointer, `LES`, and `push es:[bx]`; without the call, access folds to a direct global push. SUPPORTED.**
- Probes as P1.
- Unexplained: `_win_ModeControlClosed`/`_win_CasteControlClosed` push `es:[bx]` with no intervening call (U3).

**MSC7-P3: a LOCAL far-pointer alias of a far parameter, used for the null check and later dereferences, collapses the offset/selector pair into one `LES [BP+N]`. A macro alias that expands to the parameter behaves like direct use (separate MOVs). SUPPORTED on all four profiles (`baseline`, `og`, `ogi`, `oi-ga`).**
- Admitted control `_GRectOutline`: exact with the alias; direct parameter use gives 67/81 with split loads.
- Toys: struct and scalar pointee give direct/macro = 30 bytes, alias = 26 bytes with LES.
- Evidence: `evidence/codegen-facts/MSC7-P3*/`, build/workers/f-study-p3/REPORT.md.
- Tension observed in `_gr_BitMapSize` and `_SetDevicePalette`: the alias restores LES/LDS but adds a home (F2), so the target needs the alias AND one fewer other home-holding local.
- Validated 2026-09-28.

**MSC7-P4: a far-pointer field set to `&named_far_global` and tested before a far call gets a pointer home, an `ES:BX` compare and a post-call `LES`, but MSC 7.00 folds the call ARGUMENT to a direct `push ES:[global]`. SUPPORTED as a boundary.**
- Scalar, struct-member, `*p`/`p[0]`, macro, pointer-arithmetic, based and volatile-pointee forms did not produce the target's `push ES:[BX]` (_win_ModeControlClosed/_win_CasteControlClosed, U3).

**MSC7-P5: what triggers an early `LDS`. OPEN.**
- The admitted `_PointInRect` and `_FlipWords` use DIRECT far parameters and get `LDS`; adding an alias breaks them.
- A minimal far-source walk produced no `LDS` under any profile.

**MSC7-P6: a far field pointer can move a store into a variadic argument tree before register allocation. VERIFIED for _MciOutWave.**
- Reproducer: `build/workers/t-tails/REPORT.md`, `sound.c` or `sound_with_decoder.c` and `wave_trials.py` in that directory, `unit /NTGR_MODULE`. Assign and read through `unsigned long far *length = &header->length`. C2 puts the store after rootWnd inside the WinPrintf argument tree. Code pushes rootWnd at +013D, stores both length words and pushes the length at +014E. The unsigned-size form loses the old DWORD spill (796→788 bytes, ENTER 3Ah→36h).
- Counterexamples: a pointer for only the store, followed by a direct member read, keeps the 796-byte body. The signed-sample direct-member control is already 788 bytes but pushes rootWnd at the wrong site (offset field +014C versus +013F).
- Validated 2026-12-12, admitted `src/recovered/tu_gr_768C_7712_UncompressDACInstrument_29_reviewed-295b248505.c`.

## 6. Data and literals

**MSC7-D1: string literals are packed back to back in `_DATA`, while named `char` arrays of odd length are word-aligned. SUPPORTED.**
- `_SetPause`/`_PauseGame`: the target's two menu strings sit 17 bytes apart (0x900/0x911). Named arrays gave offsets 0/18; struct and single-array forms keep the spacing but change the code (build/workers/f-pauseunit/REPORT.md).
- Open question: how three functions share one copy. Answered for `_SetPause`/`_PauseGame` by a steered label split (admitted EXACT_STEERED, 2026-09-28).

**LINK-D1: file backing of packed FAR_DATA depends on initialized contributions and placement. VERIFIED.**
- Original reproducer: MSC 7.00 `/AL /G2 /Gs /Oelw`, LINK 5.30 `/PACKDATA` and original SIMANTW.DEF segment order, `evidence/experiments/commdata-layout/reproduce.py` (8 variants). Private `PACK FAR_DATA` can be word-aligned, file-backed zero fill. _DeleteNode's admitted arrays prove 25,094 such bytes. Trailing default uninitialized `static far`/`huge` and FAR_BSS COMDEFs add only minimum allocation in that fixture.
- Counterexample to a memory-only rule for default FAR_DATA: `unit /NTGR_MODULE` emits a paragraph-aligned INPUT5_DATA with a 42-byte implicit prefix and initialized payload in `build/workers/t-tails/sound.c`. The oracle places this contribution inside file-backed segment 8. The `l-link` LINK 5.30 diagnostic packs initialized `INPUT6_DATA` contributions into segment 9 and places trailing FAR_BSS after them. `build/workers/l-link/kit/GAME.DEF` and `kit/primary.rsp` record the input context (LINK-D2).
- A zero comparison cannot establish initialized ownership. `build/workers/i-integrate/REPORT.md` records the sound prefix collision. Validated 2026-12-12 for the narrowed scope.

**MSC7-D2: an explicit terminal `\0` adds an initialized byte to a used string literal. VERIFIED.**
- Reproducer: `unit /NTANTEDIT_MODULE`, `build/workers/i-integrate/REPORT.md` (QUEUE2), `src/recovered/tu_antedit_A4BC_CheckRainArray_25_reviewed-19c39bcdd3.c`. Compare the single-NUL spellings from the pre-transfer worker source. The staged `build/workers/i-integrate/yard_window.c` has both literals. `"%d\0"` for ColonyTotalRed and `"kidballoon\0"` retain the original first NUL and emit a second zero at DGROUP 18D3 and 1917. The member now owns these bytes through initialized literal data.
- Counterexample: the single-NUL literals leave these zeros as alignment, which does not preserve the old initialized ownership. Runtime consumers still stop at the first NUL. No claim follows about an arbitrary string merging or ordering case.
- Validated 2026-12-12, yard_window admitted with steering disclosed.

**MSC7-D3: generated FAR_DATA segment names depend on the input stem and segment numbering. VERIFIED.**
- Reproducer: `build/workers/p-sound/REPORT.md` and `sound.c`, `unit /NTGR_MODULE`. Staging as INPUT.C, SOUND.C and INPUT5.C gives INPUT5_DATA, SOUND5_DATA and INPUT55_DATA for the controlled ordinary far definition. The 230-byte sound contribution also uses paragraph alignment and the INPUT5_DATA name. `/Zi` can change the suffix by two in the `l-link` trial. `INPUT5_DATA` in two objects does not establish common source or placement.
- Independent placements: sound at 0008:8D00 (230 bytes, four selector sites and 174 offset constraints) in `build/workers/t-tails/sound.c` and edit at 0008:8DF0 (28 bytes, public anchor +6) in `build/workers/p-editview/antedit.c`. For private offsets require independent NE selector and ordinary offset evidence, and compare the complete extent and loader map (see `build/workers/i-integrate/REPORT.md`).
- Counterexample: changing the sound state to `__based(__segname("SIMANT_DATA_GROUP"))` changes alignment, pools and code, and fails placement. An independently placed segment may still fail the complete member for other reasons (the pre-fix sound argument schedule).
- Validated 2026-12-12, both corrected members admitted.

**LINK-D2: LINK 5.30 preserves logical placement constraints and relocation ordering responds to object record boundaries. SUPPORTED for the diagnostic link.**
- The diagnostic used mixed legacy and debug objects under LINK 5.30 with `/PACKCODE`, `/PACKDATA` and `/ALIGN:512`. `/FARCALLTRANSLATION` produced `90 0E E8` for same-segment far calls. Qualifying DEF data segments with `CLASS 'FAR_DATA'` avoided empty CODE segments and incorrect PRELOAD propagation. The admitted [DEF](../src/whole/GAME.DEF) and [response](../src/whole/GAME.RSP) retain those settings.
- On the tested byte-stable units `/Zi` splits LEDATA at public boundaries and changes chain order. With the RNG unit also using `/Zi`, segment 5 goes from 184 to zero differing chain bytes and segment 6 from 382 to 15. Wider `/Zi` changed eight units' code and generated segment names. A real-mode runner also returned zero once with a wrong chain. Check the bound NE and all relocations.
- Validated 2026-12-12 on the ten-segment diagnostic, which differed by 58,214 file bytes with the excess sector counted. The exact whole build supersedes that diagnostic. OMF-D2 gives the scoped cut rule.

**MSC7-D5: tentative declaration order can affect LINK's allocation of communal symbols. VERIFIED for the whole recipe.**
- MSC 7.00's optimized whole-unit flags changed the COMDEF order of Mcommon, M304, M305 and M316 relative to the old /Oelw builds. The changed order was identical with and without /Zi. Rotating declaration groups restored the sequence of communal allocations in the test link.
- In the LINK 5.30 controls, swapping H_BPop and RMapPnt in M304 changed their allocation order. First mention determined that tie. A consolidated header in either tested declaration order moved allocations, including PLOCALHEAP. Neither C declaration order nor COMDEF record order alone predicts every address across the contributor objects.
- Reproducer: [M304](../src/whole/M304.c) and the [whole source and steering manifest](../layout/whole-sources.json), `unit-zi` with each unit's catalogued segment. Compare the normal recipe's `layout.commons` and the LINK MAP with the variant after swapping the two declarations. The staged variant is diagnostic and the canonical hash gate rejects it. Validated 2026-12-13. The [allocation receipt](../evidence/recovery/whole/build.json) records the successful contributor split.

**OMF-D2: C3 line events, output limits and CodeView boundaries cut LEDATA and affect NE chain order. VERIFIED for ordinary 16-bit CODE.**
- At `41A254`, C33216 requests a flush on a line event when the existing line-pair buffer contains more than 100 dword slots. A committed pair uses two slots. At `41F880`, the pending valid line and offset are appended when the old offset is not FFFFh and both values differ from the incoming pair. Writing LINNUM closes the outstanding CODE record. A full interior buffer usually emits 52 pairs, or 51 when the pending pair collapses. End-of-function flushes can include a line-zero terminator.
- The ordinary record cursor limit is greater than 949 and the fixup count limit is 146, tested before emission continues. With a one-byte segment index the cursor includes six bytes of overhead. The first size check at a payload of 944 or higher triggers a cut, subject to emission granularity. Size cuts leave the line buffer intact. Discontinuities, procedure and symbol boundaries, and retained CodeView labels also cut records.
- C3 drains these FIXUPP entries in descending site order per CODE record. LINK 5.30 prepends loader sites, producing ascending sites within a record and reversing the order of records for a target. A matching semantic relocation set can therefore have different physical chain bytes.
- Reproducer: under `unit-zi`, compile a procedure with 108 consecutive calls to one external function. With one call per line, record starts occur at code offsets 260 and 520 (decimal). Two calls per line retain the cut at 520. One source line has no interior cut. A longer single-line call run cuts after 146 fixups. A retained label can cut unchanged CODE even below the line threshold. For a real control, compare the emitted records for [M33](../src/whole/M33.c) with its four clamp tests written as single-line `else if` pairs. The [whole source manifest](../layout/whole-sources.json) records the reproducing cut at 1216h. Validated 2026-12-13 with C3 traces, controlled OMF trials and the [whole-build admission](../evidence/recovery/whole/build.json).

**RC-D1: RC 3.10 with SDK 3.00 RCPP reproduces the resource table and absolute payloads. VERIFIED.**
- Reproducer: [resource source](../src/rc31/SIMANT.RC) and `python tools/whole_link.py`. SDK 3.10 RC in both passes, SDK 3.00 RCPP.EXE/RCPP.ERR, LINK 5.30 `/ALIGN:512` unbound host. RC compiles with `/r` and binds with `/t /30`. The table has 41 rows and shift 9.
- Omit CURSOR/ICON memory options and use bare uppercase names. RC 3.10 defaults leaves to 1010h, groups to 1030h; binding sets 1C10h/1C30h. `/30` gives expected Windows 0300h and `/T` gives NE flags 030Ah. Explicit PURE or DISCARDABLE and RC 3.00 compilation produce wrong 1030h leaves. Using only the newer binder does not fix that. Quoted names and `/K` change table bytes or placement.
- Counterexample: on the earlier diagnostic host the payloads started one sector late because segment 7 was too large. The SDK 3.10 RCPP run timed out. The bound whole build validates absolute placement on the production LINK host. Validated 2026-12-13. [Whole-build admission](../evidence/recovery/whole/build.json)

**OMF-D1: LINK 5.30 consumes the SDK Windows runtime's one-byte far-return overlays. VERIFIED for six pinned members.**
- Reproducer: `build/workers/d-debt/REPORT.md`, `helpers.py` and `probe/TEST.RSP`, with SDK 3.00 LIBH sources ldiv.asm, lmul.asm, lrem.asm, almul.asm, uldiv.asm and LLIBCW os2/hdiff.asm (original archive members). LINK 5.30 emits the later LEDATA's `CA 08 00`, or `CA 06 00` for almul, starting at an earlier record's terminal `CB`. The 524-byte diagnostic includes the inter-member zero and the KERNEL.113 selector. The six actual members prove 521 new bytes.
- Counterexamples: generic OMF parsing rejects the overlap and unknown hashes stay rejected. Some overlays follow an intervening FIXUPP and lmul has two overlays. The MSC 7.00 LIBH ldiv/lrem replacements differ from the SDK members. This is runtime archive input, independent of the application's `unit` C flags.
- Validated 2026-12-12, `build/workers/i-integrate/REPORT.md` QUEUE7 and the pinned SDK-only reader `tools/sdk_runtime.py`. The six admitted proofs preserve original object identity.

## 6b. Steering

**MSC7-X1: code-free constructs the optimiser deletes steer home order or register choice. FALSIFIED.**
- Tried: a self-read `(void)x;`, a self-comparison, a discarded `&x`, and a compile-time or loop-invariant dead guard.
- Result: across `_AnimYellowFight`, `_CarpetFloorR`, `_win_ClearGroupAreas`, `_win_DrawGroupObjects`, `_DoToAlarm`, `_DoRandAntAA`, `_DoDigOutAntA`, `_YellowFight`, `_DoNestingR`, `_DrawCastePopUp` (f-slotsteer) and `_MowerFall` (f-study-e16), every such construct compiled to the IDENTICAL object, each with its assigned profile.
- MSC 7.00 allocates homes and registers after these constructs are gone.
- A construct that survives into the code, such as address-taking or `volatile`, changes the allocation but also the bytes, and in every case tried it lowered the match.
- Consequence: for allocation-only residues, EXACT_STEERED needs a construct that changes the compiler's intermediate state without surviving in code, and none of the tested kinds does. The allocation is decided by which live values exist and how they are used (F2, F3, F1F, R1–R3).
- Evidence: `evidence/codegen-facts/MSC7-X1/` (probe reports), build/workers/f-slotsteer/REPORT.md.
- Validated 2026-09-27.

**MSC7-X2: a named temporary for a subexpression in ONE branch (`value = mapX << 5; return T[value + mapY];` beside a sibling arm that indexes inline) can change the register schedule of the whole function, and it survives into code, unlike X1 constructs. SUPPORTED (one admission).**
- Found by tools/permuter.py on `_GetSmellT` (`baseline /NTSIMANT1_MODULE`). It took the draft from 45/46 to body-exact; admitted as EXACT_STEERED in `simant1_9612_scaffold` (2026-09-27).
- Contrast E18: in straight-line code a temporary disappears. Here it sits in one arm of a branch whose other arm computes the same subexpression inline.
- Consequence: allocation residues respond to the placement of temporaries and subexpressions, which the permuter's introduce/inline-temporary mutations explore.

## 6c. Toolchain and profile

**MSC7-T6: /Zi can change optimized stack homes, and real lexical scopes can restore them. VERIFIED on the measured whole units.**
- Reproducer: compile [M69](../src/whole/M69.c) as INPUT.C under `unit-zi /NTMEDIA`. Compare the current form with `objs` widened to function scope, then compare the latter with and without /Zi. In the original widened control for hanim_RenderAnimSet, adding /Zi changed ENTER from 22h to 24h and moved BP-relative operands. Scoping `objs` from the buffer lock through its final use lets the width local reuse a home and restores the original operands. [M70](../src/whole/M70.c) uses a separate parser scope in myBeginSong and limits WaveTime to its arm in myBeginSound.
- In [M88](../src/whole/M88.c), the scope of the invalidation rectangle restores the old homes. That refit gives the same runtime contributions with and without /Zi. Other units also retain byte-identical CODE when /Zi is toggled, even when record cuts change. The effect depends on source and unit context. Validated 2026-12-13. The [source manifest](../layout/whole-sources.json) records the affected units and their refits.

**MSC7-T1: a flag-only change fixes the tested single-choice fragment or whole-unit tails. FALSIFIED for the two fixed corpora.**
- 2026-09-28: 24 frontiers, each with its assigned profile plus a single `/Oa /Os /Ot /Oc /Oo /Oz` change or removal of `/Ow`. None became exact or moved its first divergence later. `/Os` changed 21 (20 worse), removing `/Ow` changed 8 (5 worse). The other rows reported no change in this fragment sweep (`evidence/codegen-facts/MSC7-T1/flag_sweep.py` and `flag-sweep-24-residues.json`).
- 2026-12-12: fixed `q-winobj/simtwo_C0B2.c`, `q-edmisc/save_load.c` and `p-sound/sound.c` (all under `build/workers/`), relative to `unit` for SIMTWO_MODULE, ANTEDIT_MODULE and GR_MODULE respectively. `build/workers/t-tails/REPORT.md`, `matrix.py` and `RESULTS.json`: 39 settings, 36 warning-free, 28 distinct pass tuples, zero strict repairs. Every target code change altered at least one peer span. `/Gt32` brings _SaveGame to 626 bytes but still omits the copy and grows _LoadGame two bytes. `/Oo /Ov /Of /Op` individually, compact `/Oxwz` and explicit `/Oegilwzfv` leave these objects identical. Warned or unsupported formats have no strict verdict.
- Counterexamples to a universal flag negative: `/Oz` fixes yard/creature hoists (T4), `/Ob2` restores six TUs (I1), and `/GA` changes MYENUMFUNC's prologue (T3). The fragment and three-tail negatives do not decide those contexts.

**MSC7-T3: one command line reproduces the tested complete units and diverse admitted controls. VERIFIED.**
- Reproducer: `build/workers/i-flags/reproduce.py`, `MATRIX.json` and `REPORT.md`. `CL /c /AL /G2 /Oxwz /Ob2 /GA /NT<segment> INPUT.C` and the explicit `unit` produce identical OMF on the six fixed units: `evidence/experiments/ob2-pilot/simant1/simant1.c`, `p-blacknest/simant1_2D4E.c`, `p-rednest/red_nest.c`, `p-yellowcmd/yellow_commands.c` and `p-yard/{yard,yard_creatures}.c` (last five under `build/workers/`). All 147 publics, 56,606 code bytes, 6,046 fixups and 177 LINK translations pass. Real and emulated objects agree in 48/48 unit and 24/24 control builds including negative rows.
- CL's `/Ox` supplies `/Gs`, defaults to `/Ob1` and omits `/Ow`. Measured full compact expansion at the pass strings is `/Gs /Ocefgilotvwz /Ob2` plus `/GA` and model/group flags. The shorter explicit `unit` omits f and v. The two forms' measured equality has a bounded corpus.
- Controls: `/GA` restores MYENUMFUNC's callback prologue (42→48 bytes); omitting `/Oi` loses _ConvertMonoBitmap, _SetHelpCursor and _BlockMove. Two of 22 unchanged fragment admissions fail `unit`, then match with DOS-based bodies (_DigTileThemB and _win_SetColorFromObj). Removing `/Og` instead restores the old spellings at the cost of all six complete units.
- Validated 2026-12-12, `layout/compiler-profiles.json` profile `unit`. The 52 admitted `unit` sources in `build/workers/t-savegame/lastwalk.jsonl` also pass. Historical command spelling and use by every original object remain OPEN.

**MSC7-T4: /Oz replaces /On in the front end and optimizer and can hoist far addresses or change value homes. VERIFIED.**
- Reproducer: `build/workers/p-yard/reproduce.py` and `pass-options.json`, `yard.c`, `yard_creatures.c` and `REPORT.md`. The yard settings in the fixed-source matrix are `/AL /G2 /Gs /Oegilw[z] /Ob2 /NTSIMTWO_MODULE` and `/Oeglw[z]` for creatures. C1 and C2 switch `-On` to `-Oz`, C3 options stay fixed. A later `/On` reverses the selection. Both also match under `unit` (T3).
- SimKidInside and DoAntLions save Tindex and AntsEatenByLions as one offset/selector pair before the loop, then reload with LES. Code grows by 8 and 6 bytes, the frames gain four bytes, and SimKidInside loses one selector-pool word. In `build/workers/p-lifetiles/life_tiles.c` and `REPORT.md` (`/AL /G2 /Gs /Oeglwz /Ob2 /NTSIMONE_MODULE`), the paired DropMyFood body plus `/Oz` homes both heading values at BP-6 and adds two padded bytes. In `build/workers/p-editview/matrix/typed.c` the toggle restores the loop schedule in DrawSpider, DrawBalloons and PutLifeAndTile.
- Counterexamples: four other i-flags units and all 22 unchanged single-member controls are neutral to `/Oz`. In `build/workers/p-sound/first.c` (`/AL /G2 /Gs /Oegilw[z] /Ob2 /NTGR_MODULE`), it makes the RIFF loop four bytes shorter by changing segment-register allocation. Adding `-Oz` to C2 only with `-On` still present is not a reproducer (p-editview).
- Validated 2026-12-12, yard and creatures admitted. The dated T1 fragment negative did not test these complete-unit effects.

**MSC7-I1: /Ob2 expands eligible ordinary same-TU functions, including definitions after their callers. VERIFIED.**
- Reproducer: `evidence/experiments/ob2-pilot/simant1/reproduce.py`, `simant1.c` and `REPORT.md`, `/AL /G2 /Gs /Oeglw /NTSIMANT1_MODULE` with omitted option, `/Ob1` and `/Ob2`. Omitted and `/Ob1` give the same 8,494 code bytes. `/Ob2` gives the exact 11,598-byte member, including 31 publics, private data and fixups. _DoAntSim grows from 294→762 and _DoAttackAnt from 423→640. Both keep independently emitted public definitions of their expanded callees.
- Counterexamples: _DoAntSim still calls DoAntSimA, _StartFightA still calls GetWinner in the final pilot, and r-index `block_helpers.c` has no expanded same-file calls under `unit /NTSIMTWO_MODULE`. Rebuilding the old DoSmells 18-public fragment with `/Ob2` wrongly inlines GetWinner (StartFightA 137→367). In the T3 matrix `/Ob0` and `/Ob1` agree and fail all six fixed sources under the corresponding explicit toggles.
- Validated 2026-12-12, admitted `src/recovered/tu_simant1_0000_DoAntSim_31_reviewed-3c4edd62b0.c`. The standalone `evidence/experiments/ob2-pilot/DoAttackAnt.c` pilot is supplementary evidence.

**MSC7-I2: live helper locals can suppress /Ob2 expansion without requiring a larger standalone body. VERIFIED, narrow.**
- Reproducer: `build/workers/p-rednest/red_nest.c` and `REPORT.md`, `/AL /G2 /Gs /Oeglw /Ob2 /NTSIMANT1_MODULE` and `unit` (T3). Keeping both SimEggR `age` and `slot` retains its 223-byte body and the call. Removing either expands SimEggR and grows DoNestAntR by 202 bytes. Pilot `simant1.c` retains the 241-byte GetWinner with four named caste/color intermediates, whereas the old compact fragment expands it (I1).
- Independent controls: `build/workers/q-patches/ant_lists.c` and `REPORT.md` (`unit /NTSIMONE_MODULE`), two coordinate locals retain RemoveFromAList out of line; repeating `index + 1` instead shortens the standalone body by 14 and still expands it. `build/workers/q-gfx/strings.c` and `REPORT.md` (`unit /NTGR_MODULE`), a separate cursor prevents 18 expansions that otherwise add 3,968 bytes to PrepareStrings and stop the outer initializer's expansion.
- Counterexample to a standalone byte-size cutoff: the SimEggR and GetWinner controls change inline eligibility while the matching standalone extent survives. p-editview also retains ScrollEditBy out of line by taking its address through a local near function pointer that C2 reduces to a direct call (`antedit.c`, `unit /NTANTEDIT_MODULE`). Exact cost metric and threshold remain OPEN.
- Validated 2026-12-12, red nest and surface admitted.

**MSC7-T5: C4713 can restart individual functions and still emit a strict whole member. VERIFIED for three observed sites.**
- Reproducers: `build/workers/p-yellowant/yellow_ant.c` at `unit /NTSIMANT1_MODULE`, and `build/workers/r-bitmaps/gdi.c` at `unit /NTGR_MODULE`. Reports in both directories and `build/workers/i-integrate/REPORT.md`. The ordered restart signatures are GetMyDis at INPUT.C:629, reg86.c:1022; and in the GDI run CopyBitmap2 at INPUT.C:451 then CopyMonoBitmap at INPUT.C:510, both grammar.c:1.147 line 155.
- Locked real and emulated passes agree on logs and complete OMF. GetMyDis's `int GetDis` control removes the warning but adds 128 code bytes and removes six uninitialized CONST bytes. GDI `baseline` is clean but ruled out, while `oi` and `ogi` restart and are also ruled out. A successful restart alone predicts neither exactness nor the historical warning.
- Validated 2026-12-12, both admitted. The recorded controls require the successful compiler marker, exact OMF equality and the specific ordered diagnostics.

**MSC7-T2: CL passes pass-2 options to C23216 only through `MSC_CMD_FLAGS`, and `/d2...` debug options are not forwarded (D4002). SUPPORTED.**
- A real captured value: `-ef c23.err -il <tmp> -A lfd -Bm 2048 -Oc -Oe -Ol -On -Ot -Ow -G2 -NT _TEXT -W 1`.
- C23216's own option table (raw ~0x5863e) also lists `-db# -dt# -pr -nogen -pathgen`. These can only be reached by invoking C23216 directly.
- Allocator modules named by asserts: `globregs86.c`, `glregs86.c`, `reg86.c`, `regMD.c`.
- Evidence: f-study-c2 (worktree simantw_wt_c2). Direct invocation is being tested (f-study-c2b).

**MSC7-P1: per-function `#pragma optimize` does not explain the allocation-only residues. FALSIFIED for that dataset; one SUPPORTED lead.**
- Semantics (P1-P4): `#pragma optimize("<letters>", off|on)` affects only the wrapped function, and `("", on)` restores the command-line profile. `e` off removes the SI/DI saves; `l` off equals `loop_opt(off)`.
  - The manual documents `a,w,b0,b1,b2,c,g,e,l,x,z,n,p,r,s,t`.
  - Unknown letters (`q`) are silently accepted, so parser acceptance proves nothing.
- Sweep: 47 settings on 16 open register/home-only frontiers plus antedit helpers 3:6250/3:63FE, each under its assigned profile. No setting closed their register or home differences.
- Lead: `_DecodeString` (object profile ogi) reaches an exact 172-byte body (70/70 opcodes, 9/9 fixups) with `optimize("z", on)` or `("n", off)`, the loop-optimisation letters. It fails only on private `_BSS` placement.
- Evidence: evidence/codegen-facts/MSC7-PRAGMA-P1..P4 and build/workers/sup-pragma/REPORT.md.
- Admission goes through layout/pragma-review.json: supervisor-reviewed, EXACT_STEERED, and only after a strict complete-member proof.
- The 172-byte lead was a fragment result. _DecodeString is now exact without a pragma in the `unit /NTSIMANT_MODULE` shell member (`build/workers/q-shell/REPORT.md` and `src/recovered/tu_simant_0000_01B6_StopSimulation_33_reviewed-71a96e7664.c`, validated 2026-12-12). The 47-setting negative retains its original scope.

**MSC7-M1: `-Bm` is a fixed KB cap on C2's pool heap. VERIFIED.**
- CL always passes `-Bm 2048` from its option table (CL.EXE VA 0x4205a4); the value does not depend on free memory.
- An undocumented `/Bm<n>` overrides it. C2 checks the cap in its pool allocator (0x4231d8).

**MSC7-M2: heap exhaustion is binary. VERIFIED.**
- On the first failure C2 prints warning C4703 and recompiles the function without global optimisation. The code is byte-identical to `/Ow`.
- A second failure is fatal C1002.

**MSC7-M3: memory limits (`-Bm`, DOSBox/DPMI memory, Windows hosting, C7PATB, TU position) explain the allocation residues. FALSIFIED.**
- 1,490 end-to-end compiles of all 26 parked frontier/best drafts showed only three regimes: fatal, degraded or normal. No register or home order changed.
- A unit context raises the threshold by only 0-6 KB.

**MSC7-M4: C7PATB changes the tested loader/driver binaries while leaving all three code-generation passes identical. VERIFIED.**
- Reproducer: compare locked MSC 7.00 with the C7PATB tree using the same `unit` flags under Windows 3.1 DOSBox-X and TMP `W:\`. C13216, C23216 and C33216 hashes agree. CL has 01→00 at 0E54h. MS32KRNL.DLL has 01→00 at 2B8Ch and four differing bytes at BCh..BFh in these copies.
- FALSIFIED: the patch fixes the tail on any of `q-winobj/simtwo_C0B2.c`, `q-edmisc/save_load.c` or `p-sound/sound.c` (under `build/workers/`). All three real OMFs match stock and fresh stock emulation, preserving their failing verdicts. The separate c7patch.zip manifest lists no replacement code-generation pass.
- Counterexample to a claim about all observable behavior: the patch addresses DPMI memory behavior. This test fixes the TMP and host and measures output for these inputs. The five-unit follow-up was conditional and did not run. Validated 2026-12-12.

**MSC7-M5: heap phase. C2 sometimes reserves an unused dead copy of a struct or array local in the frame, depending on its heap's 16-byte alignment phase. VERIFIED.**
- The phase shifts with the TMP path length (period 16) and with the functions compiled earlier in the same file.
- Only the ENTER size and BP offsets change, never registers.
- 9 of 333 open drafts vary with it: AddIndex, FileSelect, MakeBalloon, Mini_DrawMapI, ProcessPost, UpdateListBox, myBeginSong, EditToolsMenu, GtRegisterClass.
- At some phases, AddIndex (0x18), myBeginSong (0x150) and GtRegisterClass (0x4e) get the target frame.

**MSC7-M6: the admitted sources' phase window is TMP path length mod 16 in {2..5}. SUPPORTED.**
- The compiler service's `W:\` is inside it, and all 406 admitted sources are exact.
- The reference batch runner's `W:\B0000` is outside it: tu_gr_7712_IsMMMidiAvail_21 and tu_text_7370_NbFinalStatus_14 stop reproducing.
- All 23 admitted `/Oi` sources are exact only in the window.

**MSC7-M7: judge the frame residue of a phase-sensitive function in its unit context, never by choosing a phase per function. SUPPORTED.**
- AddIndex inside its admitted unit, at the normal TMP, gets the target frame (stack differences drop from 27 to 13), and the unit's five admitted functions stay identical.
- Evidence for M1-M7: `evidence/codegen-facts/MSC7-M/` (REPORT.md, summary.json, scripts, result tables).

**MSC7-C25: a caller in another code segment, compiled AFTER a `static near` helper placed by `#pragma alloc_text`, gets a plain `E8` near call without a fixup. SUPPORTED.**
- Seen assembling antedit:00F4 with the static helper 3:16D4 (UpdateEditBuffers): `_DoEditScrollLine` must be defined before the helper to reproduce the original fixup-free call. The unit records that order as EXACT_STEERED.
- Evidence: unit antedit_00F4_OverlayTileSet_26_reviewed.
- Matcher support for calls into still-unrecovered static helpers (library_match `HELPER_STAND_IN_REASON`) is described in the unit and in tests/test_helper_stand_in.py.
- The admitted whole ANTEDIT member uses an ordinary same-file near UpdateEditBuffers and no alloc_text pragma (`unit /NTANTEDIT_MODULE`, `build/workers/p-editview/REPORT.md` and `antedit.c`, validated 2026-12-12). The pragma observation applies to the split-source control.

## 7. Unexplained residuals

- **U1 `_WaitHundredths`**: VERIFIED, resolved in `build/workers/q-gfx/menus.c` (`REPORT.md`), `unit /NTGR_MODULE`. Do not retry the old R5 split-add shapes. The complete input matches the long addition and unsigned tick comparison using the tenfold count. No isolated allocator cause was established. The admitted member is `src/recovered/tu_gr_45FA_514C_ms_CheckKeyState_21_reviewed-84603f39bb.c`. Validated 2026-12-12.
- **U2 `_GtRegisterClass`**: VERIFIED, resolved at ENTER 4Eh with the window-procedure assignment and a single WndClass local in `build/workers/r-gateway/gateway.c` (`REPORT.md`), `unit /NT_TEXT`. The old 68h fragment is a counterexample to treating the frame as intrinsic to that assignment. The new control demonstrates context sensitivity without isolating the precise allocator trigger. Validated 2026-12-12, gateway admitted.
- **U3 `_win_ModeControlClosed`**: VERIFIED, resolved without a volatile pointer in `build/workers/q-controls/colony_controls.c` (`REPORT.md`), `unit /NTSIMANT_MODULE`. The fragment's folded direct push and extra reload under `volatile` remain negative controls for the old input. Validated 2026-12-12, colony controls admitted.
- **U4 `_MowerFall`**: VERIFIED, resolved in the complete yard member (E20). The old AL/BH difference was a fragment residue.
- **U5 `_SaveGame`**: VERIFIED, resolved as EXACT_STEERED under `unit-zi /NTFILES` in [M87](../src/whole/M87.c). C27 and C29 explain why the plain conversion loses the copy and why the admitted conversion retains it. The original C spelling is open. Validated 2026-12-13.

## 8. Invalid evidence (do not cite)

- **`_FillMap` `[bp-8]` experiment (2026-09-27)**: the probe was compiled with `baseline /NTSIMONE_MODULE` instead of the assigned `ogi`. It showed a "second register local gives ENTER 8" effect, whose extra slot was a used home, not an untouched one. It says nothing about L7.
