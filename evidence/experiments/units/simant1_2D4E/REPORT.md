# simant1:2D4E | Black nest simulation

## PROVEN

MSC C/C++ 7.00 reproduces the complete member from `simant1_2D4E.c` with
`/AL /G2 /Gs /Oeglw /NTSIMANT1_MODULE /Ob2`. The real DOSBox-X object and
the in-memory C13216/C23216/C33216 object are identical. The strict result
is `STRONGLY_SUPPORTED_MEMBER` with inferred private placement, zero issues,
zero stand-ins, zero scaffolds and 45 checked LINK translations.

| Contribution | NE range (end exclusive) | Bytes | Equal literals | Equal fixups |
|---|---|---:|---:|---:|
| SIMANT1_MODULE | 0006:2D4E .. 5344 | 9,718 | 7,492 | 924 |
| CONST | 000A:C34E .. C382 | 52 | 0 | 26 |
| Total | | 9,770 | 7,492 | 950 |

The only private contribution is the 26 selector words. No separate initialized
data or BSS is required. The DOS module maps one-to-one to SYM publics 32
through 61 (one-based) in segment 6, from `_DoAntSimB` to `_GetOutB` at 520A.
The next public is `_DoAntSimR`. The selector boundaries in docs/build-topology.md
separate black from surface and red simulation within the broader candidate
range in docs/build-topology-units.md. The cross-version inventory has 11 HIGH,
2 MEDIUM and 2 LOW entries in this range. All 30 names and their order agree
with the DOS definitions, including the 15 missing pair records.

The admission ledger at the time of this run lists 22 admitted bodies
(3,693 bytes) and eight open (6,015 bytes). The seven requested pairs account
for 5,805 bytes. The eighth is `_DoDrownB` (210 bytes) without a pair record.
The 9,708 body bytes and 10 padding bytes are covered. All 22 controls remain
exact in the full unit. No member blocker remains. No publication or image
validation was performed.

### Reproduce

From the Win16 root run `python -B build/workers/p-blacknest/reproduce.py`.
It runs the generator, checks the toolchain lock, compiles each setting once
in one private Windows 3.1 session, compares with c2_emu and scores the
real objects using omf.parse, library_match.compare_member and
codegen_diff.diagnose. The private volumes are removed on exit. The command
uses CAPCL with /c /FoOUTPUT.OBJ, the flags below, INPUT.C and TMP/TEMP at
the root of W. No compiler cache is involved.

| Extra over assigned og | OMF | Code | CONST | Public offsets equal | Aligned opcodes | Strict result |
|---|---:|---:|---:|---:|---:|---|
| none | 11,844 | 6,974 | 50 | 2 | 2,299/3,451 | RULED_OUT_MEMBER |
| /Ob1 | 11,844 | 6,974 | 50 | 2 | 2,299/3,451 | RULED_OUT_MEMBER |
| /Ob2 | 15,388 | 9,718 | 52 | 30 | 3,451/3,451 | STRONGLY_SUPPORTED_MEMBER |

SHA-256

- DOS source at this run (raw checkout) `319d5f2649646c28c99849dfb85a6c6dbedf80a057cae3f5576824e54c5fa8eb`
- Generated source (LF) `1447514f45afb5121e069eb554ebc7c5a0ea6fe60ca6a727d7ad281be700e5ff`
- Profile and /Ob1, real and emulated `15ddb27d22a73f599ca31582f45f9364b0547ce3e77497463f94a573c473e45e`
- /Ob2, real and emulated `80c2b0c4e4b826a9875bfcce883e70a54520def57a2e6cb75981723f0cf1934f`

RESULTS.json records original offsets, CFG sizes, spans to the next public,
prior status and source, and per-setting object-relative offsets, sizes,
member status, opcode alignment and first differences. On rejected layouts
the matcher cannot establish placements or normalize translated calls.
Those first differences can reflect unresolved addresses. Only a passing
complete member with matching known extents gives an exact function.

### Open functions at intake

| Offset | Symbol | Profile and /Ob1 bytes | Target and /Ob2 bytes | /Ob2 opcodes |
|---|---|---:|---:|---:|
| 2DAE | _DoNestAntB | 799 | 1909 | 686/686 |
| 37A4 | _DoDrownB | 210 | 210 | 71/71 |
| 3A54 | _DoNestFightB | 260 | 334 | 121/121 |
| 3DC2 | _SimQueenB | 472 | 666 | 221/221 |
| 44A8 | _DoNestingB | 603 | 797 | 257/257 |
| 492A | _DoFoodInB | 408 | 678 | 237/237 |
| 4BD0 | _DoDigInB | 508 | 735 | 252/252 |
| 4EB0 | _DoDigOutB | 453 | 686 | 232/232 |

## STRONG

### Inlining map

Comparison of DOS source calls with the strict object and target calls gives
these expansions. Every helper also has its own public body.

- DoNestAntB expands DoRandB, DoRecruitN, DoRestB, DoDrownB, KillTailB and
  RaidOutB. The first three also expand CheckNestFightB. Several switch
  paths share emitted code. DoNestFightB, RaidInB and SimEggB remain calls.
- RaidInB expands StealFoodB. DoNestFightB expands MakeNewTailB.
- SimQueenB expands LostTailB, LostHeadB and DecEatB. QueenMoveB stays a call.
- DoNestingB expands TryEatFoodB twice.
- DoFoodInB expands CheckNestFightB, DropFoodB and EatFoodB.
- DoDigInB and DoDigOutB each expand CheckNestFightB and TryEatFoodB.
- TryMoveDirB and GetOutB remain separate calls, including from each other.

### Complete delta from DOS

1. Replace the DOS build preamble and includes with the referenced defines
   from ant_ids.h and strings_ids.h. Drop the historical autosearch comment
   before DoNestingB. Keep function order, array bounds and game constants.
2. Keep all 30 functions far (RETF). Change GetWinner and RandTurn to near
   as required by the ordinary E8 calls. YellowFight stays far, with LINK's
   NOP, PUSH CS and near CALL sequence.
3. Declare the seven DGROUP symbols BpopT, CastePopB, HealthB, LifeB, MapB,
   MeColor and MePlane near. Use __based(__segname("SIMANT_DATA_GROUP"))
   for BlistX, BlistY, BlistT, BlistM, BlistS and ExitMapB. The five lists
   and ExitMapB share selector C352. HoleMapB retains its own selector C380.
4. In DoRestB, compute an int caste from type before GetNewMode. This restores
   DI for type and SI for caste at +00D9 and in DoNestAntB at +03B0.
5. In DoNestFightB, extract an int caste from BlistT in the black survivor
   arm before passing caste and the list byte to GetNewMode. This restores
   the shift before the argument pushes, SI and the reload at +0113.
6. In DoDrownB, compute int dir before OR with the masked attribute. The
   original has ENTER 4 and a word OR at +005E. Its expansion in DoNestAntB
   stores the direction at BP-2 at +0547.
7. Move the CastePopB extern directly before BpopT. Keep the two feeding
   additions in DOS operand order. This one change gives the original
   BpopT load followed by CastePopB[2] at all seven sites, consistent with
   MSC7-A11. All other declarations retain their relative order.

## HYPOTHESIS

The settings and locals reproduce the binary. Their historical spelling and
the original compiler command line cannot be established uniquely. The three
named intermediate values correspond to distinct computations evident in
the target. There are no artificial operations, dead guards or dummy variables.
For conservative EXACT_STEERED review, disclose the file-scope CastePopB
declaration preceding BpopT to steer the commutative load order in TryEatFoodB,
EatFoodB and their five expanded copies. This changes no game behavior.

## NEGATIVE

- Assigned og and /Ob1 yield identical objects. The first short body is
  DoNestAntB, moving RaidInB and every subsequent public.
- An initial /Ob2 probe declaring ExitMapB far used 54 CONST bytes and
  a separate selector at DoDigOutB +00CC where the target uses C352.
- Correct platform declarations alone under /Ob2 give 9,714 code bytes.
  Only DoNestAntB and DoNestFightB lose padded length (two bytes each).
  DoRestB and DoDrownB have the same lengths but the instruction differences
  described above. See the first emulated variant in RESULTS.json.
- With all three locals but DOS extern order, all public offsets agree.
  Only 936/950 fixups pass. Seven reversed pairs account for 28 divergent
  bytes, including DoNestingB +00A4 and +00A8. The two unresolved operands
  in each pair are counted as divergent bytes by the matcher. Moving the
  single declaration resolves all 14 fixups.

### Integration and tool friction

The assigned profile is asg-simant1-2d4e-og. The source passes the ordinary
source check there. The added /Ob2 fails catalog identification, recorded in
RESULTS.json. The reproducer adapts the pilot's local C1 inline switch wrapper
because c2_emu defaults to -Ob 1. The supervisor should register the proven
unit profile and verify this complete replacement for the four prior sources
together. No shared tool, admission record or DOS source was changed.
