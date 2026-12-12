# Red nest | SIMANT1_MODULE, simant1:5344

## PROVEN

MSC C/C++ 7.00 compiled the complete generated red_nest.c to a strict
STRONGLY_SUPPORTED_MEMBER. The name reflects inferred private placements.
All 28 public offsets, body extents, padding, literals, relocation targets and
private contributions pass. There are 43 validated LINK translations and zero
issues, scaffolds or helper stand-ins. This is a member proof only. No
promotion or whole-image validation was run.

The DOS root:0F3F unit and the Win16 public sequence agree in name and order.
The correspondence file has 26 CONFIRMED entries, MEDIUM for GetOutR and LOW
for DoDigInR. MAPSYM independently supplies every Win16 name. The whole-object
match covers even those two weaker pairs. The broad range in
docs/build-topology-units.md includes several objects. The selector split in
docs/build-topology.md and the public boundaries isolate this one between
GetOutB and DoAntMoveY. The 28 functions run from DoAntSimR through GetOutR.

| Contribution | Half-open NE range | Bytes | Equal literals | Equal fixups |
|---|---|---:|---:|---:|
| SIMANT1_MODULE | 0006:5344..75F4 | 8,880 | 6,790 | 874 |
| _DATA, nestFightMode | 000A:22E6..22F6 | 16 | 16 | 0 |
| CONST, 21 selector words | 000A:C382..C3AC | 42 | 0 | 21 |
| Total | | 8,938 | 6,806 | 895 |

The original CFG extents sum to 8,870 bytes. The code contribution includes
10 more bytes of alignment. All 19 admitted functions (2,955 bytes) and all
nine open functions (5,915 bytes) pass within the same object. The three
prior sources cover 17 functions in DoAntSimR_17_reviewed, KillTailR in its
own scaffold and StealFoodR alone. Supersede all three together.

### Reproduce from the Win16 root

Run `python -B build/workers/p-rednest/reproduce.py`. The script regenerates
the LF ASCII file from the read-only DOS checkout, checks its SHA-256, verifies
the toolchain lock and builds each setting once in one private Windows 3.1
session under DOSBox-X. It uses INPUT.C, OUTPUT.OBJ, TMP and TEMP on W:\.
It reaps the process, deletes the scratch drives and compares raw objects to
independent in-memory C13216/C23216/C33216 compiles. All passes return zero
and every pair agrees byte for byte. It applies omf.parse and
library_match.compare_member to the real objects against the original EXE,
SYM and SDK imports. No cached objects or object edits are used.

Profile for all 28 symbols is /AL /G2 /Gs /Oeglw /NTSIMANT1_MODULE.

| Extra switch | OMF bytes | Code bytes | Aligned opcodes | Member |
|---|---:|---:|---:|---|
| none | 10,830 | 6,352 | 2,095 / 3,155 | RULED_OUT_MEMBER |
| /Ob1 | 10,830 | 6,352 | 2,095 / 3,155 | RULED_OUT_MEMBER |
| /Ob2 | 14,163 | 8,880 | 3,155 / 3,155 | STRONGLY_SUPPORTED_MEMBER |

SHA-256 for both compiler paths

- Profile and /Ob1  9717768931d8277cb39089b9beac8c2ad7022b2663a2e62ace6a4f5ca597f657
- /Ob2  4c06577ed757fab36cdccded311a1c7b1de7531fb236b2ee2a3d8fdbe2ed35f8
- Generated C  9fa633479386d24f3162d62fa49f3b55ec88d3bee905d4588566a510de230c70

RESULTS.json records the oracle and toolchain identities, logs, per-public prior
status, original addresses, unpadded sizes, padded spans and codegen_diff
diagnostics. Candidate offsets are relative to the OMF segment. A rejected
layout prevents binding the whole member, so first_difference may report an
unresolved address. first_shape_difference filters to instruction shapes.
Only a passing member with equal known extents receives exact=true.

## STRONG

### Inlining map

The map follows the ordinary source calls, the original call sites and the
strict /Ob2 build. Every helper also has an out-of-line definition.

- DoNestAntR expands DoRandR, DoRestR, DoDrownR, KillTailR and RaidOutR.
  The DoRandR and DoRestR copies include CheckNestFightR. SimEggR remains
  a call at +0260 hex after LINK translation.
- RaidInR and StayInR expand StealFoodR.
- DoRestR and DoRandR expand CheckNestFightR.
- DoNestFightR expands MakeNewTailR.
- SimQueenR expands LostTailR, LostHeadR and DecEatR. QueenMoveR stays a call.
- DoNestingR expands TryEatFoodR.
- DoFoodInR expands DropFoodR, EatFoodR and CheckNestFightR.
- DoDigInR and DoDigOutR expand CheckNestFightR and TryEatFoodR.

The four admitted callers RaidInR, StayInR, DoRestR and DoRandR all regain
their correct lengths under /Ob2. DoDrownR and TryMoveDirR illustrate why
the size column alone cannot establish identity.

### Complete delta from DOS

1. Replace the DOS introduction and includes with a unit comment and the
   referenced definitions from audio_ids.h, strings_ids.h and ant_ids.h.
   Remove DOS-specific comments about switch experiments and a constant-left
   comparison. Retain the comparison itself and normalize excess blank lines.
2. Keep the 28 definitions and forward declarations far, as indicated by RETF.
   Keep external services far except GetWinner and RandTurn, which receive
   ordinary near calls. Retain function order, array dimensions and the
   private 16-byte mode table.
3. Declare MapR, LifeB, LifeR, RpopT, HealthR, CastePopR, MePlane and MeColor
   near in DGROUP. Place RlistX/Y/M/T/S and ExitMapR under
   __based(__segname("SIMANT_DATA_GROUP")). Their selector is shared at
   C386. HoleMapR stays far and uses C3AA. Leave the other distances alone.
4. Replace SillySoundsOptionStorage with far int OptionStates[] and use
   OptionStates[5] in DoRestR, DoNestFightR, SimEggR and SimQueenR.
5. Declare CastePopR immediately before RpopT, matching the admitted unit.
   This restores the order of the two operands in six generated copies of
   the population sum without changing either C expression.
6. In DoNestAntR group the DoDigOutR arms into modes 2/5/6/7/11/12 and
   15/16. All eight dispatch entries reach the same block at +04BE hex.
7. In DoRestR compute int caste before calling GetNewMode(caste, type).
   The separate value reproduces the byte load and DI/SI argument pair in
   both the function and its inline copy.
8. In DoDrownR compute int dir from the randomized low three bits before
   combining it with the type. This gives ENTER 4 and OR AX,CX at +005E
   and the direction store at +050F in DoNestAntR.
9. In SimEggR name the low nibble age and the randomized caste table index
   slot. Keep the random draw in the same expression as the strategy term.
   The 223-byte egg body stays separate.

## HYPOTHESIS

Only /Ob2 of the three settings reproduces this object. The historical
command line and the original source spellings remain unknown. The two
SimEggR intermediates appear to cross an inline eligibility threshold.
For conservative EXACT_STEERED review, disclose age and slot as keeping
SimEggR out of DoNestAntR, the two DoDigOutR case groups as selecting the
shared late block and stack argument, and CastePopR before RpopT as selecting
the addition order (MSC7-A11). The last order also has admitted-source
support. The caste and dir locals represent live values observed directly in
the target. No extra runtime operation, volatile, dummy code, pragma,
assembly, absolute-address cast or patch was introduced.

## NEGATIVE

The following /Ob2 controls use only c2_emu and the same member matcher.
RESULTS.json records raw hashes, padded span changes and failed fixup sites.

- With only the platform and declaration changes, DoNestAntR grows by 198
  bytes. With final dispatch and mode locals but either or both egg locals
  removed, it grows by 202 bytes as SimEggR expands. Explicitly separating
  the random draw or saving the new mode in exploratory variants also grew
  the standalone egg function by 2 or 4 bytes respectively.
- Restoring the DOS switch grouping shrinks DoNestAntR by two bytes. Splitting
  only the reproductive cases also loses two bytes at +04BE where PUSH DI
  replaces PUSH [BP+0A]. Combining all eight labels puts the shared arm too
  early. Restoring both DOS rest and drowning expressions loses two bytes
  in the dispatcher and changes the standalone instructions described above.
- Far ExitMapR adds ten bytes to DoDigOutR. The first unexpected address
  addition at +00C4 precedes a DS region in place of the shared ES selector.
- With DOS declaration order every public sits correctly but just 883 of
  895 fixups pass. TryEatFoodR +004D loads CastePopR[2] first instead of
  RpopT. Both offsets swap there and in EatFoodR, DoNestingR, DoFoodInR,
  DoDigInR and DoDigOutR. This is a whole-unit example of MSC7-A11.

### Tool friction and integration

The current catalogue rejects the /Ob2 combination in check_source. The
pilot-style wrapper changes only the C1 inline level for emulation. Real CL
independently verifies the setting. The matcher reports divergence offsets
relative to the contribution, so the reproducer adds its NE base before
grouping them by public. No source blocker remains. The supervisor can
register the proven /Ob2 unit profile and run the fresh whole-unit gate
with all three prior sources superseded. No canonical files were changed.
