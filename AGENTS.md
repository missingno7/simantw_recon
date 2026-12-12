# Repository working instructions

## Mission (reached 2026-12-13)

`SIMANTW.EXE` is rebuilt byte for byte from readable C and assembly with the original toolchain. `python tools/whole_link.py` builds it with LINK 5.30 and RC 3.10 from admitted objects and the result equals the original (1,137 of 1,137 game functions, 104 runtime members, no raw debt). Read README.md first.

What must stay true:
- **Both gates stay green.** `python tools/validate.py` passes, `python tools/image.py` reports `HYBRID_EXACT`, and the natural build has zero differing bytes. Any differing byte fails; there is no exception list.
- **One command line.** All MSC 7.00 code compiles with `/AL /G2 /Gs /Oegilwz /Ob2 /GA /Zi /NT<segment>` (catalogue profile `unit-zi`). The LZSS packer is C under MSC 6.00A `/AL /Gs /Oegs /Zi` (`layout/pack6.json`). A unit that needs anything else is a finding to prove, not a setting to add. This is a reproducing configuration, not a proven historical makefile.
- **`/Zi` makes source text matter.** Lexical scope of locals changes code, and source line structure changes where object records are cut, which changes relocation chain order in the executable. A source edit that keeps a unit's code identical can still break the natural build; check with `whole_link.py`.

What remains is provenance, not bytes:
- **Replace steering with natural source.** `_SaveGame` (nine no-effect comparisons), the fourteen source-line-layout steerings and the other `EXACT_STEERED` records in `evidence/recovery/provenance.json` reproduce bytes without evidence for the original spelling. A natural source that passes the same gates replaces the steered record.
- **Data ownership.** Four uninitialised reservations (36 bytes) have no provable owner, and most communal variables live in contributor files that reproduce addresses only.
- **Readability.** Names, types and comments can improve wherever the gates stay green.

How work is approached:
- **DOS source first.** `D:\Prog\simant_recon` (github missingno7/simant_recon, MSC 6.00A) holds byte-exact original C for most shared game code (`python tools/xver.py show SYMBOL`). It is the source-shape prior. That repository is READ-ONLY for this project; another agent works on it.
- **Whole units.** A unit is one source file in original function order. `python tools/unit_check.py UNIT.c --segment SEG --profile unit-zi` scores it and publishes nothing. The supervisor lands it with `python tools/integrate.py UNIT.c --component COMPONENT ... [--publish]`, then replays `whole_link.py`. Commit and push after each landed change with green gates.
- **Global causes before local ones.** The same residue in many functions means a flag, model, declaration, prototype or TU-context cause. `/Ob2`, `/Oz` and `/Zi` were each found that way. Check those and the fact register `docs/msc7-codegen.md` before reshaping a body.
- **Measure against the real link early.** The hybrid image proves bytes, not object structure: position-forced or overlapping pieces pass it and are unlinkable.
- **Reasoning before search.** A hard tail is first read and explained. When source variants are exhausted, trace the compiler passes under emulation (`tools/c2_emu.py`) to find where the decision is made; that located the `_SaveGame` cause after 13,000 source variants had not. `tools/permuter.py`, `alloc_search.py` and the parking and lane machinery are a last resort.
- **Keep improving the workflow.** Record mistakes, negative results and facts. When the same problem or manual step repeats, build the smallest tool or check that removes it. Drop steps that cost more than they prove. Keep verbose diagnostics under ignored `build/`, not in tracked evidence.

Models for delegated work (Codex workers through `cx`, see the codex-workers skill):
- **GPT-6.3 Astra** (`gpt-6.3-astra`): hard tails and blockers, unit-level root causes, flag and context questions, anything one answer unlocks for many functions.
- **GPT-6.2 Sol / GPT-6.1 Sol**: ordinary module ports, investigations, tooling work, reviews.
- **GPT-6 Luna** (`gpt-6-luna`, `xhigh`): mechanical tasks with an exact recipe and one check (declaration translation, name mapping, inventories).
- The supervising session is the only integrator: workers write in `build/workers/NAME/` and deliver sources that pass `unit_check.py` and tool changes as patch files; they do not publish.

Give a worker one focused context packet per unit (target disassembly from `context.py`, the DOS module, admitted neighbours and their declarations, the unit's profile, known facts, what was already tried) rather than letting it rediscover them.

The text below describes the per-function recovery tooling used before whole units. It still works and its proof rules still apply; where it and the section above disagree, the section above wins.

This project reconstructs readable Win16 SimAnt C through authentic Microsoft-era tools and independent relocation-aware proof. Read README.md and [docs/factory.md](docs/factory.md).

Everyday work is four commands:

1. `python tools/triage.py SYMBOL` and `python tools/context.py SYMBOL` (`--brief`, `--history`; `--list --open` for targets).
   - **triage** gives the blocker class and lane, the recommended next tool, the untried hypothesis families, the exhausted ones and the relevant facts.
   - **context** gives masked disassembly, loader/MAPSYM bindings, compiler profile, unit context, rules, similar admitted sources, the best preserved draft, the same triage summary, `already_tried` (the structured attempt history per family) and prior notes.
   - Begin with the recommended action and an untried family rather than re-deriving the mismatch.
2. Write readable C in your own `build/workers/NAME/` directory. `python tools/search.py SYMBOL a.c [b.c ...]` compiles every hypothesis with MSC 7.00 under the symbol's profile and returns the strict member result and aligned instruction diff. Every session appends a structured attempt record (`evidence/recovery/attempts/`).
   - Always name the round with `--family FAMILY` (controlled vocabulary: `python tools/attempts.py families`) and `--hypothesis "..."`; add `--prediction`/`--falsifier` when you have them. `--meta round.json` is still accepted.
   - Repeating a family that is already exhausted for the function needs `--why-repeat "new fact/tool/evidence"`. This is advice, never a gate.
   - `--note "..."` keeps a durable free-text finding.
   For sampled behavioral diagnostics, run `python tools/emu_diff.py SYMBOL DRAFT.c [--runs N] [--seed S] [--arg name=value]`; read [docs/emu-diff.md](docs/emu-diff.md) for scope and unsupported cases.
3. `python tools/promote.py SYMBOL candidate.c` (or `--unit UNIT --reason ...`) freshly compiles and admits an exact candidate. `--verify-only` runs the complete gate without publishing.
4. `python tools/validate.py` at acceptance or tooling boundaries, not for every hypothesis.

The goal is the whole executable. `python tools/image.py` rebuilds SIMANTW.EXE from admitted objects plus explicit raw debt and must stay `HYBRID_EXACT`. `--debt` lists what is missing, by lane (game code, data, runtime code, merges, resources, link); see "Whole binary" in docs/factory.md. Data symbols use `context.py --data SYMBOL` / `--list --data --open` and `promote.py --data FILE.c`. Reviewed GAME_ASM routines are recovered as real assembly (`.asm` files through the same `search.py`/`promote.py`), never as byte dumps.

MSC 7.00 behaviour is recorded in [docs/msc7-codegen.md](docs/msc7-codegen.md), a fact register with VERIFIED, SUPPORTED, FALSIFIED and OPEN rules plus reproducers; read it before testing a codegen hypothesis, and do not re-run FALSIFIED ones. Controlled compiler experiments go through `python tools/probe.py SPEC.json` (named source axes, the function's assigned profile enforced, and a per-variant report of bytes, frame, homes, registers and fixups); `--record ID` turns a run into reproducible evidence. Propose new rules or status changes in your REPORT.md; the supervisor changes the register. For a residue reduced to one register, home-order or load-shape choice, first explain the choice from the allocator facts; only when that fails run `python tools/permuter.py DRAFT.c --function SYMBOL --time-limit N` (randomised semantics-preserving source mutations under the assigned profile, scored against the original; docs/permuter.md) as a last resort. Admit its exact winners with the provenance it reports (NATURAL or STEERED). Declarations (extern types, qualifiers, far/near, prototypes, struct shapes) are hypotheses too: `python tools/typedb.py check DRAFT.c` lists where a draft disagrees with the forms admitted, proven sources actually use (plus machine evidence for undeclared names), and `resync DRAFT.c -o OUT.c` rewrites only file-scope declarations (docs/typedb.md). A backlog-wide resync alone rarely finishes a function (0 of 173 became exact), so treat it as one axis to test, not an answer.

The supervisor layer is documented in [docs/orchestration.md](docs/orchestration.md):
- `sweep.py` re-evaluates every preserved draft after a shared change, and exact candidates still go through the fresh `promote.py` gate;
- `triage.py --open` gives lanes and value per agent-hour;
- `fleet_plan.py` gives small lane-based assignments;
- `permuter_queue.py` runs background permuter searches;
- `unit_owner.py` gives one owner per historical object for canonical unit composition. Set `SIMANTW_WORKER=NAME`; `compose --persist` and `promote.py --unit` refuse an object another worker owns.

Workers own their hypotheses, scratch directory and batch sizes. Parking is evidence-gated assignment metadata: `python tools/parking.py candidates` proposes an open function only when its two latest readable search sessions both fail to exceed the stored frontier rank, or at least 10 notes were recorded after that frontier; a proposal also needs a readable first causal divergence. The frontier rank uses `residue_clusters.classify` for the earliest meaningful divergence row, then `drafts.frontier_rank` (strict/body status, row, aligned opcode count). `park` records the blocker class, precise residue, frontier draft/opcodes, notes and probes; `reopen` requires a new fact or tool and records why. Parking never blocks `search.py` or `promote.py`. Workers do not re-attack a parked function unless it was reopened or they bring a genuinely new mechanism-level hypothesis, which they record with `search.py --note` before starting. There are no attempt quotas. Prefer depth over breadth: choose individual experiments or useful batches, read actual compiler feedback and adapt. Progress includes strict matches, narrowed mismatches, distinguished explanations and useful compiler/context facts; repeated output may answer a deliberate question. Stop at a solution, a concrete missing dependency (record it with `search.py --note`), or when no useful next investigation remains. After about ten genuinely stagnant rounds, change the hypothesis family or do a meta-analysis rather than guessing. Respect explicit user budgets and cancellation. Old blocker labels remain hints, not verdicts.

Searches run concurrently. Canonical publication is serialized by `promote.py`'s lock and journal and needs no further permission after strict acceptance; after an interruption use `promote.py --recover`. A body-exact candidate that fails only on private selector/data placement is admitted through the unit-assembly lane (`tools/tu_assembly.py compose OBJECT --add SYMBOL=FILE.c`, then `promote.py --unit`), described in docs/factory.md and docs/build-topology.md.

The baseline is the single command line above (catalogue profile `unit-zi`). The fragment profiles (`baseline`, `og`, `ogi`, `unit`) remain in the catalogue only as recorded controls. Historical patch identity is not a generic recovery blocker.

Never patch candidate object bytes or treat copied machine-code blobs as recovered C. Exact proof includes the complete target extent, ordinary bytes, semantic fixups and all private contributions. A semantic match, CFG estimate, diagnostic rank or scaffold stub earns no recovery credit. NE relocation chains are loader metadata, not source constants or real branch targets. Do not invent names the packet already provides, and do not use asm, pragmas, includes or absolute-address casts to force bytes. The one exception is an original that itself used MSC 7.00 inline `_asm`: a hand-written idiom the compiler never generates (e.g. a dead `mov dx, 0`) inside a compiler-generated frame. Such a function is admitted only after the supervisor records it in `layout/inline-asm-review.json` with that signature instruction and evidence; `_emit`/data directives are never admissible. Workers propose these with `search.py --note`, they do not edit the review.

The goal is converging on exact binary matches, not a cosmetically plausible C version. Binary certainty and source-provenance certainty are separate: an exact binary match is exact even when the historical spelling is unknowable. Every admission carries one of two source provenance classes, and both count as binary matched:
- `EXACT_NATURAL` (the default): natural source, strongly supported as a plausible reconstruction.
- `EXACT_STEERED` (`promote.py ... --steered "TEXT"`): one or more C constructs exist mainly to steer MSC 7.00's optimisation or allocation decisions. Examples are a dead compile-time guard, a redundant alias, a harmless temporary, an alternate equivalent CFG form, or a construct that optimises away completely.

A steering construct must have no runtime effect, and TEXT must name every such construct and the decision it steers. The strict gates are unchanged: exact bytes, relocations, private contributions and layout; no regressions; `HYBRID_EXACT`. The ban on asm, pragmas, includes and absolute-address casts to force bytes stays. First test the natural causes that known MSC 7.00 rules suggest (docs/msc7-codegen.md). Once the residue is a single optimiser or allocation choice, plausible natural variants are exhausted and nothing distinguishes the historical spelling, admit a code-free steering form as EXACT_STEERED rather than searching without bound. A later natural source for the same symbol replaces the steered record.

Never hand-edit `src/recovery.json`, the draft ledger, promotion proofs, fixtures, toolchain locks or recorded hashes. Infrastructure work may change tools but must keep fail-closed proof checks, add focused tests, and pass `python tools/validate.py`. Structural LINK/RC experiments are separate from a functional reconstructed executable. Keep generated detail under ignored `build/`; the pre-simplification workflow tree is preserved in git tag `checkpoint/pre-simplification-20260925`.
