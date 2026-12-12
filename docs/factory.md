# Build and verification workflow

The admitted recipe reproduces the original SIMANTW.EXE byte for byte.
[HANDOFF.md](../HANDOFF.md) gives the clean-checkout commands and the open
source provenance questions.

## Rebuild and replay

```powershell
python tools/build.py objects
python tools/whole_link.py
```

The first command compiles or assembles admitted source and extracts complete
members from the pinned SDK libraries. It writes the object manifest under
`build/recovered/`. The whole-link command verifies that bank against the
locked EXE and SYM, then builds the source overrides with their recorded
compiler profiles, DOS file stems and segment names. It stages the objects
and libraries in [response order](../src/whole/GAME.RSP), runs LINK 5.30,
and runs RC 3.10 to bind the resources into the linked NE file.

The gate compares the bound file directly with the locked oracle. That
comparison covers ordinary code and data, physical relocation records and
chain words, headers, resources and padding. It also checks the MAP against
the original symbols, validates initialized contributions and fixups, checks
static and communal allocation, and requires exactly one successor for every
previously admitted target. Object and dependency identities must agree
with the [tracked admission](../evidence/recovery/whole/build.json).
A passing replay writes `build/whole/SIMANTW.EXE`. On a file mismatch,
`build/whole/residuals.json` locates differences by file offset.

`python tools/whole_link.py --inventory` reports the admitted recipe and
open proof items without running LINK. `--verify-only` and `--admit` are
the pre-admission paths. The finished checkout uses the default replay.
The [validation script](../tools/validate.py) runs the tests, independently
verifies admitted objects, replays the whole build and checks the hybrid image.

## Whole-unit recovery and admission

Recovery finished by bringing over complete translation units from the DOS
reconstruction where a confirmed or high-confidence pair existed. The DOS
unit supplied the source shape and function order. Win16 declarations and
the original instructions determined changes to that unit. Windows-only
code came from the Win16 binary. The DOS tree was a read-only reference
during recovery and is unnecessary for the final build.

- Use `python tools/xver.py show SYMBOL` for DOS correspondence and
  `python tools/context.py SYMBOL` for Win16 disassembly, extents and bindings.
  For repeated mismatches, check flags, declarations, storage and unit context
  before changing individual bodies. See the [code-generation register](msc7-codegen.md).
- Check a complete source file with
  `python tools/unit_check.py UNIT.c --segment SEGMENT --profile unit-zi --real`.
  The full-member verdict covers public placement, ordinary bytes, semantic
  fixups and private contributions. The per-public table helps diagnose a
  failure. This command publishes no admission.
- The supervisor stages a checked unit with
  `python tools/integrate.py UNIT.c --component COMPONENT --profile unit-zi --reason TEXT`.
  It records the profile and evidence and checks that every previously proved
  byte survives. The supervisor uses `--publish` to apply the transaction.
  [The integration queue](../tools/integrate_queue.py) serializes queued units.
- [The /Zi migration tool](../tools/zi_batch.py) checked that upgraded objects
  retained member proof, including loadable contributions and semantic
  fixups. [The profile catalog](../layout/compiler-profiles.json) preserves
  the older profiles required to interpret fragment receipts. The whole build
  uses the [reproducing toolchain](toolchain-fingerprint.md).

Byte identity and source provenance are separate claims. `EXACT_NATURAL`
records a plausible source reconstruction. `EXACT_STEERED` records a
construct that changes a compiler decision and has no runtime effect. The
same strict checks apply to both. The source overrides disclose steering in
[their manifest](../layout/whole-sources.json). Authored MASM modules are
assembled as source. Candidate objects enter the gate as emitted.

## Hybrid image proof

`python tools/image.py --debt` checks the image ledger. The hybrid check
accounts for file bytes at their original offsets using independently
validated object, runtime, resource, and LINK evidence. During recovery it
carried explicitly labelled oracle bytes for unresolved ranges. Its
`HYBRID_EXACT` verdict reports image equality under that accounting model.
The installed recipe retains the independent projection check, then reads
and rechecks the whole-build output to credit remaining file ranges and
physical chain words. Run the whole link before checking the finished ledger.
The [current ledger summary](image.json) reports zero debt and zero ownership
conflicts.

The [fragment orchestration notes](orchestration.md) preserve the earlier
context, search, promotion, parking and fleet workflow.
