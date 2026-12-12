# ANTEDIT_MODULE whole-unit proof

## PROVEN

Both generated sources give STRONGLY_SUPPORTED_MEMBER. The name reflects inferred private placements. All contributions, public spans, semantic fixups and validated LINK translations pass. Each unit has zero issues, helper stand-ins and scaffold segments. All 33 previously admitted functions pass again. The two objects cover another 15 functions and 9,734 unpadded bytes. These are worker results awaiting integration. No change was made to the admission ledger or the hybrid image.

Run from the Win16 repository root with Python and the read-only DOS checkout at D:/Prog/simant_recon.

~~~powershell
python -B build/workers/q-exptools/generate.py
python -B build/workers/q-exptools/reproduce.py
~~~

The second command includes generation. Append --emu to score in memory without the stock build or replacing RESULTS.json. A unit stem selects a single unit. The only command line for both units is CAPCL /c /FoOUTPUT.OBJ /AL /G2 /Gs /Oegilwz /Ob2 /GA /NTANTEDIT_MODULE INPUT.C. The UPDATE supersedes the older inline-level matrix. The harness adapts i-flags' pass arguments and private Windows 3.1 DOSBox-X runner. It checks the compiler lock, compares raw emulated OMF to stock CL 7.00 OMF, then scores the stock object with omf.parse and library_match.compare_member against the original EXE, SYM and SDK imports. RESULTS.json gives the single setting for all functions in each section, their prior state from recipes(), spans relative to the original publics, opcode diagnostics and first differences. The per-function opcode counts are diagnostic only. Addresses below are hexadecimal and end-exclusive. Other counts are decimal.

| Unit | Publics | Previously open | Code with padding | Literals | Fixups | LINK translations | Opcodes |
|---|---:|---:|---:|---:|---:|---:|---:|
| experiment_tools | 23 | 6 / 4,575 bytes | 7,714 | 6,360 / 6,360 | 533 / 533 | 40 | 3,066 / 3,066 |
| yard_window | 25 | 9 / 5,159 bytes | 7,390 | 5,554 / 5,554 | 849 / 849 | 30 | 2,530 / 2,530 |

## experiment_tools

### PROVEN

One DOS file maps to one Win16 unit. The 23 MAPSYM entries at 0003:7022..8E44 run from _processExp through _SetSM, before _clip_SetWin. They match DOS order and the range in docs/build-topology-units.md. The code includes 13 alignment bytes. Code accounts for 6,344 literals and 514 fixups. The 16-byte wallShape table occupies _DATA 000A:1BCE..1BDE. CONST 000A:C25E..C284 has 19 selector fixups. Previously admitted bodies total 3,126 bytes. The six remaining functions _processExp, _DropWall, _ExpDig, _ExpKillAnts, _ConnectAll and _SmoothACell are exact in this member.

Stock and emulated OMF SHA-256
~~~text
1825ffdde59dbe37cd3520ae8a8b9f4a4729f92145bee02fe8160a2c43de8055
~~~

### STRONG

generate.py preserves DOS definitions, table values and function order. The following edits describe the DOS delta.

- Expand referenced DOS game, audio and window constants. Supply the two-int point and Win16 declarations. Keep all 23 far returns. Replace fastcall window queries with far C calls. Correct myButton, MagnifyMenu and the text pointer type. Bind DrawEdit, UDcntr, mapTileRect and ExpCursAnimCycle to the SYM names.
- Use near MapPlane, tile dimensions, Map and Life grids and spider coordinates. Give the ant list arrays, exit grids and pheromone arrays one SIMANT_DATA_GROUP base. Preserve array dimensions and other far externs.
- processExp has no initial plane guard. Convert GetMousePos through ScreenToClient(MyGetTopWindow(rootWnd), &pt) before incrementing UDcntr. Reverse tools use GetAsyncKeyState(VK_CONTROL) bit 15 in DropWall, ExpDig, ExpIncSmell and IncFoodHere.
- Include plane zero with the surface for wall placement, both dig switches, ant placement, killing and food accounting. Scent uses the signed <= 1 condition. In IncFoodHere the fallback follows the FoodA test, and the red decrement follows the plane test. This preserves the unreachable black arm and the observed red fallback. Put v before base. In SmoothACell start the accumulator at zero and add the north sample first.
- Inlining inferred from ordinary source calls and original call sites. processExp expands ReDrawMapEdit twice. DoTool expands ExpAddFood. ExpDig expands ClearLifeB/R and FillDirtB/R. ConnectAll expands ConnectWall five times. ConnectWall expands IsItWall and WallNeighbors, which in turn expands IsItWall. ExpIncSmell and SmoothACell expand GetSM and SetSM, including IsValidSLoc. SmoothMany keeps six calls to SmoothACell.

### HYPOTHESIS and provenance

The comparison order in IncFoodHere follows relative local order. For conservative steering review disclose declaring v before base to select both CMP SI,DI instructions. This has no runtime effect. The SmoothACell zero store is visible at 88FD. Both the store and the food branch targets are supported by the original instructions.

### NEGATIVE

Assigning the first sample directly shortens SmoothACell by 12 bytes and prevents placement of subsequent publics. With the accumulator fixed, the DOS dangling else changes two branch destinations in IncFoodHere. Reversing the comparisons in C keeps the same machine operand order. Reversing the two local declarations fixes +0038 and +00B7 and their branches. No volatile qualifier is needed.

## yard_window

### PROVEN

One DOS yard file plus Win16-specific code forms the unit 0003:A4BC..C19A, from _CheckRainArray through _YardArea. The adjacent publics are _ClearLastFileName and _DeinitMapFunctions. The broader 9248..E9E9 topology range also contains the file dialogs and map units. The yard selector run agrees with docs/build-topology.md. This object covers the seven listed pairs, paired _InvertPatch (159 bytes) and Win16-only _ProcYardRibbonEvent (714 bytes). All 16 admitted functions, totaling 2,220 bytes, pass. There are 11 bytes of code alignment.

| Contribution | Location | Size | Matched literals | Matched fixups |
|---|---|---:|---:|---:|
| ANTEDIT_MODULE | 0003:A4BC..C19A | 7,390 | 5,280 | 812 |
| _DATA | 000A:1886..1992 | 268 | 266 | 0 |
| CONST | 000A:C196..C1E0 | 74 | 0 | 37 |
| _BSS | 000A:CB04..CB66 | 98 | 0 | 0 |
| SIMANT_DATA_GROUP | 0008:9F20..9F28 | 8 | 8 | 0 |

BSS has placement and size only. The literal column uses the matcher's count of initialized data, excluding holes. Stock and emulated OMF SHA-256

~~~text
cd7bf8cc9fe7ea04d2e43d3941c3bf22bc02cbdf86cac365f892b98dd5e60003
~~~

### STRONG

generate.py calls yard.py for the yard delta. The generator reads DOS ui/yard_window.c and its named constants. Win16-only CheckRainArray and DrawYardData use the admitted A4BC source with their format strings reconstructed as text. No stand-in, original byte array or absolute address is imported.

- Supply Win16 event offsets, point, rectangle, handle, bitmap and C/Pascal service declarations. All functions return far. Use near DGROUP for window handles, display type, YardMode, population and health words, queen stocks, colony totals, MeType, CastePopB, animal positions and states, rain state and animation IDs. Keep map/message variables far where selector slots prove it, including separate block-scope extern mapBuf declarations at the two uses (C1A2 and C1C6). Put the two balloon/message handles and two object IDs together in SIMANT_DATA_GROUP. Restore 15 rain and two 17-entry swarm arrays in near BSS.
- Use the Win16 patchRgn outline for the cursor and DOS outline as patchRgn2 for colony fill. Initialize yardDrawFlag and cursorShown. Place diagnostic strings, numeric formats, animation offsets, removal labels and colony color tables in the order of the associated definitions. Split the DOS signed offsets by frame bank. The 56 kid bytes cover walking, standing and mowing. The 60 dog/cat bytes cover dog walking and running and two cat sequences. Frame bases follow the simulation assignments in DOS simulation/yard.c. This keeps the dog running samples independent of the intervening kidballoon string.
- ProcYardEvent refreshes queen mode after either toggle. ProcYardRibbonEvent reuses the event cases with ribbon IDs, window-opening checks, user buttons, bookmarks and hit testing for health, warning and caste commands. The cursor helpers retain DOS state transitions.
- win_DrawYardWindow erases the cursor, allocates and conditionally locks mapBuf, sizes either the color strips or a single picture and blits bounded rows through the color/mono services. The second flag handles colony views, mapForce and cursor restoration. Replace the DOS message, total and refresh helpers with UpdateYardMessage, DrawYardData and the Win16 DrawYard path. DrawYard brackets UpdateWindow with yardDrawFlag changes. UpdateYard retains its DOS wrapper. DrawAnimYardMessage clips the message, expires both text pointers and prints or fills the ribbon.
- Drop DOS 320-pixel scaling and viewport translation from sprite, rain and swarm coordinates. Supply removal labels. DrawSimKid unlocks the old bitmap before freeing it and locks the new handle to read its height. It positions the balloon using BoyY, mapTileRect.top and the four-pixel horizontal adjustment. DrawMower retains the DOS final h/v locals and computes BoyY in each moving-frame branch.
- Draw_SimYard uses intrinsic memset on the near arrays. Add clip pairs, song service calls, the map buffer lock/render/unlock sequence at 512 by 226, and the alternative viewport invalidation path. Restrict its rectangle to that alternative. Keep the two message calls. DrawRain, DrawSwarm and TooFar retain the DOS loops and RNG order.
- InvertPatch replaces the DOS speculative fifth point and dead branch with real YardMode-dependent horizontal projection and a four-point loop. DrawSimColonies uses the second outline. DrawColonyBars uses the full-size projection, a 12-pixel offset for red and ConvColor(3) OR 0x20. Both colony routines service music per column. YardArea converts Win16 point coordinates, checks bounds, updates and clips the window, and tests the event byte at +7 with 0x60. Remove the DOS diagnostic print.
- Inlining map inferred from the same-file calls. UpdateYard expands DrawYard and both event handlers expand the refresh through UpdateYard. UpdateYardMessage expands DrawAnimYardMessage. The cursor helpers expand in win_DrawYardWindow, Draw_SimYard and YardArea. Draw_SimYard also expands DrawSimCat, DrawDog, DrawSimBird, DrawForSale, DrawRain and both DrawAnimYardMessage calls. DrawSwarm expands TooFar twice. Calls to YardArea and InvertPatch remain out of line.

### HYPOTHESIS and provenance

The exact inline cost model and historical variable names remain unknown. For conservative EXACT_STEERED review, the branch-local col/row calculations in InvertPatch and the staged px/py/row/col calculation and early bounds returns in YardArea keep both functions out of line. DrawMower's separate h/v assignments shorten the lifetimes of x/y, and the repeated y expression in mutually exclusive moving arms avoids early BoyX caching. These forms have no additional runtime effects. The rectangle scope and point aggregates reflect disjoint lifetimes and paired stack fields.

### NEGATIVE

- Direct InvertPatch arithmetic expanded into both cursor helpers, adding 142 bytes to each and propagating into win_DrawYardWindow, Draw_SimYard and YardArea. A simpler YardArea with bounds returns still expanded into ProcYardEvent, adding 234 bytes. Splitting the effective coordinates and keeping separate bounds returns restores every public.
- One near qualifier on a comma-separated declaration binds only the first declarator. Repeating near on each health and population word removes 44 code bytes and six selector slots. Separate x/y scalars in the blitter lose shared call tails. With the point aggregate, placing the monochrome arm first in the last test still shortens the function by four bytes.
- Eliminating the mower coordinate copies grows the member by 18 bytes. Keeping the common BoyY assignment produces the wrong register sequence. A combined bar projection creates another induction variable and grows DrawColonyBars by eight bytes. The DOS-style separate subtraction restores the intended loop.
- Keeping the DOS dog references relative to kidX leaves four wrong fixups across DrawDog and its expansion. Defining the viewport rectangle at function scope adds four frame bytes in Draw_SimYard. Moving it to the invalidation branch restores ENTER 0C and the balloon pointer home.

## Tool friction and integration

The local CLFlags parser does not accept z. The harness uses the pass strings captured in i-flags/MATRIX.json with only the code segment name substituted. The per-public diagnostics count far calls differently until every public can be placed. Offset deltas were the reliable first check. No compiler setting exception or unresolved function remains. The supervisor can run the normal fresh unit gate on the two sources with the provenance disclosures above.
