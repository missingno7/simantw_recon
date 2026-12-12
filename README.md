# Win16 SimAnt (SIMANTW.EXE) matching reconstruction

This repository rebuilds the Windows 3.1 release of Maxis SimAnt, `SIMANTW.EXE`, from readable C and assembly with the original Microsoft toolchain. The rebuilt file is identical to the original: 516,096 bytes, SHA-256 `538fed3f0fd60a6528a5e5b20990361ac4d274c58266a81e71c24f751612589d`.

The original executable and the Microsoft tools are not in the repository. You supply them locally (see [Setup](#setup)).

## State

| | |
|---|---|
| Game functions rebuilt as C | 1,137 of 1,137 |
| Runtime library members identified and rebuilt | 104 |
| Bytes not produced from source | 0 |
| Natural build (LINK + RC from admitted objects) equals the original | yes |

The current figures are generated into [docs/progress.json](docs/progress.json) and [docs/image.json](docs/image.json).

## What "byte-exact" covers, and what it does not

Two independent proofs are kept:

- **Natural build.** `python tools/whole_link.py` compiles and assembles the sources, links them with LINK 5.30, binds resources with RC 3.10 and compares the whole file with the original. Any differing byte fails.
- **Hybrid image.** `python tools/image.py` places every admitted object into the original layout and checks each byte, fixup and private contribution per object. It must report `HYBRID_EXACT`.

The binary is proven. The historical source text is not, and these parts are reconstructions that reproduce the bytes without evidence for the original spelling:

- **Steered sources.** Some functions contain a construct that has no runtime effect and exists to steer a compiler decision. Each is recorded as `EXACT_STEERED` with the construct and the decision it steers, in `evidence/recovery/provenance.json`. The heaviest case is `_SaveGame`, where nine no-effect comparisons keep one register copy alive.
- **Source line layout.** With `/Zi` the compiler cuts object records by source line records, and the cuts decide the order of relocation chains in the executable. Fourteen units carry a line layout chosen to reproduce those cuts.
- **Data ownership.** Four uninitialised data reservations (36 bytes, no file bytes) cannot be attributed to a unit, and most communal variables are grouped into contributor files that reproduce addresses rather than the original file layout.
- **Toolchain.** The tools and flags below reproduce the file. That they are the ones Maxis used is supported by the result, not documented.

## Toolchain that reproduces the file

- **Microsoft C/C++ 7.00** for the game code, one command line for every unit: `/AL /G2 /Gs /Oegilwz /Ob2 /GA /Zi /NT<segment>`.
- **Microsoft C 6.00A** for one module, the LZSS packer: `/AL /Gs /Oegs /Zi`.
- **MASM** for the graphics and decompression modules, which are assembly in the original.
- **LINK 5.30** and **RC 3.10** (Windows 3.1 SDK), with the response file, module definition file and resource script in `src/whole/` and `src/rc31/`.

## Repository layout

| Path | Contents |
|---|---|
| `src/recovered/` | Admitted C and assembly sources, one file per proven unit |
| `src/whole/` | Sources and link inputs of the natural build (`GAME.RSP`, `GAME.DEF`) |
| `src/recovery.json` | The ledger of admitted units. Written by tools only |
| `layout/` | Compiler profiles, the natural-build recipe (`whole-link.json`, `whole-sources.json`), ownership and review records |
| `evidence/` | Proof receipts, unit evidence, attempt history and negative results |
| `tools/`, `tests/` | The proof and build tools and their tests |
| `docs/` | Method, compiler findings and reference documents |
| `assets/`, `toolchain/`, `build/` | Local only, ignored: the original file, the acquired tools, generated output |

## Setup

1. Put the original `SIMANTW.EXE` in `assets/`.
2. Provision the toolchain into `toolchain/`:

```powershell
python tools/setup_toolchain.py
```

3. Check everything:

```powershell
python tools/validate.py
```

`validate.py` runs the tests, verifies every admitted unit, rebuilds the hybrid image and replays the natural build.

To build the executable alone, build the admitted objects and then link:

```powershell
python tools/build.py objects
```

```powershell
python tools/whole_link.py
```

The result is `build/whole/SIMANTW.EXE`, with the comparison in `build/whole/residuals.json`.

## Reading the code

- `python tools/context.py SYMBOL` shows a function's original disassembly with resolved imports, calls and evidence.
- `python tools/xver.py show SYMBOL` shows the matching function in the DOS reconstruction, where one exists.

## Documents

- [AGENTS.md](AGENTS.md): working rules for people and agents changing this repository.
- [HANDOFF.md](HANDOFF.md): current state and open items.
- [docs/factory.md](docs/factory.md): the proof workflow and its gates.
- [docs/msc7-codegen.md](docs/msc7-codegen.md): what was learned about MSC 7.00 code generation, as a fact register with reproducers.
- [docs/build-topology.md](docs/build-topology.md): objects, segments and link order.
- [docs/toolchain-fingerprint.md](docs/toolchain-fingerprint.md): how the toolchain was identified.
- [docs/portable-windows-reference.md](docs/portable-windows-reference.md): how the game hosts its window and object model on Windows 3.1, written as a reference for a portable port.

## Related

The DOS release is reconstructed in a sibling project (github `missingno7/simant_recon`, Microsoft C 6.00A). Most shared game code was ported from its sources and then fitted to the Win16 bytes.
