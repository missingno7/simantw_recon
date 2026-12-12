# q-dialogs | SIMANT_MODULE

## PROVEN | Scope and method

Both complete members pass as STRONGLY_SUPPORTED_MEMBER. The name reflects inferred private placements. No issues, scaffolds, stand-ins or missing fixups. All 20 admitted controls still match. All 12 open functions (7,002 unpadded bytes) match in the proposed members. The ledger is unchanged. No promotion or image rebuild was run.

Run from the Win16 root with Python 3 and the project dependencies.

```powershell
python -B build/workers/q-dialogs/generate.py
python -B build/workers/q-dialogs/reproduce.py
python -B build/workers/q-dialogs/trace_c3.py
```

The first command regenerates both C files. The second includes regeneration and writes RESULTS.json. Add --emu-only to skip real compilation and leave RESULTS.json alone. Add --diff in that mode for detailed per-public JSON. An optional final argument scenario_dialogs or view_commands limits the rebuild to one member. The last command independently checks the C3 finding below under emulation.

Only the updated global command was used for both units, including all experiments.

```
CAPCL /c /FoOUTPUT.OBJ /AL /G2 /Gs /Oegilwz /Ob2 /GA /NTSIMANT_MODULE INPUT.C
```

The runner uses the captured i-flags pass arguments with the segment name changed, then confirms each final object once with stock MSC 7.00 under Windows 3.1 in a fresh private DOSBox-X session. All three emulated passes returned zero. Stock CL completed without warnings and the raw objects agreed byte for byte. The toolchain lock, EXE, SYM, sources and both object hashes are recorded in RESULTS.json. omf.parse and library_match.compare_member score the entire object with SDK imports. codegen_diff.diagnose supplies the per-public diagnostics. Function offsets are NE addresses, candidate offsets are relative to the object. Size excludes alignment and span includes it.

Boundaries follow MAPSYM, paired DOS module order, existing Win16 admissions and private contributions. The broad ranges in docs/build-topology-units.md contain several objects each. Neither port needed another DOS file. Every public returns far. The C files use ID definitions from the DOS headers, plain far calls in place of DOS fastcall, Win16 far Pascal API calls and no DOS includes.

## scenario_dialogs | PROVEN

0001:5530 through 6A37 inclusive, _CalcScore through _CustomerIDDialog, after _InitApplicationStuff and before _processEdit. Fourteen separate publics including three drawing callbacks. Eight previously admitted (1,750 bytes), six open (3,626 bytes), now 14 exact in this member. 1,962/1,962 aligned opcodes. Raw OMF SHA-256 from both engines is `b88a4732f8a6b7985743d3e104e6513846730467ea985b3df49d209307097096`.

| Segment | Start | Length | Literal matches | Fixups |
|---|---|---:|---:|---:|
| SIMANT_MODULE | 0001:5530 | 5384 | 4138 | 394 |
| _DATA | 000A:0948 | 43 | 43 | 0 |
| CONST | 000A:BEDA | 44 | 0 | 22 |
| _BSS | 000A:CAB4 | 8 | 0 | 0 |

Total 4,181/4,181 literals, 416/416 fixups and 40 LINK translations. _DATA contains the eight weights, two INDEX strings, formats and spaces in order. _BSS holds pictureLines, pictureLineCount and pictureBitmap. No initialized literal credit for _BSS.

### STRONG | Inlining and DOS changes

SpiderDialog expands PictStrnDialog for force=1. The standalone definition remains. CalcScore and PictureDialog stay calls. The drawing code uses intrinsic strcat. The generator extracts the admitted DoScenario, DoWinHelp, win_DrawPictureWindow and CustomerIDDialog implementations and Win16 declarations without their old scaffolds. The remaining bodies use DOS fragments and the observed Win16 paths.

- CalcScore keeps all DOS score formulas and signed long time arithmetic. Use near MeHealth and the named far history arrays, yard population and counters. Both history scans use historyIndex for the ring and k as counter. The second scan reuses historyIndex as denominator as in DOS. Keep the matrix and score loops.
- DoScenario uses the 16-byte Win16 event with unsigned object at +12, captures window 2, adds clear-wait initialization, abort and Enter paths and restores or releases capture. The event exit checks the INDEX property and updates windows. DoWinHelp delegates the masked context to WinHelp.
- Split ScoreDialog into the paint callback gated by bit 2 and a modal loop. Both recalculate OverallScore. Drawing uses font 4, the DOS percentages, experiment text and title concatenation. The modal path keeps the first four fields, prompt and event reset, captures window 24 and uses win_Events and DialogAbort with release and cleanup. No artificial event storage.
- DrawCastePopUp pauses and restores the game, measures the root and ribbon, positions against the smaller right edge with the window width and system border metric, captures window 23 and clips through MSClipStart/End. Use near CastePopB/R, _foreColor and window arrays. Use the high-resolution spacing, font 2 and GBoxFill with a nonzero-width test and one-pixel bottom adjustment. The digit scan and row loop reuse y. The DOS top copy is absent.
- SetDefaultWindPrompt keeps the DOS body. PictStrnDialog drops logging and brackets resource use with StopSimulation and RestartSimulation. PictureDialog stores the three private paint inputs. The paint callback handles bitmap, margin and centered text. The modal code centers by signed shifts in the root client area, locks and captures window 30, makes the text object selectable, flushes events, beeps on the window itself and restores foreground, clipping and capture as needed. Exit finishes the wait, restores capture, closes, updates and resets the font. Block-scope rootWnd externs reflect direct DGROUP loads in help and caste versus the DGROUP selector at BEFC in PictureDialog.
- Split the end-game rating and drawing into win_DrawEndGameWindow, with bit 2 testing, font 4, a Full Game fallback for invalid scenario indices and font reset. EndGameDialog keeps the original song choice and one theme restart. Clear the prompt, capture window 4, wait for object 0401, restore capture with the property check, close, refresh and abort waits. A negative NewGame result invokes CleanUp and PostQuitMessage.
- SpiderDialog captures window 26, initializes the first frame from AnTab, applies the high-resolution offsets, masks monoPat, clips each bitmap and finishes the wait without the DOS myDelay. Use a separate message ID after animation. Restore capture and update on close. CustomerIDDialog uses word handles, the third load argument, DecodeString(regName), two spaces and explicit unlock/purge. No BIOS keyboard polling. regName is bound to SIMANT_DATA_GROUP by name.

### NEGATIVE and provenance

The initial source had the right CalcScore length and 416 aligned opcodes but four wrong first-loop stack displacements. Sharing both scan locals as above fixes those. Signed event codes changed zero reuse in ScoreDialog and PictureDialog in opposite directions. A single near rootWnd missed the five-byte access expansion and selector. Collapsing the identical DOS winning-song arms shortened EndGameDialog. Reusing the frame counter for the message enlarged SpiderDialog's frame from 18 to 20.

Conservatively review DrawCastePopUp as EXACT_STEERED. Declaring a and b before left selects the left-first additions. Declaring y before gap and lineh allows hoisting twice the line height plus the gap and restores four code bytes. Reusing y as the digit width before assigning the starting row exchanges its BP home with lineh (target BP-14 and BP-16 decimal). These source choices add no runtime work. Moving the step to the loop body did not solve hoisting. A separate starting-row variable reversed SI and DI. Other changes have direct DOS or Win16 support. The original variable spelling and scope remain uncertain.

## view_commands | PROVEN

0001:9D04 through B323 inclusive, _AddSomeAnts through _MysteryButton, after _DialogAbortAll and before _InitTriVars. Eighteen separate publics, 12 admitted (2,280 bytes), six open (3,376 bytes), now 18 exact in this member. 1,987/1,987 aligned opcodes. Raw OMF SHA-256 from both engines is `fc9931b9dd2bc439661136ccae2beec555d40c2df5a0e8612a2a7a54ca05b8e5`.

| Segment | Start | Length | Literal matches | Fixups |
|---|---|---:|---:|---:|
| SIMANT_MODULE | 0001:9D04 | 5664 | 4080 | 554 |
| _DATA | 000A:1572 | 36 | 36 | 0 |
| CONST | 000A:C0DA | 66 | 0 | 33 |

Total 4,116/4,116 literals, 587/587 fixups and 35 LINK translations. The four ribbon and window button tables account for all initialized data.

### STRONG | Inlining and DOS changes

MysteryButton expands all four AddSomeAnts sites and SubtractFood. KillSomeAnts remains a call. SetMapPlane expands SetEditMode. GotoMyAnt, GotoSpider, the three GotoQueen hits and the player branch of GotoBQueen expand GotoMapPoint. GotoQueen stays a call in both queen wrappers. Every helper still has a public definition.

- Preserve the first four DOS bodies, binding the unnamed key storage to CommandKey. Declare A/B/R ant lists and YMapSeeds based on SIMANT_DATA_GROUP. Keep MapA[128][64], MapPlane, OldMapPlane, YardMode, MePlane, MeLocX/Y, MeType, SpidX/Y, ColonyTotalBlack, BpopT, QueenStorageB/R, HealthB/R, window handles, ribbonBarWnd and displayType near. The selector for mapBuf requires far even though its storage is DGROUP. Keep the DOS map dimensions.
- SetMapModeAnt guards reentry into yard, clips the open map and selects a ribbon or map scent button. Add ribbon tables before the corresponding DOS tables.
- SetYardMode preserves the restore case, mode split, swap, selection and title. Replace DOS logging, screen tests and immediate drawing with locked map-buffer rendering. Both paths hide the two background objects, enable the viewport and pass the buffer and render flag to win_YardClosed. Use displayType to select the message and the single, stacked or adjacent bitmaps. Limit height to mapYsize times 64 and use mapXsize times 128 as width. Unlock, refresh the 512 by 226 area with InvalidateRect and UpdateWindow, choose ribbon or yard buttons and redraw.
- SetMapPlaneLocation and SetMapPlane refresh after a successful CenterEdit and redraw an open map. Drop the DOS post-update placeholder. The selection tail derives from the admitted location source with three named scalars. GotoMapPoint and CenterAnt use the admitted Win16 versions with clipped cursor erasure and redraw, conditional edit refresh, and UDMapFlip on same-plane navigation. GotoMyAnt and GotoSpider retain the DOS callers.
- Insert GotoQueen in SYM order. Search 500 black nest, 1,000 surface and 500 red nest slots by masked type. Replace last-egg navigation with 60h/E0h queen lookup, using the player's position first for a black queen. The three DOS empty functions have no Win16 entries.
- XferPatch adds ClearBookmarks before the destination message. PlaceQueenInYard brackets interaction with simulation stop/restart and flushes events. The Win16 event contains a point at +8 and an object at +12. Convert the fallback mouse point with ScreenToClient. Use mapTileRect and far patchRgn[0] without low-resolution scaling or logging. Clip all inversions and replace BIOS shift polling with GetAsyncKeyState. Restart on all exits after stopping, including the original early return after the final queen. MysteryButton binds the DOS sound-list requests to myBeginSoundList. All switch arms remain in DOS order.

### NEGATIVE and provenance

Applying the list distance to just the first declarator in a group left GotoQueen eight bytes long. Near patchRgn shortened PlaceQueenInYard by 28 bytes. The paired selector loads prove the far view. With the right lengths, reversing the declaration order of patchRgn and mapTileRect exchanged the subtraction fixups. Equivalent rewrites of the coordinate arithmetic and an extra row temporary did not correct the last register byte.

For conservative EXACT_STEERED review, declare patchRgn before mapTileRect for MSC7-A11 subtraction ordering. Keep all three bitmap output pairs at function scope in SetYardMode. Branch-local pairs shared storage and produced ENTER 28 instead of 36 decimal. The separate output variables reflect the three observed address pairs. Neither choice adds runtime work. The far pointer passed to win_YardClosed occupies the two words named separately in its earlier admission. The callee's historical prototype and output argument names remain hypotheses.

### PROVEN | C3 register substitution reproducer

The final one-byte difference was at 0001:AED2 in PlaceQueenInYard. Replacing the explicit RestartSimulation and early return when QueenStorageB runs out with a break to common cleanup yields OMF `e625f5e7e30d4c580fec2686b618289de75a69931d21cdbcd6e10cc1a2b8afa7`. The two raw code contributions differ only at that byte. trace_c3.py checks the C2 PR stream for the same three consecutive moves in both builds, SI from AX, AX from SI and DX from AX. It observes C33216 at 00422080 writing the DX source operand. The break form produces SI, AX, SI, AX, SI (8B D6). The original DOS early return with Win16 cleanup produces one more substitution to AX (8B D0). This is a downstream compiler effect. The early return is the original DOS control flow.

### HYPOTHESIS | Reuse and tooling

When a matched division leaves equivalent values in AX and SI and the next multiply differs only in the source of a copy, inspect the C2 PR moves before changing arithmetic. A later exit can affect repeated C3 substitutions. The precise pass stopping rule remains open. This narrow result is suitable for the supervisor's codegen register.

The current CLFlags accepts /Ob2 but rejects the global z letter. The runner uses the captured CL arguments directly. A placement failure also leaves translated calls unresolved in aligned diagnostics. Compare public spans before treating those rows as code differences. Neither unit has a remaining member blocker. The supervisor still owns fresh admission and image validation.
