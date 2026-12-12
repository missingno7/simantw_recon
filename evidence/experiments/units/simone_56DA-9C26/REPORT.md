# SIMONE_MODULE / life_tiles

## PROVEN - object comparison and boundaries

**Strict.** The final source restores the DOS assignment `dir = MeDir` in DropMyFood. With `/AL /G2 /Gs /Oeglwz /NTSIMONE_MODULE /Ob2`, the real MSC 7.00 object and emulation are byte-identical. The whole member is **STRONGLY_SUPPORTED_MEMBER**, 57/57 exact, no issues, stand-ins or scaffolds. The private CONST placement is constraint-derived. There are no unresolved functions in this unit. No publication or image build was attempted.

Run `python -B build/workers/p-lifetiles/reproduce.py` from the Win16 repository root. This regenerates life_tiles.c, checks the toolchain lock, builds the four in-memory controls below, confirms the winner with a single real CL invocation in a private DOSBox-X Windows 3.1 session, and compares raw OMF bytes before scoring the real build with omf.parse, library_match.compare_member and codegen_diff.diagnose. All pass codes were zero and CL reported no warnings. The verified object is life_tiles.obj. Use --emu-only to skip DOSBox and leave RESULTS.json intact. Add --matrix to recompute the controls on the previous source using the pass arguments in options.json.

* The DOS 10F7 module in src/simulation/life_tiles.c corresponds in order to the last 57 publics of segment 5, MAPSYM indices 112 through 168. See xver for _DoLifeExchange and the DOS pair inventory. The boundary follows _SGetDis (56BA), starts at _IsValidLocation (56DA), includes _IsValidB (9C26) and ends at the segment limit 9C4A, exclusive. All returns are far. The six publics before _IsClear3x3 belong here even though docs/build-topology-units.md groups them with _SGetDis. The first selector use is at _IsClear3x3. No extra or missing Windows bodies.
* The 17,776 code bytes comprise 17,746 bytes of bodies and 30 bytes of padding. At the run, 38 functions (4,275 body bytes) were admitted and 19 (13,471 bytes) were open. All 38 admitted functions remain exact and all 19 previously open functions pass within the strict member. The ledger remains unchanged.
* The only other contribution is 70 bytes of CONST in DGROUP at 000A:C478..C4BE exclusive, precisely the interval between the previous and following selector runs in docs/build-topology.md. All 35 selector words pass. No other private data, stubs, scaffolds or stand-ins. The matcher confirmed 105 LINK translations.

| Object contribution | Start | Length | Literal bytes equal | Fixups equal |
|---|---|---:|---:|---:|
| SIMONE_MODULE | 0005:56DA | 17,776 | 15,578 / 15,578 | 929 / 929 |
| CONST | 000A:C478 | 70 | 0 / 0 | 35 / 35 |
| Total | | 17,846 | 15,578 / 15,578 | 964 / 964 |

The source is one module in DOS order. The assigned simone:5AD2 profile is `/AL /G2 /Gs /Oeglw /NTSIMONE_MODULE`. It is applied to the entire DOS unit, including its selector-free prefix. CAPCL used /c /FoOUTPUT.OBJ and INPUT.C with TMP and TEMP at the private work drive root.

| Extra on final source | OMF bytes | Code bytes | Different padded spans | Aligned opcodes | Whole member |
|---|---:|---:|---:|---:|---|
| omitted | 15,130 | 9,110 | 33 | 2,795 / 7,078 | RULED_OUT_MEMBER |
| /Ob1 | 15,130 | 9,110 | 33 | 2,795 / 7,078 | RULED_OUT_MEMBER |
| /Ob2 | 24,537 | 17,774 | 1 | 6,757 / 7,077 | RULED_OUT_MEMBER |
| /Ob2 /Oz | 24,539 | 17,776 | 0 | 7,077 / 7,077 | STRONGLY_SUPPORTED_MEMBER |

Only Food and Egg differ in relative OMF bodies and fixups between the last two rows. A two-byte shift in Food prevents placement of the /Ob2 control and depresses the diagnostic opcode count. In the first delivery, the failed two-byte MeDir fixup remained in the matcher's literal comparison. Its successful resolution now accounts for the change in denominator from 15,580 to 15,578.

SHA-256

* DOS input `302643810de341c46b44d8c73f8e7c07a9fd0efa127ea791775598a511b062e8`
* Win16 C `bbc63b4cd5fc284c320cbb4a19d28204dcc011c43ba9a32d8cdb47e3d066b533`
* Profile and /Ob1 `eef81a1a2f2742aca01279069cc3a8c659e437590fd63d6c494d4f83a269f487`
* /Ob2 `475c34d6b5ea2a7d060d71b5f451fa06153b2a8a26e79ff66fe8eaaf0bb779f2`
* /Ob2 /Oz emulation and DOSBox-X independently `d17dce688f7881aaef4559cccac654b469d45c3e2d3cc9b1e955f1495471aac7`

RESULTS.json records each public's original offset, unpadded size, padded span, prior ledger status and all four settings. Candidate offsets are relative to the object. RANGE_AGREES means the same span and known size with no literal divergences or failed fixups in the matcher's contribution. UNPLACED means that the object lacks a consistent placement. The exact field requires a passing member. First differences and opcode counts are diagnostic, including unmatched relocations when placement failed.

## STRONG - compiler setting and inlining

Only /Ob2 with /Oz fits the complete layout. The profile controls alone change 16 admitted spans. The following direct source edges disappear in the /Ob2 callers and agree with the Win16 call inventory. This evidence supports a reproducing setting without establishing a unique historical command line.

| Caller | Inlined direct callees |
|---|---|
| IsValidLocation | IsValidA, IsValidB |
| IsClearTile | GetMap, GetLife, IsYellowAnt |
| SetLife | IsValidLocation, IsItDigable |
| IsThisFood | IsItNFood |
| IsItFoodAt | GetMap, IsItNFood |
| GetLife, GetMap, SetMap | IsValidLocation |
| ClearLife | IsValidLocation, GetLife |
| ClearMyLife | ClearLife |
| SetMyLife | IsValidLocation, SetQueenTail |
| MoveMyLife | SetMyLife |
| DoEditAndMapUpdateDraw | DoMapUpdateDraw (empty) |
| TargetAnt | EndTargetMode |
| StartLifeTransfer, ExchangeLives | EndLifeTransferMode |
| DoLifeExchange | GetLife, AddAntToList, SetMyLife, SetMyHealth, IsItYellow, IsYellowAnt, FindAntIndex |
| DropMyFood | IsValidLocation, GetLife, GetMap, IsThisFood, SetMap |
| DropPebble | IsItAHole, SetMap |
| DropMyRock | IsValidLocation, GetLife, GetMap, IsThisFood, IsThisPebble, IsItAHole |
| DropMyEgg | IsValidLocation, GetLife, GetMap, AddAntToList, SetMyLife |
| PickupMyRock | GetMap, IsThisPebble, SetMap |
| FindEggAt | GetLife, IsThisEgg, IsYellowAnt, FindAntIndex |
| FindLifeAt | GetLife, IsYellowAnt, FindAntIndex |
| EatMyFood | SetMyHealth |
| PickupMyFood | IsItFoodAt, GetMap, SetMap |
| PickupMyObject | PickupMyEgg |
| IsNotObstacle | GetMap, IsNotBarrier, IsThisPebble |
| IsItDigable | IsValidB, GetMap, IsThisGrass |
| IsItYellow | IsSamePlane, IsYellowAnt |
| IsLiftable | GetMap, IsThisFood, IsThisPebble, IsThisEgg |
| TryMyDropOrLift | DropMyObject, PickupMyObject |
| IsItAHole | GetMap |

Depth matters. The two IsItDigable copies in SetLife call GetMap. ClearMyLife retains two IsValidLocation calls inside GetLife. PickupMyFood retains one inside IsItFoodAt's GetMap. FindEggAt and FindLifeAt retain FindLifeIndex and GetAntIndex. DropMyRock retains DropPebble. No public vanishes.

## Complete DOS delta

1. Replace the include preamble with used constants copied from game_ids, world_ids, audio_ids and pictures_ids. Remove BIOS hardware access. Declare GetAsyncKeyState as far Pascal. Replace DOS Alt and Shift reads by OptionDown() and ShiftDown(). The unavailable modifier returns zero. Shift polls USER ordinal 249 with VK_SHIFT (10 hex). This models the opposite short-circuit orders in the DOS guards. The four exchange guards reject red and special bodies without polling. Each successful food, rock and egg drop polls Shift and proceeds unconditionally. Rename fd_3D57_0798 to CommandKey, observed at 0008:85E2. Comments reflect Windows behavior.
2. DGROUP near data are LifeA/B/R, MapA/B/R, MeLocX, MeLocY, MeDir, MeType, MePlane, SpidY, SpidX, MeColor, MeBase, MeEgg, MeHealth, BpopT, HealthB and MeScent. Use SIMANT_DATA_GROUP based arrays for all X/Y/T/M/S columns of A/B/R lists. Keep DOS dimensions, pointer distances, other globals and far functions. IsThisEgg takes an int instead of a K&R unsigned byte. Its existing mask removes the upper bits in both cases.
3. FindLifeIndex separates attribute load and mask, and reads the X field into life before comparison. DropPebble splits the ternary into a named hole column and an if/else before indexing MapA. ClearMyLife computes queen-tail tx and ty before its second ClearLife call.
4. IsThisGrass spells the accepted interval positively. IsItDigable returns early for surface planes and uses separate dirt and grass predicates with a Boolean grass return. IsItYellow puts the matching-plane work in the else arm, guards the spider distance with plane <= 1, and names the unsigned long distance. PickupMyEgg returns early for an ineligible player and unnests the existing success code.
5. DoLifeExchange returns success if already controlling the selected spider, as shown by 0005:691C..692B. It uses u for the current caste in both outgoing-player paths and oldLife for the outgoing packed body. newLife remains the second queen segment. This separates three DOS local lifetimes.

## PROVEN - controls on the previous delivery

The requested one-at-a-time matrix used source SHA-256 `b00c8c8aa0b3647337d7cacef4ea2ea1448aa64999c60ce75e952e2cb77f9ce3`. matrix.delivered() recreates the prior experimental fallback through d. No subsequent source trials entered this matrix. All rows use /AL /G2 /Gs /NTSIMONE_MODULE /Ob2. The reference uses /Oeglwz. capture.py records CL's actual MSC_CMD_FLAGS on a tiny separate input for each pass. matrix.py replays these in memory and reuses identical command triples. No matrix variant compiled life_tiles.c under real CL.

| Change | Code bytes | Agree / 57 | Food vs reference | Egg vs reference |
|---|---:|---:|---|---|
| Reference /Oeglwz | 17,776 | 56 | 64 differing bytes, 1 fixup | exact |
| add a | 17,776 | 56 | unchanged | unchanged |
| add c (already default) | 17,776 | 56 | unchanged | unchanged |
| /Oc- | 17,776 | 56 | unchanged | unchanged |
| remove g | 17,794 | 43 | unchanged | 7 register bytes wrong |
| add i | 17,776 | 56 | unchanged | unchanged |
| remove l | 17,706 | 47 | grows 6 | grows 4 |
| n before z | 17,776 | 56 | unchanged | unchanged |
| /On after z (displaces z) | 17,776 | 55 | unchanged | 7 register bytes wrong |
| remove e | 19,652 | 3 | grows 188 | grows 198 |
| remove w | 17,756 | 42 | worse, same span | shrinks 2 |
| /Ox /Oz | 17,756 | 42 | worse, same span | shrinks 2 |
| add /Gy | 17,746 | 56 raw | unchanged body | unchanged body |

For displaced objects, agreement counts require identical padded public bytes and relative OMF fixup descriptors to an agreeing range in the placed reference. With e removed, five additional ranges agree if one ignores changed CONST addends, giving 8 by that weaker measure. The counts are diagnostic. /Gy emits CEXTDEF and COMDAT, unsupported by omf.parse. All 57 unpadded COMDAT payloads equal the reference bodies, including its faulty Food. Word alignment would give 17,776 bytes. No fixup or strict credit for that row. Both Win16 frames already match, so /Gw and /GA were inapplicable.

CL sends -Oz instead of -On to C1 and C2. With both, the last wins. /Ox /Oz removes w and adds f, i and v to the C1 optimization options. Adding i alone changes the raw object hash but preserves every code range and the member totals. No flag variant improved the reference while retaining the other 56 ranges. All rows, arguments, changed-public lists and hashes are in RESULTS.json under previous_source_matrix and in options.json.

## PROVEN - resolving the siblings

The instruction tables in dos.txt, win.txt, Foodcross.txt and Eggcross.txt are generated by siblings.py. DOS U065.OBJ SHA-256 is `d617a3566ec55273754e37e54c835b79d159896f04a7f3394203e68a518231e0`. In U065_TEXT, Food starts at 1388 (550 bytes) and Egg at 18A2 (510 bytes). Both store the GetDir result from SI after initializing i. Their frames are 18 and 16 bytes, including a four-byte far MeType pointer. Win16 uses near MeType and ENTER 16 and 12 respectively. Both retain GetDir and IsClearTile, expand IsValidLocation, GetLife and GetMap and load nx/ny in SI/DI. Food expands the tile tests and update. Egg expands the list insertion and player placement. The table above lists the edges. No missing inline copy or new gameplay local was needed.

* **_DropMyFood** at 0005:7576 now matches 1,093 bytes, 445/445 opcodes and 35/35 fixups. On the first delivery /Oz alone still left JLE at +0037 targeting +003C instead of +0040, and the MeDir fixup at +003E instead of +0041. Reverting the fallback copy restores d at BP-16, nx at BP-14 and ny at BP-12. With /Oz the compiler stores SI to BP-6 at +003A and AX to BP-6 at +0043, then initializes i at BP-4. On the same DOS body without /Oz both direction ranges keep SI and the span is two bytes short.
* **_DropMyEgg** at 0005:8188 now matches 1,126 bytes, 450/450 opcodes and 53/53 fixups. Adding /Oz alone fixes +02F2, +0306, +032B, +034B, +035F, +0363 and +037C. Its SI direction store remains after i at +003F. The inlined success flag starts with XOR DI,DI at +02F1. No source changes to Egg.

## STRONG - allocator explanation

Run `python -B build/workers/p-lifetiles/matrix.py --trace` to recreate trace-n_last.txt (effective /On) and trace-z.txt on the final source through alloc_trace. Both trace objects hash identically to the corresponding final controls.

* Food's first dir range #18 stays in SI at depth zero, five uses, degree five, weight 800D hex. /Oz introduces a plane range #28 in blocks 7-8, two uses, degree five, weight 8005. It takes SI before the second dir range #23 (blocks 6-8). The latter still has two uses but degree rises from five to six and weight falls from 8005 to 8004. It receives DI, loses it in the boundary cost pass, and the stores move onto the arms. The transient plane allocation also drops.
* Egg's added range #115 becomes #118, still blocks 110-113, depth zero, six uses, degree six, weight 800D. SetMyLife's two coordinate ranges still color first. In the captured regalloc_model inputs the interfering ranges change from [33,42,88,90,126,133] to [33,36,42,88,91,135]. The spilled done range moves from #42 to #135, after nx #88. The colorer's lookahead now reserves SI for the nx ring before inspecting done, so added gets DI and its connected copies follow. Raising the weight of added is unnecessary.

## HYPOTHESIS - provenance

Treat the FindLifeIndex split mask and life local, DropPebble hole local, and IsItDigable dirt/grass locals conservatively as steering of inline eligibility. No fallback copy remains. The unavailable modifier is a platform hypothesis supported by both guard orders and by MeType propagation in Egg. Historical spellings and the unique original command line remain uncertain. No byte insertion, object patching, volatile access, artificial call, or private filler was used.

## NEGATIVE - controls and tooling

* Emulation with ABI edits, unconditional Windows rejections and a direct Shift poll initially gave 18,502 code bytes. FindLifeIndex expanded into both finders and DropPebble into DropMyRock. Separating both list coordinates changed FindLifeIndex itself. Separating only life and the mask preserved its body and kept both fallback calls. A direct Shift poll caused an extra MeType reload in DropMyEgg. A literal 0x10 in SetMyLife removed the queen branch entirely. Retaining DOS short-circuit order gave the observed immediate store and preserved the branch.
* Updating x and y in place in ClearMyLife removed its four-byte frame. Keeping an unsigned byte parameter for IsThisEgg changed the inlined word mask to a byte mask and an extra clear in both callers. Naming the distance alone matched IsItYellow but left its expanded copy different. Guarding the distance positively fixed both. Without the additional dirt and grass locals SetLife expanded GetMap too deeply.
* Without /Oz, DropMyFood's original heading merges in SI and shortens the padded span by two bytes. A separate raw heading or reuse of i gives LEA DX,[SI-1], shifting selector sites and preventing CONST placement. Inverting the direction check changes branch polarity. A separate terrain variable added 24 bytes. A do/while, explicit increment and fallback label did not solve the join. Grouping nx and ny as a point grew both drop functions. In DropMyEgg a separate egg or added local did not change SI. A separate final result introduced a DX copy. Testing AddAntToList failure explicitly added a test and branch.
* The catalogue and unit_check.py do not yet accept the winning profile. check_source passes for the base profile and reports the missing flag combination for the winner, recorded in RESULTS.json. The captured pass arguments and real CL comparison establish the member independently. The supervisor must register the combination for integration. No shared scratch, ledger writes or promotion commands were used.
