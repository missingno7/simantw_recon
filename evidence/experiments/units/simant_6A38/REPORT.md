# Yellow commands | simant:6A38

## PROVEN - complete member

Run `python -B build/workers/p-yellowcmd/reproduce.py` from the Win16 repository root. The script regenerates `yellow_commands.c` from the read-only DOS checkout, checks its SHA-256, verifies the toolchain lock and runs all three settings in one private Windows 3.1 session under DOSBox-X. It compares each raw OMF object with the corresponding in-memory C13216/C23216/C33216 run, parses the real object, applies `library_match.compare_member` to the entire member and runs `codegen_diff.diagnose` for every public. It writes `RESULTS.json` here. No publication or image build was attempted.

The winning object is `STRONGLY_SUPPORTED_MEMBER` with inferred private placements, no issues, no scaffolds and no helper stand-ins. All 15 functions pass, including the 9 previously admitted in `src/recovered/tu_simant_6A38_compose_ad64334744-ad64334744.c` (2,512 bytes) and all 6 previously open (5,723 bytes). Their extents sum to 8,235 bytes. The code match includes 7 further alignment bytes and 61 validated LINK translations.

| Contribution | Start | End exclusive | Length | Literal bytes equal | Fixups equal |
| --- | --- | --- | ---: | ---: | ---: |
| SIMANT_MODULE | 0001:6A38 | 0001:8A6A | 8,242 | 5,822 | 948 |
| _DATA, NUL-terminated mouse diagnostic | 000A:0974 | 000A:0989 | 21 | 21 | 0 |
| CONST, selector words | 000A:BF06 | 000A:BF74 | 110 | 0 | 55 |
| **Total** | | | **8,373** | **5,843 / 5,843** | **1,003 / 1,003** |

The Win16 SYM entries at zero-based indices 59 through 73 follow DOS S22:39C7 in order, between _CustomerIDDialog and _OpenHistoryWindow. The DOS correspondence file and xver give 13 CONFIRMED pairs and HIGH for _processEdit and _YellowHelp. The range agrees with docs/build-topology-units.md. BF72 is the last selector word. No split or additional Windows public is needed.

### Build comparison

MSC 7.00 `/c /FoOUTPUT.OBJ /AL /G2 /Gs /Oeglw /NTSIMANT_MODULE [extra] INPUT.C` uses the assigned og profile. The private DOSBox session completed without warnings or errors. All three emulator passes returned zero at each setting. Raw object SHA-256 values were equal across the two runners.

| Extra | OMF bytes | Code bytes | Aligned opcodes | Member |
| --- | ---: | ---: | ---: | --- |
| omitted | 14,576 | 7,494 | 2,349 / 2,863 | RULED_OUT_MEMBER |
| /Ob1 | 14,576 | 7,494 | 2,349 / 2,863 | RULED_OUT_MEMBER |
| /Ob2 | 15,768 | 8,242 | 2,863 / 2,863 | STRONGLY_SUPPORTED_MEMBER |

- Profile and /Ob1 SHA-256 `f2d2a4cea7a1a60f8bdf2ba3ff4edbfd8651439e22704930edaa05fea7118359`
- /Ob2 SHA-256 `0b1c2e543d37302b90ab819a7aa5487c3e31e2ae9b3b818feaef62b808141da1`
- Generated LF source SHA-256 `f9d30ea22fb6d74b5cbc3fcf2435392cdb4e490b1053ebdc50e78967d45647ef`

The size columns give unpadded CFG extents. In RESULTS.json each setting has a contribution-relative offset, member status, individual exact flag, opcode counts and first raw and shape differences. The rejected builds have inconsistent public placements, so operands and unvalidated LINK translations can differ even at equal lengths. Opcode counts are diagnostic only.

| Offset | Symbol | Prior | Profile and /Ob1 | Target and /Ob2 |
| --- | --- | --- | ---: | ---: |
| 6A38 | _processEdit | open | 909 | 1168 |
| 6EC8 | _DoLaserFire | admitted | 719 | 719 |
| 7198 | _processSpider | admitted | 290 | 290 |
| 72BA | _ResetYellowVars | admitted | 122 | 122 |
| 7334 | _SetGoalsY | admitted | 105 | 105 |
| 739E | _YellowBirth | open | 854 | 936 |
| 7746 | _YellowDeath | open | 1772 | 1904 |
| 7EB6 | _SpecialXfer | open | 490 | 490 |
| 80A0 | _LionDialog | admitted | 449 | 449 |
| 8262 | _YellowDialog | admitted | 523 | 523 |
| 846E | _DoTroph | admitted | 93 | 93 |
| 84CC | _SetAlarmDropState | admitted | 149 | 149 |
| 8562 | _YellowCommandKey | open | 501 | 600 |
| 87BA | _YellowCommand | open | 447 | 625 |
| 8A2C | _YellowHelp | admitted | 62 | 62 |

## STRONG - inlining and DOS changes

Only /Ob2 among these settings reproduces the unit. This establishes a working profile for simant:6A38. Historical command-line spelling remains unknown. The source calls, target call graph, repeated stores and size changes support this expansion map.

- processEdit expands SetGoalsY at all three sites. Both processSpider paths share a call.
- YellowBirth expands ResetYellowVars. YellowDeath expands SetAlarmDropState with constant arguments and ResetYellowVars with the rebirth coordinates.
- YellowCommandKey expands ResetYellowVars. Its numbered actions retain calls to YellowCommand.
- YellowCommand expands YellowHelp and SetAlarmDropState. YellowBirth remains a call.
- All expanded helpers also have separately verified public bodies.

### Complete delta from DOS src/ui/yellow_commands.c

1. Keep all 15 definitions in DOS order. Substitute the referenced DOS ID definitions, Windows virtual-key constants and self-contained structs for includes. Event is a 16-byte record with modifiers at +6, h/v at +8/+10 and code at +12. Retain horizontal-first point and left/top/right/bottom rectangle fields. Replace DOS fastcall Windows services with far C calls. All members return far, including same-segment targets translated by LINK. Declare Windows API imports far pascal.
2. Use near DGROUP for tileWidth, tileHeight, MePlane, MapPlane, MeColor, MeType, MeLocX, MeLocY, MeEgg, MeDir, BpopT, RpopT, CastePopB/R, LifeA/B/R, ELayerMode and ColonyTotalBlack. Keep DOS array dimensions, including the local declaration of LifeA[64][64] with 64-byte stride. The broader admitted LifeA declaration is [128][64]. Bind A/B/R list T, X and Y and YellowEatPnt to SIMANT_DATA_GROUP. Bind the far prompt pointer table in PACK. Use external far declarations for MeCmd, MeMoveMe, MeDis, MePrevDis and MeSteps, leaving storage ownership outside this member. Keep patchRgn far as required by its selector. New window handles, displayType, monoPat and rootWnd use near data. helpFile is far.
3. processEdit uses event flags alone and a six-tick wait without DOS event retrieval. Keep the first WinPrintf string, drop the MapPlane print, and gate both menus with GetAsyncKeyState(VK_SHIFT). Use an if/else for the command selected by the color XOR. Finish the surface movement branch separately with SetGoalsY, MeMoveMe and return. Call UpdateEdit before ExchangeLives.
4. DoLaserFire follows the admitted Win16 drawing path. Use displayType, MSClipStart/End on win_hwnd, GLine and GBoxFill, mapTileRect and two local dirty rectangles passed to InvalidateRect. Remove the DOS clip-list test and redraw flags. Use MapPnt.y times tileHeight for the vertical origin.
5. ResetYellowVars stores each argument once and assigns the goal and last fields from the new current globals. processSpider, SetGoalsY, DoTroph and SetAlarmDropState retain their DOS bodies.
6. YellowBirth stops and restarts simulation around the DOS logic. YellowDeath stops it, ends active life transfer or targeting, restarts before the unsuccessful-search game-type check and restarts at the normal exit. Keep the DOS death switch, list order, chained stores, counters and transfer logic.
7. SpecialXfer brings the yard forward even after opening it, captures win_hwnd[25], computes coordinates with mapTileRect and patchRgn without DOS display scaling and releases capture before clearing the message.
8. Both animation dialogs save capture on win_hwnd[26], restore a visible captured window or release capture, then update all windows after closing. LionDialog clears the monoPat high bit, clips each frame and tests displayType 10. YellowDialog clips the eating overlay, clears that bit and drops the DOS low-resolution coordinate rewrite. Birth prints in font 4 before falling through to the death path, which prints when displayType is odd. Restore font 0 after printing. Drop BIOS key polling and finish the wait with DialogDone.
9. YellowCommandKey uses the Win16 branch order and virtual keys for Backspace, Home, digits and keypad digits, J/j and X/x. Test Shift for Backspace, Control for recruiting 1,000 on 2 and Tab for J/j via GetAsyncKeyState. YellowCommand also rejects IsGameOver. YellowHelp chooses a 32-bit context and calls WinHelp in place of the DOS bitmap event loop.

## HYPOTHESIS - source provenance

Recommend EXACT_NATURAL. The three goal-setting paths and a separate if/else agree with the surrounding command dispatch. Reading the newly assigned position when synchronizing goals and history is ordinary C. Both forms have direct compiler evidence below. No dummy, dead guard, synthetic side effect, volatile, pragma, inline assembly or other steering construct is present. The precise historical expressions, event fields unused here and original file name are unknown.

## NEGATIVE - controlled emulated comparisons under /Ob2

- Repeatedly reading the ResetYellowVars formal parameters as in DOS leaves its standalone body the right size but grows YellowBirth by 10, YellowDeath by 2 and YellowCommandKey by 4 padded bytes. The inlined loads preserve several argument values simultaneously. YellowCommandKey enters with six bytes instead of two. Reading back the current globals resolves all three at once, including YellowBirth's swapped save and oldType homes.
- Keeping the DOS shared surface/nest movement tail on the final source shortens processEdit's span from 1,168 to 1,050. The third SetGoalsY expansion is absent.
- With all offsets correct, the DOS color ternary first differs at processEdit +01E8. MSC moves SI into AX and XORs AL with memory. The target loads MeColor into AL, moves SI into CX and XORs AL with CL. A one-byte displacement persists until alignment at +0222. Swapping XOR operands, comparing two masked colors, casting life to unsigned char and caching MeColor in a local all fail. An ordinary if/else yields the target sequence and restores private placement.

### Tool friction and integration

The last one-byte shift produced a conflicting CONST placement and many secondary fixup errors. Checking the first ordinary instruction difference before changing selector declarations isolated the cause. The pilot's in-memory C1 wrapper is still needed for explicit inline levels. The assigned profile passes the source check, but /Ob2 is outside the profile catalogue at this run. No function blockers remain. The supervisor should register this unit's og plus /Ob2 profile and replace the old scaffold through the fresh whole-unit gate.
