# ANTEDIT_MODULE port | p-editview

## PROVEN

**STRONGLY_SUPPORTED_MEMBER** for the complete 0003:0000..675E member, end exclusive. All 42 public offsets and bodies agree, including 30 previously admitted and 12 open functions. The four private bodies agree. There are 26,462 bytes of code, 19,609/19,609 compared literal bytes across contributions, 3,160/3,160 semantic fixups and 179 LINK translations. No issues, scaffolds, stand-ins or object edits. This worker has not published the unit. The supervisor should verify and integrate it as EXACT_STEERED.

The only current command line is `/AL /G2 /Gs /Oegilwz /Ob2 /GA /NTANTEDIT_MODULE`. Source check passed. The unmodified 44,671-byte OMF from the real compiler equals the emulated OMF byte for byte.

| File | SHA-256 |
|---|---|
| antedit.c | 8f0cbcbf5d54ea5ec4d5d5ad21266d3a074373392d78b3a01d6df96c210f5a22 |
| c2_emu object | 030979b41e8b3fdb3f2e485ef54c9ea4b61284ab3d6b77c613f3b9735f91b5ed |
| MSC 7.00 msc4.obj | 030979b41e8b3fdb3f2e485ef54c9ea4b61284ab3d6b77c613f3b9735f91b5ed |

From the Win16 root in PowerShell, run `$env:SIMANTW_WORKER='p-editview'` and then `python -B build/workers/p-editview/reproduce.py`. This regenerates antedit.c, verifies the toolchain lock, compares the pre-fix control and final unit in memory under the same explicit flags, confirms the final object once in private DOSBox and writes RESULTS.json. Historical controls remain under matrix, including the previous per-public results. The supplemental trace can be repeated with `python -B build/workers/p-editview/trace_store.py`. It observes the original compiler without changing its code or data, checks both objects again and writes trace_store.json.

### Resolution of the two missing stores

The first remeasurement used matrix/typed.c unchanged with the exact explicit flags. ga.obj had SHA-256 3c31c85218cc9c393260f4958701b03fe572442537eef141d450a02a81cff45e and 26,454 code bytes. There were 40 clean public spans. _win_EditChanged lacked the five-byte write of 64 to BP-2 at 0DB6. _CenterEdit's first differing branch at 1656 skipped the corresponding missing store at 1658. One extra NOP in each switch reduced the net deficit to four bytes each. The same addresses and instruction differences had been observed without /GA. Neither caller reads BP-2. The final functions are 458 bytes with 150/150 opcodes and 180 bytes with 67/67 respectively.

The DOS object in D:/Prog/simant_recon/build/current/dos/objects/U053.OBJ has SHA-256 e97da6c188d168dd596fcb1fbbcf59bc37f77069b8c30a40e9f7c51bf28c638f. dos_compare.py reads the individual PUBDEF and LEDATA records because the Win16 OMF reader rejects overlaps elsewhere in that object. The DOS calls at 0E5D..0E60 and 1002..1005 are PUSH CS and CALL with no argument setup for BoundEditPosition. In the second caller the two arguments to the preceding scroll call have already been popped. The DOS helper at 0F1E uses an immediate 64 for the Y comparison and subtraction at 0FA3 and 0FA8, with no BP-2 store. See dos_compare.txt. The Win16 standalone function at 15B4 likewise has no frame, compares at 1610 and loads 64 at 1615. It matches 107 bytes and 38/38 opcodes. The helper is void with no parameters in both versions. Its original DOS code survives with only the global name substitutions.

The intermediate PR stream from C2 contains the store in all three inlined copies, on both sources. The distinction arises in C3. C33216 at 4115DB..4115F8 enables tracking for negative local offsets read from the function records. At 4243C5..4243DC a flag at 449BA0 gates the final cleanup at 424FF8. The call at 425065 removes the recorded instruction. trace_store.py follows the instruction node from PR decoding at 411425 to the deletion site. The values below come from the full unit and are independently checked against each saved object. The tracking length at 444080 is an internal table count, distinct from ENTER size.

| Caller | Control PR offset | Final PR offset | Tracking length before / after | Deleted before / after |
|---|---:|---:|---:|---|
| _win_EditChanged | 11107 | 11063 | 22 / 0 | yes / no |
| _CenterEdit | 18380 | 18317 | 14 / 0 | yes / no |
| UpdateEditBuffers | 19713 | 19650 | 22 / 22 | yes / yes |

The original control has negative local records for h and w in win_EditChanged and for the scroll function pointer in CenterEdit, even though the optimizer removes their actual stack accesses. Moving resize logic to a shared near ResizeEdit and coordinate adjustment to ScrollToCenter removes those negative records from the two caller headers. The anonymous inline ylimit store remains in C2. UpdateEditBuffers still has its own local record and still loses the store. Its code remains exact. A variant that split only geometry calculation gave the right two public sizes but prevented the nested expansion of ClearEditDeltaTables and cost 240 bytes. Sharing ResizeEdit between the public entry and the buffer path restores all four contexts. No argument conversion, address escape, global write or Win16-only bounds statement was needed.

### Historical flag controls

The following four builds and the one-axis matrix concern the earlier sources only. They are retained for the project-wide flag investigation. The original measurements used the DrawLegs profile `/AL /G2 /Gs /Oegilw /NTANTEDIT_MODULE`. The real compiler and emulator agreed on msc0.obj through msc3.obj. See matrix/RESULTS-oz.json for their per-public diagnostics.

| Build | OMF bytes | Code bytes | OMF fixups | Clean public spans | Real and emulated SHA-256 |
|---|---:|---:|---:|---:|---|
| Profile | 40619 | 23326 | 2780 | 16/42 | 61f912e61302c722dd0561eb22a87c9499553abe22951537c98af7cd64ea0447 |
| /Ob1 | 40619 | 23326 | 2780 | 16/42 | 61f912e61302c722dd0561eb22a87c9499553abe22951537c98af7cd64ea0447 |
| /Ob2 | 44675 | 26444 | 3169 | 37/42 | 3e74b72b674bfa3dd9637a490c1d5ecd249d210adfadeb2dcef32a666e84b9aa |
| /Ob2 /Oz | 44651 | 26454 | 3160 | 40/42 | d9bd4d50114ad91a192b122ad4b73e73b17a80ba053f739df8cd70d14612c979 |

### Measured effect of /Oz

Restoring the last delivered file reproduced SHA-256 `db089886eab954b8e540c7c2266d930718272990cf19a5356addc0028cd09680`. On this source, /Ob2 /Oz yields 26,404 code bytes and 39 clean public spans. The only differing bodies are _LoadTiles (-50), _win_EditChanged (-4) and _CenterEdit (-4). The supervisor's 26,444 to 26,454 result uses the subsequent signed offset conversion. That file has SHA-256 `ff76e5d5769d8c452bf48422f9e1df95df3f81ff5c9c16167c1968675cddcd79`. Both files were measured separately. No drawing or bounds changes were retained after the last delivery.

On both sources adding /Oz fixes the following together, with no loss of clean functions.

- _DrawSpider stays 1,402 bytes. Its frame becomes 0x2E, the second upper row limit moves before the outer loop, and the life-cache segment choice agrees.
- _DrawBalloons grows from 887 to 897 bytes. Its frame becomes 0x48. The addresses of both MapPnt members are saved at 57F0, and the cell and column counts move to the outer loop at 5A6E. All ten calls, including the bitmap transfers and InvalidateRect, already matched in order.
- PutLifeAndTile stays 864 bytes. Initialization of the mask row moves from 65AA to 6593, ahead of the destination pointer. _DoEditScrollLine also agrees once the resolved near call spans the correct number of bytes.

### One-axis controls

The matrix holds /Ob2 and uses /Oz in both columns of source results. The A source is the restored delivery, B is the typed pre-fix control. Each count of agreeing publics is the read-only local diagnostic. The next column counts public starts that equal SYM. L, W, C are signed padded span deltas for LoadTiles, win_EditChanged and CenterEdit. The three other columns cover the drawing functions on B. A zero followed by a star means equal size with different instructions. Regressions count public spans lost against the same source's reference. No axis improved a remaining function without losing an existing match.

| Change from /Oegilwz | A bytes | A agree | A starts | A L/W/C | B bytes | B agree | B starts | B L/W/C | Spider | Balloons | PutLife | Lost A/B |
|---|---:|---:|---:|---|---:|---:|---:|---|---:|---:|---:|---|
| Reference | 26404 | 39 | 4 | -50/-4/-4 | 26454 | 40 | 7 | 0/-4/-4 | 0 | 0 | 0 | 0/0 |
| Add a | 26404 | 39 | 4 | -50/-4/-4 | 26454 | 40 | 7 | 0/-4/-4 | 0 | 0 | 0 | 0/0 |
| Add c | 26404 | 39 | 4 | -50/-4/-4 | 26454 | 40 | 7 | 0/-4/-4 | 0 | 0 | 0 | 0/0 |
| Remove g | 26422 | 23 | 2 | -66/-6/-4 | 26472 | 23 | 2 | -16/-6/-4 | +18 | -4 | 0* | 16/17 |
| Remove i | 26180 | 34 | 4 | -204/-10/-4 | 26230 | 34 | 4 | -154/-10/-4 | 0 | 0 | 0 | 5/6 |
| Remove l | 26216 | 33 | 2 | +4/-4/-4 | 26260 | 33 | 2 | +48/-4/-4 | -64 | -66 | -24 | 6/7 |
| Add n before z | 26404 | 39 | 4 | -50/-4/-4 | 26454 | 40 | 7 | 0/-4/-4 | 0 | 0 | 0 | 0/0 |
| Add n after z | 26394 | 36 | 4 | -50/-4/-4 | 26444 | 37 | 7 | 0/-4/-4 | 0* | -10 | 0* | 3/3 |
| Remove e | 27378 | 10 | 1 | -50/+20/+12 | 27372 | 10 | 1 | -56/+20/+12 | +32 | +6 | +36 | 29/30 |
| Remove w | 26364 | 27 | 2 | -76/-4/-4 | 26414 | 27 | 2 | -26/-4/-4 | -26 | -14 | -4 | 12/13 |
| Replace with /Ox /Oz | 26364 | 27 | 2 | -76/-4/-4 | 26414 | 27 | 2 | -26/-4/-4 | -26 | -14 | -4 | 12/13 |
| Add /Gy | 26404 | 39 | n/a | -50/-4/-4 | 26454 | 40 | n/a | 0/-4/-4 | 0 | 0 | 0 | 0/0 |
| Replace w with a | 26372 | 37 | 4 | -76/-4/-4 | 26422 | 37 | 4 | -26/-4/-4 | 0 | -6 | 0 | 2/3 |

The driver trace in matrix_passes.txt was captured on a tiny separate input with capture.py using the CL pass selection switches. All matrix unit builds use c2_emu in memory. The driver supplies -Oc by default. Explicit c leaves the commands unchanged. The attempted c- spelling warns D4002 and is excluded. The last of n and z wins. /Oz drops -On and passes -Oz to C1 and C2. Appending -Oz only to C2 with -On still present failed to reproduce the real driver. The n-after-z control therefore measures the reversal to /On. /Gy emits 46 COMDAT bodies. The strict reader rejects record CA. gy.py separately checks the original COMDAT bodies and named fixups against the corresponding non-Gy build, accounting for function-relative references. Their payload sizes are 26,384 and 26,434, with 20 bytes of word alignment shown in the table. They have no single placed public table. The first matrix had no prologue differences. The later explicit /GA control is recorded above.

Run `python -B build/workers/p-editview/matrix.py` to rebuild both series with the captured options, then `python -B build/workers/p-editview/matrix_score.py` for matrix.json. Identical pass commands share one compile within each series. RESULTS.json includes both historical series and the two current explicit-profile measurements.

## STRONG

### Boundary and coverage

SYM segment 3, 0000..675E exclusive, 26,462 bytes. The first public is _ZapEuMapAt, the last is _ResetEditScrollRange, and the next public at 675E is _EditScentMenu. This is the detailed view portion of ANTEDIT_MODULE. It includes Win16-specific renderer, scrolling and window functions interleaved with the DOS edit_view unit. Private near targets split the public spans after _CenterEdit and _ResetEditScrollRange.

| Private body | Target interval including alignment | Final offset | Diagnostic |
|---|---|---|---|
| UpdateEditBuffers | 16D4..198A | 16D4 | clean |
| ScrollEditBy | 616C..6250 | 616C | clean |
| RedrawTile | 6250..63FE | 6250 | clean |
| PutLifeAndTile | 63FE..675E | 63FE | clean |

All nine assigned functions pass, covering 16,580 body bytes, 16,584 bytes with alignment and 1,916 code fixups. These are _ZapEuMapAt, _InvalEuMap, _LoadTiles, _DrawEditGraphs, _DrawSpider, _ed_LineTo, _DrawPalps, _DrawLegs and _DrawCurBalloons. The other open functions _ScrollEditArrays, _DrawBalloons and _DoEditScroll pass too. The strict matcher checked 19,398 ordinary bytes and 3,026 fixups in code. The local audit is diagnostic only.

The matcher inferred the placements of CONST and _BSS using private constraints. This accounts for the strongly supported classification. The full results include the placement and contribution tables.

| Contribution | NE base | Evidence from the final object |
|---|---|---|
| _DATA | 10:143A | Public tileWidth through scrollBarFlag, cache pointers, allocation strings, scroll state and title. The local check covers 196 bytes. The strict matcher counts 195 literal comparisons. |
| INPUT5_DATA | 8:8DF0 | editBufInvalidFlag at +6 anchors 28 bytes. The 16 ordinary bytes agree. Three far health pointers have the right offsets and selector targets. |
| CONST | 10:BF7E | 262 bytes. All 131 selector words agree with the loader sites and target segments. |
| _BSS | 10:CACA | 10 bytes inferred from code references to balTileRect and penY. No initialized bytes to compare. |

### Inlining map

/Ob2 is strongly supported at unit scale. Profile and /Ob1 give identical objects. The /Ob2 call graph and sizes explain the changes below.

- LoadTerrainTiles expands in OverlayTileSet and LoadTiles. OverlayTileSet grows from 62 to the target 227 bytes.
- ResizeEdit, ClearEditDeltaTables and BoundEditPosition expand in win_EditChanged. ScrollToCenter and BoundEditPosition expand in CenterEdit. ScrollEditBy remains a direct near call.
- ForceUpdateEdit expands in DoEditUpdateDraw. Both ScrollEditWindow sites expand in UpdateEdit, taking the latter from 371 to 694 bytes.
- UpdateEditBuffers incorporates ResizeEdit, ClearEditDeltaTables, BoundEditPosition and PreDrawBalloons. It calls DrawCurBalloons, RedrawTile, PreDrawSpider, DrawSpider and DrawBalloons. CalculateEditTile expands in RedrawTile. PutLifeAndTile stays separate.
- InvalidUpdateEdit expands in PreDrawSpider and DrawCurBalloons. The 64 and 16 calls to ed_MoveTo disappear from DrawLegs and DrawPalps respectively. ed_LineTo stays out of line.
- BalloonIsVisible expands in the four balloon producers, AddMsgBalloon, EditMsgBalloon and DrawBalloons. AddMsgBalloon expands once in DrawSpider and five times in DrawCurBalloons. The latter grows from 1693 to 2693 bytes.

## DOS to Win16 delta

generate.py is the executable record of substitutions. It preserves DOS bodies via fn() and uses win() for previously admitted Windows code in tu_antedit_00F4_OverlayTileSet_27_reviewed-6edb3e7ce8.c. ScrollEditWindow and its API declarations come from wf_ScrollEditWindow-fe9b3200e2.c. The unit omits DOS-only display, viewport, ribbon, message and tile decompression helpers without Win16 entries. No archived draft bodies are used.

- Replace DOS headers and fastcall interfaces with local declarations and constants, C far public calls, near private calls, Pascal Windows calls, near DGROUP state and far game objects. Keep the DOS direction tables and balloon arrays. Bind the diagonal anchor as Dx, the sound option as OptionStates[5], message count as CurBalloonCnt, spider message index as SpidMsgOffset and egg index as EggBalloonIndex. Use signed long TickCount. Use ordinary far storage for private game data. Static terrain state belongs inside the terrain helper, and both graph tables are function-local far statics.
- Replace 40-column cache indexing in ZapEuMapAt and InvalEuMap with flat lifeCache and dynamic editWidth. Retain the DOS clipping order. OverlayTileSet calls the terrain helper which releases and reloads the terrain resource when its set changes. LoadTiles keeps the initial resets. Color mode loads groups 18..20 and 15..17, with three 0x4000 copies or three banks of 128 converted masks at 160 bytes per entry. Mono loads 13 and 14 directly. Use long arithmetic for offsets within locked buffers. ClearEditDeltaTables releases and allocates both caches and marks the life cache invalid.
- ProcEditEvent drops DOS case 5 and supplies object numbers 17 and 18 for health and warning changes. win_EditChanged rounds the object rectangle to whole tiles, refreshes the caches, bounds the origin and resets scrollbars. OpenEditWindow and DoEditUpdateDraw retain the DOS flow. MakeEditOpen checks the window. ForceUpdateEdit delegates to UpdateEdit without the separate DOS cache reset.
- ScrollEditArrays moves the two caches and invalidates exposed edges. ScrollEditWindow uses Windows regions and ScrollWindow. UpdateEdit remembers the previous position, plane and terrain, scrolls overlapping exposed windows, sets the refresh flags and updates the window, scroll range and graphs. Keep UpdateEditWindow and the DOS post-update no-op as DrawEdit. Use the Windows update-region and fast bitmap paths for UpdateEditIfBufInvalid and win_DrawEditWindow.
- BoundEditPosition keeps the DOS limits. CenterEdit subtracts the current origin and half-window before calling the former edit_scroll_and_redraw. This near helper keeps the fixed-point steps but leaves bounding to CenterEdit and omits the DOS redraw. UpdateEditBuffers initializes a missing buffer through the same ResizeEdit path as win_EditChanged, locks it, prepares spider and balloons, repaints changed tiles, services sound and releases the buffer.
- RedrawTile retains the DOS map-coordinate calculation and cache comparisons. The target has a second coordinate calculation before DoCalcTile. Wrapped rows advance the column by 64. Use editForce, Win16 ground transfers, PutLifeAndTile and rectangle invalidation. The latter tile helper selects nest or overlay data, adjusts the life index and uses direct color, nibble-mask or mono transfer. The two-bit mask selects ground, one nibble from each layer, or life.
- DrawEditGraphs uses static object and health arrays, the DOS drawing order, _backColor, and an early return for display types 10 and 9. Use the Windows title, clipping and invalidation routines in SetEditWinTitle and InvalidUpdateEdit.
- PreDrawSpider accepts both surface and yard and invalidates after preparing the visible area. DrawSpider replaces DOS compositing with resource selection by direction or death frame, locked bitmap transfers, leg and palp calls, a clipped tile invalidation loop and the DOS balloon logic. Compare LastSMode first. ed_MoveTo stores the two pen coordinates. ed_LineTo draws two neighboring strokes in the locked color or mono bitmap with aligned stride. DrawLegs and DrawPalps preserve the DOS geometry and call GSetAttrib directly.
- Combine the plane and viewport tests in BalloonIsVisible. Keep the DOS producers, AddMsgBalloon, EditMsgBalloon and PreDrawBalloons. Route the disabled DrawCurBalloons arm through final invalidation. DrawBalloons uses the Windows font, message bitmap and region paths, preserves the DOS single-message limit and handle store, and invalidates overlapping cached cells.
- DoEditScrollLine uses the admitted color/mono scrolling paths. DoEditScroll dispatches horizontal and vertical line, page, thumb and endpoint messages, updates the cursor and tutorial state and clears the scrolling flag. In the first line arm the exposure test controls the update assignment. In the other three arms the assignment precedes the test. ResetEditScrollRange retains the Windows mode and size history.

## HYPOTHESIS

- **LoadTiles resolved.** All 96 call targets agree on both source versions. There are six ConvertMaskBitmap calls and no pointer normalization helper. The target uses a 32-bit offset updated with ADD and ADC, loads it once into CX:BX at 05B1, adds it to the source and destination bases, and saves each intermediate destination once for reuse. The second bank uses a saved base at BP-28 for the 5080 and 5000 additions. Direct far arithmetic lost the carries (-82 bytes), huge arithmetic introduced selector shifts (+198), a word offset lost the high word (-44), and an explicit base pointer alone stayed at -50. These were /Ob2 controls before the /Oz finding. Casting the unsigned long byte counter to signed long to match both converted pointer operands gives 2218/2218 bytes and 119/119 bindings locally, with and without /Oz. The original signed declaration is uncertain. This is a type-sensitive expression difference, independent of inlining.
### Provenance and steering

Proposed provenance is EXACT_STEERED. The shared ResizeEdit and ScrollToCenter boundaries control C3 tracking of the otherwise dead height store, as demonstrated above. The latter computes the camera deltas and calls through a local near function pointer initialized to ScrollEditBy. Taking its address prevents inlining, and the pointer reduces to a direct near call with no runtime indirection. RedrawTile reuses the first absolute column scalar for the later cache index to obtain BP-0A. The early wrapping block corresponds to the DOS absolute-position check and to the otherwise unexplained repeated computation at 6261..6278. These boundaries are plausible but the original decomposition is uncertain. The named near tileError string fixes literal order before the remembered scroll coordinates. The signed offset conversion in LoadTiles enables common-subexpression reuse. LoadTiles reuses i for the final copy count and offset for the color copy counts to recover word homes. PutLifeAndTile expresses the mask from the original life pointer and offset so MSC keeps the pointer in DI. The branch to the shared DrawCurBalloons invalidation exit and the single conjunction in BalloonIsVisible fix control flow in the expanded callers. No added dummy arrays or artificial flags were used. The existing DOS line buffers and single handle slot remain as in the paired source.

## NEGATIVE

- Directly calling ScrollEditBy with /Ob2 absorbs it into CenterEdit. A point or array for the steps, an isolated fraction helper and separate sign normalization did not restore the standalone target. Taking its address recovers the 228-byte private span.
- Explicit multiplication of the tile number in LoadTiles left a multiply in the loop with a word counter. A long counter introduced two running pointers. Naming a base pointer or factoring out a conversion helper did not produce the six spilled base sums.
- Repeating the bound assignment in both switch arms, initializing it at declaration or using it for the default width did not retain the missing store. An aggregate or an escaped limit address also changed the otherwise matching standalone code. Removing the width and height temporaries disturbed UpdateEditBuffers.
- Before /Oz, explicitly clamping the first spider column fixed its loop entry and span. Clamping the row too, or extracting the cache loops into near helpers, did not restore the second hoist. Removing the DOS handle array lost the target indexed store at 58BE.
- Before /Oz, a separate destination pointer or pixel row in PutLifeAndTile changes the frame. Reversing the loop updates also reverses the increment order. Naming the mask row introduced an extra home.
- Passing height by reference did keep a stack store in a reduced case, but replaced both Y immediates with memory reads and changed the standalone frame. A height output through an inlined setter and a by-value clipping helper both gave the original deficit. See lifetime.py and caller.py for the focused controls.
- The previous compiler catalogue and unit_check options limited the historical matrix. The explicit form now works through c2_emu and check_source. Placement failure in the control still prevents strict byte scoring, so the control is reported as a local diagnostic. The real final member has no remaining blocker. Gameplay and final linking are outside this worker proof.
