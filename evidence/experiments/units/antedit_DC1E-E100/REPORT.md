# q-edmisc - ANTEDIT_MODULE

## PROVEN

Stock Microsoft C/C++ 7.00 and c2_emu produced identical raw objects for all four final sources. Three strict members cover 33 public functions, including 11 previously open functions totalling 5,955 unpadded bytes. All 22 previously admitted functions in those three members still pass. The main map also contains four private functions. The save/load object remains unaccepted. Nothing was published.

| Unit | Segment 3, end exclusive | Prior admitted / open | Strict public / open now | Code bytes | Literal bytes | Semantic fixups | Opcodes |
|---|---|---|---|---|---|---|---|
| save_load | 8E56..A4BC | 5 / 7 | 5 prior / 7 | 5,732 of 5,734 | no strict count | no strict count | 2,135 / 2,187 raw |
| map_window | C19A..DC1E | 11 / 5 | 16 / 0 | 6,788 | 4,949 / 4,949 | 803 / 803 | 2,358 / 2,358 |
| minimap | DC1E..E9EA | 5 / 3 | 8 / 0 | 3,532 | 2,508 / 2,508 | 379 / 379 | 1,231 / 1,231 |
| editor_menus | 675E..6EE2 | 6 / 3 | 9 / 0 | 1,924 | 1,507 / 1,507 | 183 / 183 | 696 / 696 |

The three passing results are STRONGLY_SUPPORTED_MEMBER, with zero issues, scaffolds or stand-ins. They include 86 verified LINK translations. Private placement is inferred. Strict coverage comes from the full object comparison. Prior status comes from recipes() at reproduction time. Remaining open counts assume the supervisor integrates the three passing members.

### Reproduce

Run from the Win16 repository root with the read-only DOS checkout at D:/Prog/simant_recon.

~~~powershell
python -B build/workers/q-edmisc/generate.py
python -B build/workers/q-edmisc/reproduce.py
~~~

Both scripts accept unit stems. The second regenerates the sources, checks the toolchain lock, builds each source as INPUT.C in an isolated Windows 3.1 DOSBox-X session, compares the raw objects with emulated passes, scores via omf.parse and library_match.compare_member, and writes RESULTS.json. Use --emu for iteration without replacing RESULTS.json. The only driver command, following the UPDATE, was `CAPCL /c /FoOUTPUT.OBJ /AL /G2 /Gs /Oegilwz /Ob2 /GA /NTANTEDIT_MODULE INPUT.C`. The pass arguments follow i-flags. There was no flag search. I confirmed the expanded final objects after identifying omitted private data in an initial stock check. Each final object was compiled once by stock CL.

The generator uses the DOS ui sources and constants, admitted Win16 neighbours and the indicated Win16-only declarations and bindings. It expands DOS IDs locally, removes DOS headers and fastcall conventions, and uses far C functions, Win16 Pascal imports, near DGROUP and evidenced far or based data. Source ordering matters to /Ob2 and static data order. RESULTS.json records both hashes and every function's global setting, offsets, sizes, prior status, opcode comparison and first differences. Offsets in function rows are original segment offsets, while offsets under settings.global are relative to the object. Per-function codegen_diff uses a separate SYM view with the four known private entries only for map diagnostics. The strict matcher always receives the original parsed SYM.

## save_load

**PROVEN.** RULED_OUT_MEMBER. The 12 publics from _UpdateListBox through _ClearLastFileName include the two exported dialogs. The seven open functions account for 4,840 bytes. All offsets agree through _SaveGame. _ClearLastFileName starts two bytes early. Stock and emulated SHA-256 is `9ab4b12a2e0f0ebc95485627148ffa2108a85a1d86675cfdb8218364a5fa6646`.

**STRONG.** The Win16 dialog, file selection and game state routines share the file buffers and selector pool. The entire public version directory spans 0008:9390..9F20, immediately before _yardBalloon. This overlaps **data_30_version_directory-77a30717f8.c**. Do not count both. Version text and strings span 000A:16AE..1886, CONST spans C170..C196. The exact subdivision of private character buffers is a hypothesis. References identify selected at 93A0, directory at 94A0, last name at 9520, the record array at 9570 and pattern at 9F10. The version pointer and following zero words are represented as four pointer slots. The date and time are the original literal version string. The DOS 307 records and terminator fit exactly, with the original HistGraphColors + 20 bound to HistButtStates.

### DOS delta and inlining

- Replace DOS directory and floppy UI with Win16 list sorting, path splitting, wildcard navigation and exported OpenDlg and SaveAsDlg. Use Win16-only UpdateListBox bindings, the admitted SeparateFile and the common dialog structure from the FileSelect draft. Store the buffers, table and pattern together as ordinary far data. Use the symbol-backed public versionStr for the data anchor.
- Resolve COMMDLG dynamically, populate the file record, use separate load and save titles, flags and procedures. The fallback runs the dialog instances, sanitizes and truncates 8.3 names, adds the directory and asks before replacement. The open branch jumps to success. Save can fall through on success. This keeps both validation sequences.
- Use the admitted SpecialTutorialInit for basename/title, tutorial generation, init, seed and message. Keep the DOS pre-load reset. After rebuilding Life, write the point for the active plane, conditionally center, refresh queen mode and return success. LoadGame uses a save prompt loop, the tutorial shortcut, Win16 handle calls, error reporting, menu refresh, pause and song handling.
- SaveGame uses an optional previous name, a drive-letter conversion, _dos_getdiskfree, an unsigned size sum and long space calculation, Win16 open/create/write/close, unlink on error, and Win16 messages. Add ClearLastFileName. Win16 _lwrite is unsigned. The two list dialogs expand ChangeDirectory once and twice respectively. ChangeDirectory expands SeparateFile, including in both dialogs. LoadGame expands SpecialTutorialInit and DoPreLoadInits. FileSelect, SaveGame, UpdateListBox and DoLoadInitializations remain calls. No intentional steering in this candidate.

### Blockers and negative results

**PROVEN.** At _SaveGame +0080 (0003:A2BE) the original reloads AX from BX before subtracting 32. The candidate still has the sign-extended character in AX and omits that MOV. The earlier displacements at A2AB and A2BD shrink by two. The suffix agrees when inspected separately. _ClearLastFileName has the right 11-byte body at its own anchor and the wrong position in the member. All other functions, including the five previously admitted bodies, show no independent range differences. They cannot earn member credit while placements conflict.

**NEGATIVE.** Changing only pattern to far separates the buffers and disturbs FileSelect. Declaring all five private objects based on one named segment instead saves an unwanted selector load at _UpdateListBox +0054 and changes DS setup at _LoadGame +018A. Ordinary far storage for the group fixes both. Symmetric success tests merge a 32-byte FileSelect tail. Explicit if/else, integer width changes and equivalent toupper arithmetic did not restore the drive reload. A separate letter local or inline helper moves the character to SI and changes the spill and argument setup. A toupper call remains external.

**Diagnostic scope.** The independent range report checks every OMF target at its own proposed anchor, comparing the SaveGame suffix separately after the deficit. It finds no target differences among 726 fixups, including all 307 record pointers. It does not validate all frame rules or substitute for strict proof. With inconsistent public anchors the stock matcher stops before normalization, so raw opcode differences also include LINK calls. The JSON diagnostic is explicitly separate from the verdict.

### Drive conversion follow-up

**PROVEN.** The DOS build report identifies S09:35F5 as U017.OBJ under build/current/dos/objects in simant_recon. I read it with that project's OmfReader. Its _SaveGame occupies U017_TEXT 0188..03C6. It opens the file directly and has neither a ctype fixup nor a disk-free call. The single __ctype fixup in the code at 0A1F belongs to FileSelect's isalnum key filter. DOS FileSelect loads the saved drive letter at 040E, subtracts 0040 at 0411 and calls file_drive_current_directory at 0415. This supports subtracting '@' from the drive letter. Case folding before a disk-free call is specific to the Win16 port.

**STRONG.** Neither q-dialogs nor p-editview contains a drive conversion. No other admitted drive-letter idiom turned up in src/recovered. In the actual Win16 code the nearest comparisons are DoKeyDown's repeated MapVirtualKey calls (segment 1, table offset operands 12B4 and 139C), FileSelect's isalnum test (segment 3, 9B22) and win_PrintStyleTextInRect's in-place uppercase edit (segment 4, 55DD). The q-controls/q-shell code repeats the argument on both macro arms. The q-misc code tests (_ctype + 1)[buf[idx]] and subtracts 32 from the byte. Neither offers an admitted example of the word reload. At 3:A2B9 the operand is AD33, one byte beyond both SYM names __ctype and __ctype_. The original sign-extends the character and indexes with BX.

**PROVEN.** I unpacked C:/tools/microsoft-c-7.00/INCLUDE/CTYPE.H$ and DOS.H$ using the repository unpacker. CTYPE.H declares an unsigned byte table in near memory. Under the driver's -Ze configuration, the non-ANSI toupper macro tests the lower-case bit via (_ctype+1)[c], then selects c - 'a' + 'A' or c. The original CTYPE.H compiled in memory with the global flags gives the same complete ANTEDIT_MODULE bytes as the delivered local macro definitions. Forcing (toupper)(c) preserves an external call even with /Oi, giving 606 bytes. DOS.H declares an unsigned cdecl result, an unsigned drive and a pointer to four unsigned words. The generator now uses that declaration and passes the macro expression directly. There is no need to invent a drive local to obtain the BP-2 word.

**PROVEN.** Run `python -B build/workers/q-edmisc/drive_probe.py` after reproduction. It traces the whole unit through the unmodified compiler in memory, checks its object against save_load.obj, unpacks the real header in a temporary directory, tests the named controls and writes drive_probe.json. There is no source search. The C3 addresses below are for the hash in that file. The hooks read C3 operand and register records without changing compiler state.

1. C2's PR stream requests a word reload from BP-00DE into AX on the lowercase path. The equivalent false arm requests the same spill. The compiled result is stored at BP-2 before computing the drive number.
2. On the first C33216 register pass at 421950, AX (reg0) is equivalent to BX (reg3). BX also names the spill. At 421F25 C3 replaces the lowercase reload's memory operand with BX. This creates the exact MOV AX,BX that the target retains.
3. On the second walk the same instruction already has BX as its source. C3 still knows that AX equals BX across the direct byte TEST and JE. The equivalence test at 422891 succeeds and the call at 42289E removes the instruction. In the other arm AX has been changed by the subtraction on the alternate path, so the reload survives. This narrows the cause to C3 copy elimination after C2 has made the expected spill.

**NEGATIVE.** An unsigned result local, an explicitly promoted input, an unsigned word index and the exact header arithmetic all retained the same 624-byte shape. A byte result changed the stack home and inserted another sign extension. A separate input character forced a byte spill. An integer input variable favoured SI and LEA. Reversing the condition allowed further branch folding. The same loss occurred with just the save routine and its declarations, so prior dialogs are not necessary to trigger it.

**Diagnostic control only.** Comparing islower(name[0]) > 0 restores the copy because the generated MOV AL and AND destroy the prior AX value. Its 626-byte body aligns all twelve public offsets, but differs beginning at +0079, replacing the memory TEST and losing the alignment NOP at +0087. It scores NO_COMPLETE_MATCH with 6,816/6,832 literals and 725/726 fixups. All eleven other functions have empty aligned differences, including every prior admission. All 399 code and 19 CONST fixups pass. This control is not the delivered candidate.

### DGROUP pointer frame

**PROVEN tool gap.** The control isolates the one unsupported fixup in INPUT6_DATA at offset 0, anchored by _versionStr at 0008:9390. It is an absolute four-byte OMF location type 3 (16:16 pointer), F1 group index 1 DGROUP, T0 SEGDEF index 2 _DATA, displacement zero. SEGDEF 2 is a member of that group. The checker already resolves the target to 000A:16AE. The original word at 0008:9390 is 16AE and its following word at 9392 has a non-additive NE source type 2 selector relocation to segment 10. Thus both the offset and selector have direct evidence. A plain literal, a named static near array and explicit _DATA storage all give this F1/T0 frame. The source property is near storage for the version text with a far pointer in the version table. Changing the string to far would move data out of its observed group.

The general frame_ok rule in tools/library_match.py accepts F5 or a matching external frame. Its DGROUP exception covers type 2 selectors. The recently added type 3 exception is restricted to segments independently inferred through far_evidence. Here the public _versionStr already places segment 6 during the anchor pass, so it never enters that inference path. The far-pointer comparison therefore rejects this otherwise resolved target as unsupported or unresolved target/frame. Its uncovered selector and four unmatched literal bytes are secondary effects. No tools were edited or checks bypassed.

**HYPOTHESIS.** The next code experiment should examine whether a real source context can delay BX substitution until the last register pass while retaining the direct TEST. Changing just the signedness or the macro spelling has been ruled out in the tested cases. The supervisor can separately use the positive-mask control as a regression case for independently anchored F1/T0 DGROUP pointers, including rejection of wrong group membership, nonzero selector words, wrong offsets and wrong or additive NE relocations.

## map_window

**PROVEN.** _DeinitMapFunctions through _Mini_DrawMapI plus the final private renderer. The three private near colour functions start at C854, C93E and CA66. The private far renderer starts at D7A0. _DATA occupies 000A:1992..1A33 and CONST C1E0..C218. The five newly exact publics are _DrawMap, _win_DrawMapWindow, _DrawMapSpider, _DrawMapFoot and _Mini_DrawMapI. Stock and emulated SHA-256 is `43a00e3a9ef0493ad4a57930a41f76f0720fc3e4426ad348b5f66dcf036eca98`.

### STRONG - DOS delta and inlining

- Merge the main DOS map file with Mini_DrawMapI from DOS minimap. Keep surface, scent and nest helpers in order. Define the private renderer before DrawMap to preserve the string order. MSC emits it last. The renderer and minimap draw share the same private generation helpers.
- Use near map state and handles where evidenced, near Life and Map grids and palette tables, far map points, rectangles, scales, multiplier, generated handles and pheromones. Keep DOS array dimensions. Use Win16 handle locks and unsigned memory handles. Use the admitted InitMapFunctions for allocation, scale 4 and colour/mono table callbacks. Keep the empty DeinitMapFunctions, OpenMapWindow and cursor routines with the Win16 rectangle and point layout.
- Dispatch on the event message. Hide and restore the spider around the trail transition. Add the admitted ProcMapRibbonEvent for ribbon commands, menus, bookmarks, scents and health selections. MapToYellowAnt checks Ctrl and Shift with GetAsyncKeyState, tests the object midpoint for ant side, and otherwise adds food or goes to the player.
- Replace DOS colour loops with GenOverMap and GenNestMap using near grid pointers and converted palettes. Retain the previous-image copy on a mode change. Use four-bit scent scaling and ConvColor(11) for the colour background. DrawMapData prints population and draws health, population bars and warning ticks on the clipped ribbon. AllocateMapBuffer computes the Windows bitmap size plus 32.
- Render to the locked bottom-up map bitmap. Allocate row and image buffers, invalidate the nest margins, compare and copy changed rows, select mono or colour conversion and invalidate each changed row. Keep the service-song calls, spider and foot overlays, force flags and unlocks. DrawMap invalidates four cursor edges, updates the window and draws ribbon data. The paint callback checks the update region, fills nest margins, paints either bitmap format and restores the cursor.
- DrawMapSpider and DrawMapFoot use fourfold coordinates, bitmap-to-buffer drawing, returned extents and invalidation. The latter handles the mower separately, and retains the observed early return after the lock when FootHere is clear. Use distinct rectangles and reuse x as the DOS loop bound. Mini_DrawMapI generates surface or nest rows, clips the borders, packs 64 bottom-up rows in a temporary bitmap, then paints and releases it. Its DOS row count local matters to the frame.
- /Ob2 expands MapToYellowAnt in ProcMapEvent, the cursor pair in ToggleMapCursor and win_DrawMapWindow, and AllocateMapBuffer in the renderer. DrawMap still calls the renderer and DrawMapData. The renderer still calls both overlays. The three private near generators remain out of line.

**NEGATIVE.** Moving MapPnt after the scales changes repeated cursor code and therefore the paint and toggle offsets. Flattening the DOS p and q pointers changes the surface frame. A direct pointer in DrawMapSpider competes with x for DI, even when reusing the later scan pointer. The allocator trace favours the pointer over x.

**Steering.** Treat the map unit as EXACT_STEERED for source provenance. DrawMapSpider carries the locked far pointer through a long to avoid allocating its offset to DI and casts back for the draw. The outer mapBuf check before the already guarded AllocateMapBuffer preserves the renderer's test and load shape. Both are code-neutral with respect to the intended behaviour. The long arithmetic in the renderer itself implements the observed full-width address calculation.

## minimap

**PROVEN.** _MapToolsMenu through _ToggleMiniMapCursor. The open publics _RibbonToolsMenu, _MapAreaEvent and _OpenMiniMapWin all match. _DATA 000A:1A34..1A46 contains mmapCursorState and the eight DOS subMenus words. CONST C218..C238 follows the main map pool directly. Stock and emulated SHA-256 is `cd222ecc4425d01f9ddf0c22e89ee06815af9fbb269df2470ec42b0af57205e1`.

### STRONG - DOS delta and inlining

- Mini_DrawMapI belongs to the preceding Win16 unit. Bind the near player coordinates, type, direction, planes, tile and viewport dimensions, display type, window arrays and cursor state. Use far mode, scale, rectangle and point data. The event places h/v at 8/10.
- MapToolsMenu initializes the yellow ant after clearing Life, uses a far title argument and adds per-window clipping. RibbonToolsMenu selects its object by display type, uses menu row zero and layer -2, updates Edit then Map without the colour calls, sets the ribbon button images and clears selection.
- Replace the DOS modifier trace and test in MapAreaEvent with the Shift key state, correct nest coordinates and reject out-of-range clicks. Convert back to Edit pixels when forwarding. Clip cursor updates, use CenterEdit's result and OptionStates[0] for redraw timing, convert screen points to client coordinates and retain double-click handling.
- Mini_MakeTable selects the two mono converters for display 9 and the colour converter for 10. OpenMiniMapWin takes left and top, captures the mouse, converts points, releases before yard transfer, preserves pause state, handles drag and client/outside clicks, and flushes events on exit. Draw and erase clip the minimap outline. Both expand into ToggleMiniMapCursor and OpenMiniMapWin. Calls to the main map and to Mini_DrawMapI cross the unit boundary.
- No intentional steering. Declaring the event before the point fixes the two drag comparisons. Swapping the expressions alone left four stack operand bytes wrong.

## editor_menus

**PROVEN.** _EditScentMenu through _DoTab. _EditToolsMenu, _win_DrawExamineWindow and _DoHealthSetY are the three newly exact publics. _DATA 000A:1B7E..1BBC contains the DOS toolMenus, debug text and command arrays. CONST C238..C256 and _BSS CB6C..CB72 account for 15 selectors and the three magnifier coordinates. The next function, _DoExpMenu, has its own DOS experiment_menu.c, a new CurExpTool selector at C258, and openSub immediately after this unit. Stock and emulated SHA-256 is `1bddb939b5a55b0ff5adabd63202f74d7351b9c1a56dbacc5372e417f795be9b`.

### STRONG - DOS delta and inlining

- Pass the scent object's right edge plus two and its top into the proximity menu. EditToolsMenu chooses the ribbon or Edit rectangle, initializes the yellow ant, takes a single title pointer, tests whether each target window is open and clips icon draws. SetExpTool expands at both calls, eliminating the self-assignment.
- Split DOS MagnifyMenu at the painting boundary. The new draw callback checks flag 2, reads the saved tile and plane, then uses the original Life, caste, list, mode and load logic. Near Life grids retain their DOS dimensions. The three list arrays share SIMANT_DATA_GROUP. MagnifyMenu retains the empty-tile check and coordinate math. Use the admitted Windows positioning, capture, focus, redraw and cleanup sequence, with three private near state words.
- AntMenu keeps the DOS command tables and menu-placement calculation. Replace the recruit modifier with Shift, remove the DOS spider laser shortcut and use the Win16 event. Both health handlers take the object number, select vertical or horizontal percentage and omit UpdateEdit. DoTab retains its DOS choice.
- **HYPOTHESIS and steering disclosure.** The DOS placement calculation is real source evidence, but its final coordinates are unused. The Win16 point local in place of separate x/y gives the required eight-byte frame and BP-8 mode pointer. The far EditColumns and EditRows bindings account for two otherwise unused segment-9 selector words C24E/C250. The emitted code cannot distinguish the historical names behind those two selector words. Treat this representation conservatively as steered. No added dummy computation is needed.
- **NEGATIVE.** Dropping the DOS placement logic loses both selectors and four frame bytes. Keeping two scalar coordinates gives a six-byte frame. Reusing the earlier scaffold's manual mode slot is unnecessary.

## Integration

The supervisor can integrate the three strict sources independently. Check existing data claims against the reported contributions, particularly the two menu tables and the save directory. The private map labels in the diagnostic view have no public SYM entries. The save/load output remains a worker candidate only. No global proof, ledger, source, tool or DOS file was changed.

