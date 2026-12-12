# q-shell | SIMANT_MODULE

## PROVEN

Run `python -B build/workers/q-shell/reproduce.py` from the Win16 repository root. The script regenerates four C files, verifies the toolchain lock, builds each with the in-memory C1/C2/C3 passes, then builds each once with the stock compiler in a private synchronous DOSBox-X Windows 3.1 session. This revision ran reproduce.py shell and carried forward the verified intro, session and menu results after checking the regenerated source hashes, object hashes, flags, toolchain lock and fixture identities. It checks full OMF equality before scoring the real objects with `library_match.compare_member` and `codegen_diff.diagnose`. All four real objects agreed byte for byte with emulation and CL emitted no warnings. The toolchain, EXE, SYM, source and both object hashes, compiler logs, strict counters, placements, per-public prior status, offset, extent, opcode alignment and first differences are in RESULTS.json. No publication or edits outside this directory.

The only setting was `/AL /G2 /Gs /Oegilwz /Ob2 /GA /NTSIMANT_MODULE`. The updated contract supersedes the older flag sweep. options.json preserves the stock pass arguments from i-flags with the segment name set here. Use `python -B build/workers/q-shell/generate.py` for source alone or pass `--emu-only` to reproduce.py for a diagnostic run that leaves real objects and RESULTS.json intact. Named units are optional arguments to either script. Regeneration reads DOS sources from D:/Prog/simant_recon/src and the local Win16 inputs in inputs.json.

### Whole members

Ranges are half-open offsets in segment 1. Counts in the second column give previously admitted/open functions. No credit accrues to a partial unit. No scaffolds or stand-in calls were used.

|Unit and range|Prior|Result|Literal bytes|Fixups|New strict candidates|
|---|---:|---|---:|---:|---|
|shell 0000..45E4|20/13|NO_COMPLETE_MATCH|12846/16213|1357/1860|0|
|intro CDA8..D504|2/1|STRONGLY_SUPPORTED_MEMBER|1463/1463|134/134|1|
|session D504..D990|3/2|STRONGLY_SUPPORTED_MEMBER|951/951|123/123|2|
|menu 4C24..5464|4/1|STRONGLY_SUPPORTED_MEMBER|1478/1478|295/295|1|

The three passing members cover 13 functions, including nine prior admissions. The four newly strict candidates are AboutDialog, LoadMonoPats, NewGame and ProcMenu, totaling 3,347 bytes. Integrating those members would change the four ranges from 29 admitted and 17 open to 33 covered and 13 open. The repository ledger was left alone.

|Real and emulated object|SHA-256|
|---|---|
|shell.obj|6d39c5ce1f7bf27a489eb7ca55b55fb586d2bb84c69caebc24c96135aff7f822|
|intro.obj|5ef00f311d3d8d14bf5924a39bc0cbc648601fe903e1dd5a98216b4d6b64560e|
|session.obj|8283c68213c3d5b279f5012d7c09e20c6a39815eda2f1c1dc0344a38394554f6|
|menu.obj|484ec8b5cbddb2e57890d16b5476590c0dced58aa256bc3d7a15dee77e5e531f|

## STRONG | Boundaries, ports and inlining

The initial grouping by contiguous code overestimated the intro/session boundary. The three intro functions own the six coordinate pairs and the seven-byte Malloc literal at 10:15D8..15F7. Windows then aligns the first monochrome error string to 15F8. One combined source emitted that string one byte early and displaced quitFlag by two bytes. A new GamePaused selector at C156 agrees with the split. Historical filenames remain inferred. In descending open bytes the individual ranges are shell, intro, menu and session. The joined intro/session hypothesis was investigated before menu.

### shell | _StopSimulation through WINMAIN

The first 33 publics end at _SetDevicePalette. Multiple DOS paths feed this application host. The suggested move_resize.c zoom handler is a weak analogy to MAINWNDPROC. The confirmed DOS main correspondence covers shared startup steps and the simulation loop. Windows splits these among WINMAIN, MYTIMERFUNC and UpdateWindows. The DOS shutdown paths in startup/game_session.c are split between this host and the session object. Neither the DOS window-manager body nor the DOS program entry point provides a reusable Win16 procedure. shell.py regenerates the common startup sequence, simulation guard and phase increment from main.c and the seven shared event cases from ui/game_events.c. It constructs the Windows-specific implementations from the Win16 disassembly, the portable Windows reference section 0, the port answers, Win16-only draft transcriptions and admitted Windows sources listed in inputs.json. The event structures are local views. Only code at offset 12 is used in menu.c. Names of the preceding unused fields there should not be taken as verified layout. WINMAIN pushes a string and an integer on the cancellation call to Quit, while the Windows callee ignores them. Keep that cdecl call shape in mind if unifying prototypes.

* Reassemble the declarations, globals, six game-data string pointers, private literals, counters and window state in public order. Replace old per-function optimization directives, fallback data pools, guessed address literals and the spare frame array with ordinary declarations and real references. DGROUP controls are near. The bookmarks, help IDs, registration and cheat tables use the game data segment. Function-local far extern declarations for showTrails, editBuf, lastProxObj, songsOnFlag and effectsOnFlag allow the separate selector entries observed in the image.
* Use StopSimulation and RestartSimulation for timer suspension. CleanUp drains timer messages, walks all 40 HWNDs by index removing INDEX, closes sound/help/palette/fonts and the root windows and posts quit. No DOS text-mode, BIOS or process-exit path. DecodeString keeps the handle-backed nibble conversion.
* Restore the shared button updater and both button maps, timed button selection, speed strings, SpidOn, proximity state, the aggregate bookmark location and map/yard transitions. ClearBookmarks resets the same structure. Decode keyboard and mouse input into one by-value event, with byte-wide flag fields, object group selection, flash events, help mapping and ribbon dispatch. Keep distinct pointer positions for keyboard-generated clicks and cursor movement. Menu actions forward to ProcMenu and consume the deferred file action, including bookmark clearing and timer restart.
* Use Win16 metrics, client/outer/object rectangles, compacted memory and the square-root limit for tracking bounds. Restore enumeration and redraw callbacks, tick diagnostics, the NetBIOS post and transfer state machine and the send/receive order. ProcessPost retains a completed NCB and separate working values. Use speed and flip counters for map/data, yard, edit and ribbon refresh. MYTIMERFUNC updates icons, services client or local simulation, throttles inactive redraws, drains pending timer messages and yields on async input. Use the actual MYENUMFUNC and MYTIMERFUNC callback symbols.
* Reconstruct MAINWNDPROC command dispatch, focus, menu activation, palette and audio notifications, child-window movement, geometry, min/max, paint, input, cursor, capture and shutdown handling. Bind the window object at the Win16 bucket offsets. Restore the class and instance setup, color and cursor helpers. WINMAIN handles prior instances, registration comparison, device support, IBMInitStuff(commandLine), ribbon positioning, sound and profile options, monochrome and color setup, intro/new game, both button tables, the timer thunk, message loop, release and profile writes.
* The generated callers inline DoUserButtonUpdate twice in UpdateUserButtons, ClearBookmarks in DoMenuEntry, DrawRibbonMessage in UpdateWindows and MYTIMERFUNC, DoNextWindow twice, RedrawWindows three times and SetFancyCursor in MAINWNDPROC, and LoadFancyCursor in WINMAIN. HelpKeyDown stays out of line. Multiple branches sharing a single remaining call to CleanUp, SetUserButton or UpdateWindows are shared tails.
* Diagnostic data checks agree for 2,121 initialized bytes at 10:0010, 44 selector destinations at 10:BE6E and six far pointers at 8:8B26. The four-byte cheat buffer is projected at 10:CA60. The shell has 17,892 code bytes and 1,860 OMF fixups. The strict result remains NO_COMPLETE_MATCH.

### intro | _DrawSimPayoff through _ShowIntro

* Port ui/intro_credits.c with its original coordinate table, identifiers resolved to Win16 values, Win16 rectangle layout and callbacks. DrawSimPayoff drops the DOS 320-pixel layout branches and bounds saves. It clips each bitmap through HWND 26 and completes the dialog before the final delay.
* AboutDialog saves pause, pauses, captures HWND 31 and initializes wait state. Retain the string count, tick gates, two dismissal thresholds and pixel/line progression. Use the Win16 clipping DC and region calls, check application activity, acquire the live rectangle in the frame, move existing pixels with GBoxMove and redraw the exposed current and previous text rows. Retain the full loop on first draw. Use the Win16 text calling order, box.top + height, lastStrPos.x and the background color. End the clip and dialog, release capture and restore pause.
* ShowIntro keeps the opening and song, adds flush and capture and replaces the DOS executable information block with the admitted Windows 30-byte allocation and 256-iteration customer ID calculation. Bind the signed registration bytes directly to regName. Use the Win16 event wait and release path. No intra-unit helper expansion. The CONST contribution is 10:C14E..C156. Both previously admitted functions agree, including all 156 and 111 aligned opcodes respectively.

### session | _LoadMonoPats through _NewGame

* Port startup/game_session.c in SYM order. Omit DOS-only expiry, drive probing, text-mode cleanup and the DOS save prompt. LoadMonoPats takes a third zero load argument, uses unsigned handles, locks before reading and unlocks before purge. Preserve both inversion loops, first header check, signed second count and separate error literals. Use YardPats and DMPat.
* Win16 Quit logs a diagnostic. MenuQuit uses a reentry flag and MessageBox. A failed chosen save falls through to cancel. Success or discard latches acceptance. The caller owns cleanup. SetDefaultWindows invalidates caste and mode windows, omits the DOS title reset here and distinguishes map and yard by MapPlane.
* NewGame saves pause, brackets scenario choice with SetPause and clears the edit message. Keep the DOS retry, choice mapping, transfer/tool handling and tutorial path. Test win_handles[34] at CE9A + 88h as a far pointer, reset the experimental tool and select the ribbon bitmaps. Clear QueenStorageB before setting JustXfered and LayDownQueenMode. Update the display before RandYard. Remove the DOS diagnostic and early plane update. SetDefaultWindows expands inline. Restore the relevant yard/map view and use Win16 zoom APIs. Refresh a visible map cursor when centering succeeds, force the edit redraw, clear bookmarks, last filename and dirty state.
* Private contributions are 142 initialized bytes at 10:15F8 and ten selectors at 10:C156. All five public extents and all strict checks agree. No steering proposed.

### menu | _SetMenuEntries through _ProcMenu

* Port the complete ui/game_menu.c. The following InitApplicationWindows and InitApplicationStuff pair with separate initialization code and have no dependency on this unit's private contributions. The menu object ends exactly at 5464. It owns 72 initialized bytes at 10:0900 and eight selector words at 10:BECA.
* Apply the Win16 command numbering and event code offset 12. Use item directly and compare item minus GameSpeed with the first speed ID. Change both pause strings to the accelerator labels and append UpdateUserButtons and the music/effects state copies. Keep the two DOS loops and the normal PauseGame wrapper and SetPause body, using the original pointer array and long edit position.
* Insert ProcMenuHelp. Log the full command before masking and the low byte on return. Defer file commands to fileWaitFlag, add WinHelp, conditionally swap 2200/2300 and update HWND 35, always raise HWND 25 for a yard command and open the edit view for the three planes. Retain the DOS toggle, pause and speed handlers.
* SetMenuEntries expands into SetPause. SetPause expands into PauseGame and the pause arm of ProcMenu. ProcMenu also expands two direct SetMenuEntries calls. All three refresh paths share their final tail. No steering proposed.


## STRONG | Shell boundary and reconciliation

The original 33-public boundary remains the best supported by the evidence. I checked it before merging the two sources. Run `python -B build/workers/q-shell/boundary.py` to repeat the selector and split diagnostics on the saved first pass. The original disassembly, its selector users and the old per-public residuals are in the individual .lst files and boundary.json. The two starting sources have four common failures.

|Symbol|q-shell first pass|q-controls|Merged final|Disposition|
|---|---:|---:|---:|---|
|_DoKeyDown|232|0|0|Take q-controls|
|MYTIMERFUNC|4|0|0|Take q-controls|
|_DoMenuEntry|16|14|0|Reconstruct the successful command arms|
|_AdjustWndMinMax|246|54|56|Take q-controls LPARAM form, same first divergent branch|
|MAINWNDPROC|3111|2919|2292|Reconstruct from the original message dispatch|
|_InitApplication|57|57|0|Retain three WNDCLASS objects in the corrected whole file|

These are counts of different ordinary positions at the function's own origin. They include displacements and alignment and depend on masking translated calls, so small changes in counts alone do not measure progress. All other 27 bodies were clean in both passes and were retained from q-shell. This includes WINMAIN and CleanUp. controls.json records the q-controls bodies and its source SHA-256 `9b788919301393627d254793dea20b1c08fd7fd719ab3a7b0442a8fc7f17d93e`. Reproduction does not depend on another worker's directory.

* The same OptionStates selector word at 10:BE70 is loaded by DoUserButtonUpdate, UpdateUserButtons, SetUserButton, DoUserButton, MAINWNDPROC and WINMAIN. It crosses every possible cut after DoUserButtonUpdate. The full pool uses 44 words from BE6E through BEC4. There is no intervening restart. The helper expansions listed above independently cross the later cuts, including LoadFancyCursor into WINMAIN across both initialization functions.
* The first pair shares the private simulationStops counter across 0034. Compiling prefixes through 0050 and 010A and their separate suffixes left the same six old discrepancies with identical ordinary counts. Both suffixes still used an 011E frame for InitApplication. The 01B6 prefix contains 315 initialized bytes from 10:0010, with the next literal immediately at 014B. An independent word-aligned contribution there would skip a byte. A strict verdict on the two prefixes is also blocked by the six far string pointers discussed below.
* InitApplication has a prior fragment proof with an extra 26-byte spare array. The spare is absent here. Three genuine WNDCLASS locals alone generated the correct 0138 frame in isolation, the old 011E in the first whole file and 0138 again in the final whole file. Intermediate edits to MAINWNDPROC moved it both ways with the same flags and InitApplication text. This supports the context sensitivity described by MSC7-M5. It does not isolate a particular heap allocation. No TMP or path tuning was used.

### Successful changes

* DoKeyDown uses signed cheatPosition, two-dimensional Cheats[][4] and post-increment on both shifted and unshifted key paths. MYTIMERFUNC tests inactivity explicitly in both throttled redraw expressions. DoMenuEntry now restarts the timer in each successful command arm. This places the shared SaveGame call in the push-zero arm with the forward branch from push-one at +01A9.
* MAINWNDPROC now uses direct window pointers and signed dimensions, restores the WM_SIZE and WM_MOVE default handling and ribbon update, and centers capture using two separately divided signed differences. WM_COMMAND breaks from each inner case, then returns one for handled commands and pop-up selection. WM_QUERYENDSESSION and WM_CLOSE retain their own quit logic. WM_GETMINMAXINFO explicitly forwards unhandled windows. The restored frame is 01E4, message is SI at +000B, and the final palette redraw spills its procedure pointer as in the target. The switch is transcribed directly in shell.py because no DOS window procedure has this ABI.
* For AboutDialog I checked the supplied SDK 3.10 INC/WINDOWS.H at lines 173, 1051?1066, 1376, 1487 and 1582. NULL expands to 0. The non-STRICT HDC, HRGN and HGDIOBJ are unsigned handles. CreateRectRgn takes four ints, SelectClipRgn takes HDC and HRGN, and DeleteObject takes HGDIOBJ and returns BOOL. The last GDI call is at +011A. MSClipEnd and win_SetColorFromObjNum precede the XOR at +012F. There is no call between that XOR and +013A. With signed line and unsigned pix and drawn, MSC uses OR DI,DI before signed JG and still moves the zero in AX to SI at +0141. All 419 AboutDialog instructions align and the complete intro member passes.

## PROVEN | Message exits and relocation evidence

The second pass is frozen under second_pass. Its shell object had 31 independently clean functions. This revision keeps those 31 and changes MAINWNDPROC from 1,687 to 1,705 aligned opcodes of 1,742. Its ordinary differences fall from 2,708 to 2,292. The case layout shifts most of the second half by two bytes, so this count includes many displaced instructions. The real and emulated final objects are identical. The direct member gate still rejects the shell.

Run `python -B build/workers/q-shell/cfg_check.py` after reproduction. CFG.json gives the original, second-pass and final branch destinations and jump tables for both residual functions. Its dispatch array covers every top-level message, including the default and the nested command and system-command exits. All coordinates here are hexadecimal relative to MAINWNDPROC. The window controls use a smaller source retaining the inline callees. That source reproduces the previous window's 2,708 ordinary differences and original first mismatch. Its InitApplication frame is context dependent and carries no proof. Only the complete source is used for the real verdict.

|Original block|Incoming cases and source choice|
|---|---|
|04C5 clears AX, then 04AB clears DX|Default sound notification, ribbon paint and the two canceled quit paths use a shared handled label. Timer, cursor, scroll, mouse motion, child activation, tracking, palette exceptions and MCI use their own zero returns. MCI also shares the sound caller cleanup at 0069.|
|04A8 sets AX to one|Successful quit, closing a child, inactive nonclient activation, handled commands and intercepted system commands. Inner command arms break to the shared successful return. Capture release jumps into the same win_Close as child close.|
|04AB clears DX after another low word|Mouse activation supplies two or three.|
|133E or intermediate pushes at 012D, 04CA, 091A, 0D2A, 1341, 1344 and 1347|Default fallback, ordinary paint fallback, activation, cursor, low-memory, keyboard and mouse button paths use the common forwarder. Movement, size, close exceptions, mouse/child activation, tracking, nonclient activation, command, scroll and palette exceptions have direct DefWindowProc expressions.|
|1352 preserves the returned DX:AX|PaintStuff, the saved system-command result, the signed palette count and the forwarded window result.|

The previous candidate emitted a local zero result after EndPaint. Now +03BE is JNE +043E, +043B jumps to +04C5, +04C7 jumps to +04AB and +050D jumps to +04A8, all as in the target. For deactivation the original JE at +06F5 reaches +0727. That bypasses the option changes but still checks lastActiveChild. The earlier guard incorrectly skipped that notification. The corrected C also restores music before effects in source, giving the original interleaved AX/CX stores in the activation path.

The control runs distinguish several causes. Changing only 0L to 0 or returning DefWindowProc directly or through a default result left the first mismatch unchanged. A common break to zero after the switch moved the zero block to +12AB. A single long result for all returns added 34 bytes to the span. The shared label for only sound, paint and the two quit paths selects the required predecessor. Grouping the client and capture rectangles before objectRect produces the original stack homes and the signed half-width and half-height operand order. The direct 50000UL test removes the earlier free-space union stores.

### Six public 16:16 pointers

Run `python -B build/workers/q-shell/pointer_check.py` for POINTERS.json. It checks every public against MAPSYM, the entire initialized DGROUP pool against the EXE, and each object's low word, high word, frame, target, displacement and NE site. The destination labels below identify the strings by purpose. The file records the exact contents.

|Pointer site|Public|OMF low word|Target in DGROUP|NE selector site|
|---|---|---:|---|---|
|8:8B26|_graphicsName|0036|10:0046|8:8B28|
|8:8B2A|_notEnoughMemoryStr|0039|10:0049|8:8B2C|
|8:8B2E|_usageStr|00B9|10:00C9|8:8B30|
|8:8B32|_configFileMissingStr|00EE|10:00FE|8:8B34|
|8:8B36|_configFileName|0110|10:0120|8:8B38|
|8:8B3A|_helpFileName|011B|10:012B|8:8B3C|

The OMF records are segment 5 SIMANT_DATA_GROUP, offsets 0, 4, 8, C, 10 and 14. All six are non-self-relative LOC=3, width 4, F1 group 1 DGROUP, T0 segment 2 _DATA, displacement zero, with initial high word zero. _DATA is placed at 10:0010. Adding this base gives the six literal offsets already present in the executable. The loader expects the selector alone at each field plus two. NE record 2 is nonadditive source type 2, width 2, internal segment 10, offset zero. The EXE high words are chain links. An additional type-3 NE relocation at the low word would be incorrect.

The declaration is a far character pointer stored in the based game-data segment. None of the six objects refers to a function or MakeProcInstance. A near pointer would lose the selector and four-byte stride. No declaration repair is indicated. In tools/library_match.py the LOC=3 path already accepts the correct low word and a type-2 selector at +2 once frame_ok passes. Ordinary frame eligibility covers F5 or matched external F2/T2. The group exception for F1/T0 LOC=3 only applies to independently inferred private FAR_DATA. These six public MAPSYM anchors place the named contribution directly, so no private evidence row exists. A narrow integration change could admit this form for a fully anchored named table only after proving the DGROUP membership, data placement, zero high halves, every offset and every nonadditive selector site exactly as above. No checker change was made. This issue is separate from the displaced code references that prevent strict CONST placement.

## HYPOTHESIS | Remaining first decisions and provenance

All 33 shell public offsets and spans agree. The independent check in diagnostic.py projects each function at its own SYM position, excludes OMF fields and checks bindings separately, including LINK-translated calls. It reports no ordinary difference or checked binding warning on 31 functions, including all 20 prior admissions and 11 of the 13 open ones. It cannot grant membership. codegen_diff uses the actual failed strict placement, so some raw differences also appear on otherwise clean bodies.

* _AdjustWndMinMax at 1:1A6E has 167/171 aligned opcodes, 457/457 bytes and the correct 002C frame. The first different byte at +00A4 is the JNE displacement to the unscaled-height reload. Target +0120 becomes +00EA. At +00E7 the target assigns DI from AX immediately after SI, and the height quotient jumps back there from +0103. MSC emits a jump from +00E7 to the assignment at +0107 after the division. Width, height and the max-size join at +0123 are otherwise consistent. The two division calls consequently miss the loader sites. The unresolved decision is which predecessor owns the common height assignment.
* MAINWNDPROC at 1:2930 has 1705/1742 aligned opcodes and 4953/4953 bytes plus one alignment byte. The first changed byte at +0016 is a dispatch displacement. The first instruction shape difference is now +0676. The original pushes DS and the active READY string offset, then jumps to the WinPrintf call at +074A in the deactivation arm. The draft carries a far string in AX to +0747, then saves DS and pushes the argument for the call at +074E. Direct calls at both ends caused MSC to place the shared call in the activation arm instead. At +0760 the original compares the two window handles against the parameter in memory. The inlined SetFancyCursor caches wParam in DI. The branch at +0808 also has the opposite fall-through and the DoNextWindow expansion at +0AAA tests DI instead of SI. Calls through the last palette enumeration are two bytes late. The target has two NOPs at +133C before the forwarder and the candidate reaches the forwarder directly. The source-order trials below test the placement of these two READY calls. The earlier label and break experiments are recorded in CFG.json and summarized above.
* Conservative steering disclosures for shell include the DoEvent context union, the HelpKeyDown cursor local, grouping ProcessPost work fields, and the redundant inactive predicate in both timer redraw arms. Repeated block externs select independent selector slots. The paired rectangle aggregate and its position control stack homes and expression evaluation order. The shared handled label controls zero-return ownership and the ready pointer puts the trace call after both branches. These last two spelling choices are steering for review. For intro, the unsigned pixel count and draw flag are consistent with their uses but were selected for zero reuse. Treat those declarations as steering on review. The ShowIntro signed character, divisor and remainder intermediates retain the previous provenance. There are no dummy buffers, object edits, assembler, pragmas, volatile stores or profile changes.

## NEGATIVE | Experiments and tool friction

* SDK handle changes alone, STRICT pointer handles, NULL, 0L, unsigned zero and near-pointer zero all retained CMP DI,AX in AboutDialog. Initializing before the internal calls changed the store order. Changing just drawn to unsigned failed, and changing just pix disturbed the homes. Using unsigned line without a cast lost signed JG. The delivered pair keeps the line and count signed.
* For AdjustWndMinMax, reversing the small-square condition, flattening the nested tests, inlining the area expression, scaling after the cast and spelling the width and height stores separately did not place the shared DI assignment correctly. The conditional and flattened forms still jump from +00E7 to +0107. Sinking the height assignment via the side variable moved the bypass to +011F, reversed the square copies and shortened the span by two bytes. Evaluating the max expressions twice increased the span to 482. For MAINWNDPROC, moving WM_QUERYENDSESSION alone, register declarations and changing only the paint else form did not resolve the shared zero return.
* The shell uses the complete SDK 3.10 WLIB/LIBW.LIB catalog for comparison. It supplies MAPVIRTUALKEY as KEYBOARD ordinal 131. The SDK 3.00 spelling was mixed case. All shell imports found in the older catalog resolve identically in 3.10. No aliases were added. The other units retain SDK 3.00.
* Shifted code references give conflicting CONST placement constraints. This propagates to the strict totals even in functions with individually correct selector uses. Six F1/T0 location-3 pointers in the named, public SIMANT_DATA_GROUP contribution also fail. The current library_match.py group-frame exception is for a private FAR_DATA table with independent private_far evidence. These six public symbols already anchor the table, so that exception does not apply. Independent verification found the right offsets and NE selector sites for all six. The supervisor should review a narrowly checked public-table rule separately. The matcher was used unchanged.
* A combined intro/session source lost word alignment after Malloc. The separated session object passes in full. An explicit second failed-save return instead of falling through to cancel changed MenuQuit by two bytes. Using the DOS 320-pixel path or hand-inlining the session windows would obscure the actual Windows differences.
* The menu's original speed comparison changed the first loop in all its expansions. Keeping BringWindowToTop under the swap guard displaced the remaining ProcMenu arms by six bytes. The target branches directly to the raise call.

## PROVEN | Shared-tail placement trials

Run `python -B build/workers/q-shell/tails.py` from the project root. This is a whole-unit experiment under the one explicit flag set above. The inputs are frozen in third_pass. ACTIVATION.json and MINMAX.json include the exact tested source portions, source hashes, public-offset check, initialized-data check, frames, ordinary differences and branch or call locations. No OMF editing or placement overrides were used. The two control sources reproduce the existing real-verified shell source. All other builds are emulator diagnostics. None improved the two controls while preserving previously proved bodies, public placements and private data. The delivered source, real object, strict result and RESULTS.json remain unchanged.

All code locations below are hexadecimal relative to the named function. Spans are decimal bytes through the next aligned public, including padding. The target bodies are 4,953 and 457 bytes, respectively. Differences are independent ordinary byte positions, including shifted code and branch displacements. They are diagnostic only.

### MAINWNDPROC | Application activation

This is message 001C, WM_ACTIVATEAPP. The original tests the full wParam against zero at +051A. A nonzero value reaches the activation log at +0523. A zero value jumps at +0520 to deactivation at +067E. At +0676 activation pushes DS and the active READY offset 0502. Its jump at +067A goes to +074A. The deactivation path clears activeAppFlag at +0740 and pushes DS and offset 0563 at +0746 before **falling through into WinPrintf at +074A**. This pins the desired owner independently of source order. The dispatch and branch evidence is in MAINWNDPROC.lst.

The log columns give the actual call instruction reached from each READY literal. The jump column identifies the transfer to shared code. Each switch uses zero for inactivity and default for every nonzero wParam. The pool column checks the entire 2,121-byte initialized contribution against the executable.

|Source structure|Active call|Inactive call|READY jump|Span|Pool|Differences|
|---|---|---|---|---:|---|---:|
|Original executable|074A|074A|067A ? 074A|4954|yes|0|
|Delivered far ready variable, one final call|074E|074E|0679 ? 0747, then load argument|4954|yes|2292|
|Direct calls, if wParam != 0 then active, else inactive|067A|067A|0752 ? 067A|4950|yes|2307|
|Direct calls, if wParam == 0 then inactive, else active|05EF|05EF|0751 ? 05EF|4950|no|2502|
|Direct calls, if !wParam then inactive, else active|05EF|05EF|0751 ? 05EF|4950|no|2502|
|Switch on wParam, case 0 first|067B|067B|0752 ? 067B|4950|no|2493|
|Switch on wParam, default first|067B|067B|0752 ? 067B|4950|yes|2493|
|Two independent tests, active then inactive|067A|0757|Separate calls|4964|yes|2335|
|Two independent tests, inactive then active|0757|05EF|Separate calls|4964|no|2505|
|Active first with early break, then inactive|067A|067A|0752 ? 067A|4950|yes|2307|
|Inactive first with early break, then active|05EF|05EF|0751 ? 05EF|4950|no|2502|

**NEGATIVE.** Neither ordering of the direct if/else produced the forward jump. Each kept the call in the first emitted arm. The two switch spellings both emitted activation first and shared its call. Spelling inactivity first reversed the strings even when the code order was unchanged. For example, the inactive-first switch puts the active READY string at 0565 and the inactive one at 0502. The independent tests repeated the condition and kept two calls. Inactive then active also regressed InitApplication to an 011E frame. All other rows retained its 0138 frame. The proposed last-source-arm rule does not predict these builds.

### _AdjustWndMinMax | Square and constrained dimensions

The square fits when side is at most both dimensions. Otherwise the height quotient applies when height exceeds width, and the width quotient applies in the other case. The separate quotient tests save the original comparison in a local named tall. This preserves the choice even if the first quotient changes a dimension. The max clamps compare each dimension with the current outer window extent. The delivered stores use the two max expressions for X then Y.

The bypass column gives the destination when the display or area test leaves both dimensions unchanged. The division column shows both signed long division calls in machine order. The height column describes the constrained height result, separate from the reload of the unscaled height. S denotes the square arm, H the height quotient and W the width quotient.

|Source structure|Bypass|Division calls|Square and height placement|Span|Differences|
|---|---|---|---|---:|---:|
|Original executable|0120|00FE, 0114|S falls into DI at 00E7, H jumps back from 0103|458|0|
|Delivered H/W then S, chained width = height = side|00EA|0102, 011A|S jumps from 00E7 to H at 0107|458|56|
|S first, else H/W|00EA|0102, 011A|Same forward jump to 0107|458|56|
|W/H then S|011F|00FF, 0117|S stores BP?8 at 00E5, H stores BP?8 at 011C|456|190|
|S first, else W/H|011F|00FF, 0117|Same two stack stores|456|190|
|Two independent quotient tests H then W, else S|012E|010D, 0125|S stores BP?8 at 00E8, H stores BP?8 at 0112|470|241|
|Two independent quotient tests W then H, else S|013E|011A, 0136|S stores BP?A at 00EE, H stores BP?A at 013B|488|259|
|S first, else two independent H then W tests|012E|010D, 0125|Same BP?8 stores at 00E8 and 0112|470|241|
|Separate outer clamps and stores, X then Y|00EA|0102, 011A|S still jumps to H at 0107|472|192|
|Separate outer clamps and stores, Y then X|00EA|0102, 011A|S still jumps to H at 0107|464|190|
|Reverse only the two max expression stores, Y then X|00EA|0102, 011A|S still jumps to H at 0107|458|68|
|Both outer clamp tests before either pair of stores|00EA|0102, 011A|S still jumps to H at 0107|464|191|
|Split square assignments, width then height|00EC|0104, 011C|Separate DI copies at 00E5 and 0109|460|187|
|Split square assignments, height then width|00EA|0102, 011A|S still jumps to H at 0107|458|56|

**NEGATIVE.** Reversing the square and constrained cases leaves the same placement. Swapping the quotient order eliminates the shared DI assignment and spills height. The independent quotient tests also reduce InitApplication's frame to 011E. All explicit outer-clamp variants leave the 00E7 forward jump intact. For the earlier conditional, sink and duplicate-max controls see CFG.json.

**HYPOTHESIS.** The most informative next step is a read-only trace of MSC's block ordering before and after the common-tail optimization on the small AdjustWndMinMax control. The open question is when the bypass reload is inserted between the square arm and the division arms. Its position and the direction of reuse change together. Neither the two high-level arm orders nor the order of the later clamps explains that insertion.
