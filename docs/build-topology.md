# Build topology of SIMANTW.EXE

## Object list and link order

[GAME.RSP](../src/whole/GAME.RSP) is the complete, ordered object list.
The [link manifest](../layout/whole-link.json) binds its 299 slots to 209
admitted object hashes and 90 source recipes. The
[source manifest](../layout/whole-sources.json) supplies source paths,
compiler profiles, DOS file stems, and segment names for the replacements.
The [build receipt](../evidence/recovery/whole/build.json) records every
linked object identity and the ownership it supersedes. The slot labels
are names used by this reconstruction.

The response starts with the communal contributors, then interleaves game,
data, and runtime slots. LINK consumes the objects in response order.
[GAME.DEF](../src/whole/GAME.DEF) orders the logical segments. Contributions
to one logical segment follow object order within that segment. LINK packs
adjacent compatible segments with `/PACKCODE` and `/PACKDATA`. Physical
address order can therefore differ from object visitation order. Both affect
the result, including relocation order and allocation of communal symbols.

The response specifies `/NOD /MAP /PACKCODE /PACKDATA /ALIGN:512 /NOI
/FARCALLTRANSLATION /INFORMATION /NOPACKFUNCTIONS`. It searches the Windows
3.0 SDK libraries below in this order. The object list already includes the
admitted runtime members. The [runtime ledger](../layout/runtime-ownership.json)
identifies each member and its source library.

| Response name | SDK library |
| --- | --- |
| CRT.LIB | CLIB/LLIBCW.LIB |
| FP.LIB | CLIB/LLIBFPW.LIB |
| HELP.LIB | CLIB/LIBH.LIB |
| WIN.LIB | WLIB/LIBW.LIB |

Slot `M91.OBJ` is the separately admitted `profc.asm` profiler member
from the Windows 3.1 SDK LIBW.LIB. The DEF specifies the Windows 3.0 SDK
WINSTUB.EXE. The [RC 3.10 script](../src/rc31/SIMANT.RC) supplies the
resource order and identities after LINK.

## Physical and logical segments

The physical names come from SIMANTW.SYM. The logical names below are
the ones used by the reproducing DEF.

| NE segment | SYM name | Recipe layout |
| --- | --- | --- |
| 1 | SIMANT_MODULE | SIMANT_MODULE |
| 2 | GR_MODULE | GR_MODULE, ALLOC, BALLOON, FONT, PRINT and MEDIA |
| 3 | ANTEDIT_MODULE | ANTEDIT_MODULE and FILES |
| 4 | _TEXT | _TEXT, MAP_TEXT, INFOSEG, PLOT_TEXT and UTILITY |
| 5 | SIMONE_MODULE | SIMONE_MODULE |
| 6 | SIMANT1_MODULE | SIMANT1_MODULE |
| 7 | SIMTWO_MODULE | SIMTWO_MODULE |
| 8 | SIMANT_DATA_GROUP | Packed far data, including SIMANT_MAIN_GROUP |
| 9 | PACK | Packed far data headed by PACK |
| 10 | DGROUP | Near initialized data, CONST, BSS and communal allocations |

The original SYM exposes physical segments and public addresses. Shared
private selector words and initialized data also constrained source grouping.
For example, the A/B/R/Y simulation runs in segment 6 fell into distinct
same-object groups in the selector-pool analysis. A foreign object's slot
between private contributions constrained their relative order. Some
stretches had no selector or private-data evidence. The earlier candidate
ranges and their controls survive in the [topology evidence](../evidence/topology/build-topology.json).
The whole-build recipe establishes a sufficient grouping and order. The
exact historical filenames, object packaging, and all original unit boundaries
remain underdetermined.

## Allocator wrappers, Pack and assembly

- **M61.OBJ.** One ALLOC unit contains the memory wrappers followed by the
  allocator. The store in `mem_Debugging` lands on the private debug word
  at DGROUP:0864, inside the allocator's initialized data. When the wrapper
  objects were placed after MEDIA in the response while their code preceded
  MEDIA in the physical segment, KERNEL relocation heads differed. The
  unified unit goes before MEDIA in the response and packs after GR_MODULE.
  [Allocator source](../src/whole/M61.c)
- **M243.OBJ.** Pack is compiled as C by MSC 6.00A with
  `/AL /Gs /NT SIMTWO_MODULE /Oegs /Zi`. Plain, /Zd, and /Zi controls
  emitted identical CODE. /Zi supplied the CodeView-driven record cuts and
  FIXUPP order needed for the original relocation chains. The first
  comparison in Encode reads its uninitialized previous-byte local in the
  original instructions. The matching C retains that indeterminate read.
  [Pack source](../src/whole/Pack.c) · [Compiler pin and controls](../layout/pack6.json)
- **MASM.** The graphics and utility inputs include M176 (ColorMap), M182
  (Scroll), M194 (BalloonMasks), M197 (Lines), M198 (Swap), M211 (NetBios),
  M249 (CopyMaskBitmap2), M170 (MonoMap), and M265 (PixelHelpers). M247
  assembles GlyphBlit with its width and stride storage and supersedes the
  separate M349 and M350 data slots. M244 (Unpack) uses MASM 6.00 and M245
  (Tree) uses MASM 5.00. The Tree control distinguishes MASM 6.00's direct
  memory LEA rewrite. [GlyphBlit source](../src/whole/GlyphBlit.asm) ·
  [Tree version control](../evidence/experiments/assembler/lzss-tree-masm5x.json)

## Static storage and communal contributors

The receipt records 434 communal names with their reproducing owners and
addresses. The recipe preserves the data contributor split and the order
of declarations within its units. The prefix includes Mcommon, Mheap and
the numbered data units. The runtime contributes `__iob` and `__iob2`
from M344 and repeats PLOCALHEAP in the heap members M97 and M121.
Consolidating the game declarations into one header moved allocations in
both tested orders. The exact build assigns the supported declarations to
M6, M7, M213, M232 and M233 and retains the remaining reproducing contributor
split. The original owner of each historical declaration requires evidence
such as source headers, original objects or a cross-reference map.
[Whole-build allocation receipt](../evidence/recovery/whole/build.json)

The four unattributed DGROUP BSS reservations are `CAB0..CAB4`,
`CABC..CACA`, `CB66..CB6C` and `CBF4..CC00`, with exclusive ends.
They total 36 bytes. Trials attaching the same reservations to different
neighbouring units produced identical bound files. By contrast,
`_NbPostListen` directly references the NCB at `CB72`, so M199 owns
that allocation with the adjacent receive NCB.
[M199 source](../src/whole/M199.c) · [Allocation receipt](../evidence/recovery/whole/build.json)
