# Win16 SimAnt toolchain fingerprint

## Reproducing configuration

The whole build reproduces the locked SIMANTW.EXE byte for byte. The
[tool lock](../layout/toolchain.json) identifies the binaries and runners.
The [source manifest](../layout/whole-sources.json) records the source stems,
segments, profiles and expected objects. The [whole-build admission](../evidence/recovery/whole/build.json)
records the replay result.

| Input | Reproducing tool and settings |
| --- | --- |
| Game C | Microsoft C/C++ 7.00, profile `unit-zi`, `/AL /G2 /Gs /Oegilwz /Ob2 /GA /Zi /NT<segment>`. |
| Pack | Microsoft C 6.00A, `/AL /Gs /NT SIMTWO_MODULE /Oegs /Zi`. [Pinned recipe](../layout/pack6.json) |
| Game assembly | Module-specific MASM recipes. The whole build uses MASM 6.00 for GlyphBlit and Unpack, and MASM 5.00 for Tree. [Object and ASM topology](build-topology.md#allocator-wrappers-pack-and-assembly) |
| Runtime and stub | Complete Windows SDK library members and the SDK 3.0 WINSTUB.EXE. The profiler member comes from the SDK 3.1 LIBW.LIB. [Runtime ledger](../layout/runtime-ownership.json) |
| Link | Microsoft Segmented Executable Linker 5.30, with tracked [response](../src/whole/GAME.RSP) and [DEF](../src/whole/GAME.DEF). |
| Resource compile and bind | Microsoft RC 3.10 with SDK 3.00 RCPP. Compile SIMANT.RC with `/r`, then bind the RES with `/t /30`. [Resource source](../src/rc31/SIMANT.RC) |

DOSBox-X supplies a Windows 3.1 environment for the MSC 7.00 C13216,
C23216 and C33216 passes through CL. CAPCL.COM captures the driver's
diagnostics. The locked MS-DOS Player runs the LINK and Pack steps.
The resource step uses DOSBox-X. These are replay hosts.
[Clean-checkout replay](../HANDOFF.md#reproduce-from-a-clean-checkout)

The old `baseline` profile, `/AL /G2 /Gs /Oelw /NT<segment>`, and
other fragment profiles still identify the conditions of their receipts.
[Profile catalog](../layout/compiler-profiles.json)

## Historical evidence

**Confirmed from the original file.** The NE header records LINK 5.30 and
Windows 3.0 as the target environment. The file records its physical segment
flags, sector alignment, startup addresses, imports and exports. The
original SYM stores a 3.10 format trailer. The producing MAPSYM executable
and its version remain undetermined. [Fixture identities](../layout/fixtures.json)

**Strongly supported by tool contrasts.** The locked 7.00 code-generation
passes fit the main game C. In the signed-division controls GPicSize and
GImgSize, the original uses `CWD; AND DX,7; ADD AX,DX; SAR AX,3`. The
tested speed-oriented 6.00A configuration used XOR/SUB around its shift.
The two compilers also differed on immediate shift-by-eight and in
RallocFreed's return selection. This excludes the tested uniform 6.00A
configurations for those sources. Pack supplies separate evidence for
6.00A-style code and debug record ordering.
[Compiler generation controls](../evidence/experiments/compiler-generation/results.json)

**ABI and floating point.** Near and far returns coexist. Four-byte pointers
and the far-array selector pools support the large-model configuration used
in the recipe. A pointer width alone leaves explicit far declarations under
other memory models possible. WindowsMemCpy adds the imported `__AHINCR`
on offset wrap, evidence for huge-pointer arithmetic. Same-segment far calls
can become `NOP; PUSH CS; CALL near` with LINK's far-call translation.
The original imports WIN87EM. The additive NE fixups on the FWAIT/x87 loads
and stores in AdjustWndMinMax support /FPi-style inline emulation.
[Code-generation and LINK evidence](msc7-codegen.md)

**Runtime identity.** Complete member comparisons include initialized data
and fixups as well as code. Startup and initialization discriminate among
tested libraries. For example, the large-model Windows 3.0 and 3.1 startup
members have different lengths while their rand members agree. A matched
member can occur in more than one library distribution.
[Runtime ledger](../layout/runtime-ownership.json)

**Assembler evidence.** Multiple pinned MASM versions reproduce exchange.
The Tree module distinguishes the tested builds by their treatment of a
direct-memory LEA. [Version controls](../evidence/experiments/assembler/identification.json) ·
[Tree control](../evidence/experiments/assembler/lzss-tree-masm5x.json)

The exact historical driver and pass executable hashes, RC and assembler
versions, original build host, makefile switch spelling, and source spelling
remain underdetermined. The pinned compilers and flags describe a configuration
that produces the complete original file.
