# SimAnt Win16 handoff

## State on 2026-12-13

The admitted whole build reproduces SIMANTW.EXE byte for byte. The file is
516,096 bytes and its SHA-256 is
`538fed3f0fd60a6528a5e5b20990361ac4d274c58266a81e71c24f751612589d`.
All 1,137 game functions and 104 runtime members are accounted for. The
phase is `WHOLE_EXECUTABLE_EXACT`, `whole_executable_build` is true, and
file-byte debt is zero. [Progress](docs/progress.json) ·
[Image ledger summary](docs/image.json) · [Whole-build admission](evidence/recovery/whole/build.json)

## Reproduce from a clean checkout

Use Windows and Python 3.11 or later. The diagnostic and test tools also
use Capstone, Unicorn and pycparser. Supply the original files in
`assets/` with the names and hashes in the [fixture lock](layout/fixtures.json).
The whole-build comparison uses SIMANTW.EXE and SIMANTW.SYM. Supply a local
`toolchain/` tree matching the [toolchain lock](layout/toolchain.json).
The setup command verifies an existing tree. Its `--from DIRECTORY` option
installs an already acquired matching tree.

Run these commands from the repository root.

```powershell
python tools/setup_toolchain.py
python tools/build.py objects
python tools/whole_link.py
Get-FileHash -Algorithm SHA256 build/whole/SIMANTW.EXE
```

The object build creates `build/recovered/manifest.json`. The whole link
compiles the source overrides, links the verified object set with LINK 5.30,
binds resources with RC 3.10, and compares the new file with the locked
original before writing `build/whole/SIMANTW.EXE`.

## Open source provenance

- **_SaveGame.** Its `EXACT_STEERED` drive-letter expression keeps a
  branch reference alive until C3's last register walk. Local cleanup erases
  the extra comparisons and branches. The original C spelling remains
  unknown. [M87 source](src/whole/M87.c) · [C3 findings](docs/msc7-codegen.md#4-control-flow)
- **Source-line layout.** Fourteen objects retain deliberate line or label
  choices to reproduce /Zi LEDATA cuts and the resulting NE chain order.
  The choices preserve runtime code. The original source layout remains
  undetermined. [Source manifest](layout/whole-sources.json)
- **BSS reservations.** Four ranges total 36 bytes of uninitialized storage.
  Incompatible source owners produced the same bound executable.
  [Allocation evidence](docs/build-topology.md#static-storage-and-communal-contributors)
- **Communal variables.** The reproduced allocation is fixed by the recipe.
  The historical division of declarations among translation units and
  headers remains open. [Communal contributor evidence](docs/build-topology.md#static-storage-and-communal-contributors)

## Knowledge and recipes

- Build steps and proof boundaries are in the [factory guide](docs/factory.md).
- Object slots, segments, libraries and source exceptions are in the
  [build topology](docs/build-topology.md). The [link manifest](layout/whole-link.json)
  and [source manifest](layout/whole-sources.json) are the executable recipes.
- Compiler and linker observations are in the [code-generation register](docs/msc7-codegen.md)
  and [toolchain fingerprint](docs/toolchain-fingerprint.md).
- The [portable Windows reference](docs/portable-windows-reference.md) records
  the Windows host contract for a future SDL3 port.
