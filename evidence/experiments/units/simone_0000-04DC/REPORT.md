# q-gfx Win16 ports

## PROVEN

Run `python -B build/workers/q-gfx/generate.py` for all six sources, or add unit names to select sources. Run `python -B build/workers/q-gfx/reproduce.py` from the Win16 repository root for the whole experiment. The generator reads the DOS sibling and the admitted helper paths pinned in base.py. It uses no draft bodies. The private DOSBox-X batch uses the locked stock MSC 7.00 pipeline with INPUT.C and OUTPUT.OBJ. Every real object was identical to its c2_emu object, including the one unresolved member. RESULTS.json records both full SHA-256 values, source hashes, flags, log, contributions and all 66 publics. No promotion or changes to the recovery ledger.

The only setting was `/AL /G2 /Gs /Oegilwz /Ob2 /GA /NT<segment>`. Segment 2 is GR_MODULE and 5 is SIMONE_MODULE. Extents are half-open. The two counts on each side are admitted or newly proven versus open. Previously admitted code remains credited in its existing source. Strict means STRONGLY_SUPPORTED_MEMBER, no issues, no scaffolds or stand-ins. Counts come directly from library_match.compare_member.

| Unit | Extent | Before to after | Verdict | Literal | Fixups | Object SHA-256 prefix |
|---|---|---|---|---:|---:|---|
| anim | 2:63BC..768C | 4/10 to 14/0 | strict | 4718/4718 | 137/137 | f400ea6ad6e4 |
| startup | 2:0000..0B18 | 5/2 to 7/0 | strict | 2443/2443 | 237/237 | fd187749f892 |
| balloons | 2:59E4..608A | 1/2 to 3/0 | strict | 1729/1729 | 71/71 | b2cdcb1893ba |
| menus | 2:45FA..528C | 14/7 to 14/7 | NO_COMPLETE_MATCH | 2767/2805 | 151/170 | ea3668693738 |
| rects | 2:0B18..150E | 15/1 to 16/0 | strict | 2273/2273 | 94/94 | 0b1dac54a06f |
| strings | 5:0000..04DE | 4/1 to 5/0 | strict | 882/882 | 188/188 | d482612452bd |

16 newly proven routines cover 8,869 target code bytes before alignment. The five strict proofs together cover 12,045 literal bytes and 727 fixups, including already admitted neighbors. The counts move from 43 exact and 23 open to 59 exact and seven open if integrated. Menus remains unproven as a member. Its original 19 constraints are tabulated at the end of this report. For the two revised units, the locked stock compiler again produced objects identical to the final in-memory builds. The other four objects and their original confirmation results are unchanged.

## anim

**PROVEN.** From hanim_PrintSet through gr_PutToBuf, including two unpaired buffer routines. Private DGROUP _DATA at 098A spans 357 bytes with one alignment hole. CONST at BF74 contains the selectors for yardBalloonPtr and lastAddedPtr. The strict comparison covers all four controls and ten open functions.

**STRONG.** graphics/anim.c supplies the object and set records, loops, locking, ID allocation and removal logic. The public FindObject expands into Add, Remove, Hide, Show and SetObjectPos. Remove also expands into SetObjectPos. Render expands the two static lock helpers and retains calls to gr_GetFromBuf, gr_PutToBuf and ActuallyRemove. Add remains a call in SetObjectPos. The type changes are word handles, Win16 externs and API calling conventions, a 12-byte picture prefix, unsigned allocation arithmetic for the growing object array and memmove in place of _fmemmove. The Win16 masks use ~7 and 15. The DOS mode-dependent initialization is gone, leaving the once-only flag.

Add initializes all old bounds to -1. Pictures at or above 30000 use the yard balloon dimensions. Remove takes a diagnostic name and builds a MessageBox string on failure. SetObjectPos uses a separate message and immediate unlock/return on a miss, passes "pos" to Remove and restores both IDs after reinsertion. Its first lookup keeps the array pointer separate, the second reuses obj. The Win16 renderer takes window, origin and surface arguments, surrounds its work with profiler calls, restores old backgrounds, captures changed backgrounds and redraws with color/mono mask functions or DrawBitMapToBuffer. It invalidates the enlarged old and new window rectangles and updates the window. The two Win16 buffer functions copy bottom-up, DWORD-aligned scanlines using separate color and monochrome pitches and nested byte loops.

**HYPOTHESIS.** The DOS screen-capture and composition helpers have no out-of-line code here. Their diagnostic strings survive beside PrintSet. The generated static definitions express that source history. The exact strings and placements are proven, the retired signatures and source spelling are uncertain.

**Steering.** Recommend EXACT_STEERED for this source. The inherited zero reinsert check, with the same word later used for the replacement ID, preserves the store at SetObjectPos+0048 and BP-0C. Add's separate found result controls the inline result lifetime. SetObjectPos declares i ahead of n and compares n > i to preserve the loop-entry comparison. Each buffer function gives the color branch its own i, j and pitch to separate its homes from the mono path. The draw dimensions are scoped inside the visible-object branch. The early unlock/return has the same effect as the shared cleanup and controls the final lookup spill. These choices do not add behavior.

**NEGATIVE.** A shared missing-object cleanup left six extra bytes, starting with a branch displacement at +0098 and a redundant index spill at +037E. Removing the reinsert guard shortened the member by two bytes. Making it a runtime flag grew it by twelve. memcpy in the buffer loops produces the wrong odd-byte tail.

## startup

**PROVEN.** SetHelpCursor through ReadConfig. _DATA at B91E spans 233 bytes, CONST at C69C spans 22 and uninitialized PACK at 76AC holds the 256-byte path. All five admitted controls match. No steering proposed.

**STRONG.** startup/dos_config.c contributes IBMInitStuff, ReadWord, SkipWords and ReadConfig. The three Win16 helpers are derived from admitted sources with the ordinary DetectDisplay call restored and the old displayNames qualifier removed. DetectDisplay expands into InitGraphics and the latter and SetHelpCursor expand into IBMInitStuff. ReadConfig stays a call. SkipWords and ReadWord expand into their callers.

The switch scanner takes a far command line with LSTRLEN, backslash options and a first-character index. W and w select 10 and 9 in both switches. The generator maps DOS startup globals to the SYM names, uses the one-million byte threshold, removes the DOS setup sequence, translates errors to MessageBox, uses _lopen/_lclose and _lread for the two configuration bytes, and keeps CRT read in ReadWord. It preserves language/shared database selection, adds the Win16 palette, flush, help cursor, menus, clipping and fill, selects the centered bitmap from the 11-entry table, then runs the initialization and redraw calls. The scanner can stall on a space because that path does not advance the index. The matched code preserves this behavior.

**NEGATIVE.** The larger topology candidate through 45FA produces extra same-file expansions. Adding the GDI code changed TickCount, clipping and RedrawScreen in the startup path and expanded graphics calls in the rectangle path. The independent startup extent ends at 0B18. The _DATA interval ends at BA07, immediately before the aligned rectangle strings at BA08. The next GDI public after the rectangle code is WindowsMemCpy at 150E.


## balloons

**PROVEN.** MakeBalloon through ConvertMonoMaskToColor, ending before font_CharWidth. All three publics pass together, including the admitted Tandy control. The proof covers the 257-byte _DATA block at 1C6E, the curFontPtr selector at C288 and all 71 fixups. MakeBalloon is 1100 bytes, 438/438 opcodes. Its frame is ENTER 70h with DI and SI saved below the frame. The font calls, drawing routines and both converters remain calls. The compiler expands strcpy as an intrinsic. There are no inlined game helper locals to account for here.

**STRONG.** graphics/balloons.c provides all three functions and eleven 16-byte glyphs. The generator expands the DOS picture header, makes the glyphs private near arrays, switches to word handles, uses far curFontPtr and the Win16 single-argument font_StringWidth, and uses strcpy/memcpy and mem_Alloc with unsigned word sizes widened to long. The lines array is initialized directly. Freeing the text precedes conversion. Each exit now unlocks the original handle on its own path. Display 10 joins 2 in the Tandy branch, allocates DWORD-rounded rows and writes 0x84. The other path writes 4. Color inversion tests displayType != 10 in place of the DOS width test.

### MakeBalloon frame

Offsets in this section are hexadecimal relative to 2:59E4. The table shows inclusive byte ranges relative to BP and the relevant storage lifetimes on the original paths. A value may survive its last memory access in a register.

| BP | Value and lifetime |
|---|---|
| +00..+05 | Saved BP and far return address until LEAVE and RETF. |
| +06..+09 | Far text argument consumed by the copy at +039. |
| +0A..+0B | Tail selection tested at +327. |
| -02..-01 | Width loop n+1 at +0CC, counted in DI through +0FA. Reused for bottom = height-8 at +187 through +23F, then bottom = font height times line count plus six at +2E1 through the tail branches +337/+350. Finally the exchange trip counter +3DE..+40B. |
| -04..-03 | Widest line +0C3..+0FC, then in DI for rounding and column calculation. Reused for rowBytes +390..+3E1, then DI in the exchange loop. |
| -08..-05 | Far p. Segment saved at -06 at +15B. Offset in SI until spilled at -08 at +1DE to free SI for the border loop. Reloaded through +410/+413 to finish the mono header. |
| -0A..-09 | cols from +190 through the last tail calculation +33A. |
| -0C..-0B | Handle h from +14D through the unlock and return or converter paths, last push +43D. |
| -10..-0D | Far q on the exchange path. Segment at -0E from +3CF, read at +3E7 and updated at +406. Offset stays in SI, no direct -10 access. |
| -12..-11 | height from +120 through the exchange loop setup +3D7. |
| -28..-13 | 22 bytes without any direct access. This is the unused part of a 40-byte allocation described below. |
| -2A..-29 | i initialized at +068 for splitting, reset at +0B9 for width, +1D9 for border, spilled after text at +2B2, reset +3D2 before exchange. BX, SI, DI or reduced induction variables carry it within loops. |
| -2C..-2B | n, last line index, +06B through the one-line test +368. CX during splitting, stored back +0BC. |
| -30..-2D | Far buf, malloc result +011 through free arguments +372/+375. LEA at +080 also uses this address as the exclusive end of lines. |
| -58..-31 | lines[10], ten four-byte far pointers. First written +060, advanced by four per split, traversed in the width and text loops through font_MakeImage at +297. |
| -5C..-59 | Cached address of curFontPtr +01E..+2C4. |
| -5E..-5D | bytes preserved across allocation and lock +142..+15E for ClearBuffer. |
| -62..-5F | p+8 cached for clearing, header and top border +166..+1C4. |
| -64..-63 | Copy of height-8 +19F..+1E1 for the border loop entry test. |
| -68..-65 | p+8 cached within each border iteration +201..+227. |
| -6C..-69 | p+8 preserved across the font height and lower border calls +2CE..+313. |
| -70..-6D | q+rowBytes across exchange +3F0..+401, then used to advance q. |

**PROVEN mechanism.** The ten-pointer span is determined by the +077/+080 addresses and the four-byte stride. The -2A/-2C/-30 group immediately above it is the other state live while splitting. The later drawing locals occupy only 18 of the 40 bytes above that group. That suggested an interfering array range restricted to the split phase. Running python -B build/workers/q-gfx/frame_check.py captures the A10 home assignments in FRAME.json. The winning source has one function scope with buf, lines, bottom, n, widest, height, bytes, cols, rowBytes, h, p, q, i in that order. Only i moved from its position after n in the DOS declaration list. The executable statements are identical to the earlier Win16 candidate.

MSC now records two 40-byte ranges for the same lines symbol. Range 64 has weight 32835 and starts at zero in the allocator, occupying BP-28..-01. It interferes only with buf (36), lines (61), n (77) and i (160). Those book at byte starts 44, 48, 42 and 40 respectively, giving exactly the four homes in the table. The other named locals can reuse the top 18 bytes. Range 61 is the actual addressable array at -58. With i after n there was only range 61, the allocator reused the same four bytes for buf and q, and the named allocation ended after 62 bytes. The new end is 88 bytes, a growth of 22 unused bytes plus four from losing that overlap. Both versions have the same final 24 bytes of spills and cached expressions. This accounts for ENTER 56h becoming 70h, and for all 105 other BP-relative differences.

**NEGATIVE.** The DOS lp alias made the function six bytes longer and forced an early LES. Direct lines[0] = buf restored the instruction sequence. Moving n alone or lines alone to the end failed. Adding a block around the original declaration list failed. Putting buf, lines, i and n in an inner block from allocation through return also produced a match, so the exact historical order is uncertain. No array resizing or padding locals.

**Steering and proposed fact.** Recommend EXACT_STEERED for declaring i last to obtain the extra lines range. This is a counterexample to extending F1G to all declaration reorders. A10 still predicts the homes given the ranges. Check the range set first when changing declaration order, especially for addressable arrays. The specific earlier optimization that creates range 64 is unproven.

## menus

**STRONG.** ms_CheckKeyState through ms_PopUpMenuResource, stopping at TrapFill. Three DOS sources converge here. window/text_bitmap_helpers.c supplies gr_BitMapSize and the two centering functions, window/menu_helpers.c supplies ButtonHeldInit and ButtonHeld, and resources/game_strings.c supplies the length-prefixed loader pattern. Its original LoadStringAnt lives in SIMONE. All 21 public offsets, extents and non-fixup bytes agree. The 14 admitted controls have no instruction changes. The stock matcher reports unresolved bindings in two controls and one open routine as detailed below.

The bitmap loader uses a word handle and object kind 2 with flag 1. Centering uses GBoxFill, _backColor and inclusive right/lower edges. The Windows input and menu controls come from admitted sources with calls to ms_CheckKeyState restored. StillDown expands that test and is itself expanded twice into ButtonHeld. The Win16-only tile wrapper passes a point by value. WaitHundredths adds a signed long tick sample and a tenfold count and compares against unsigned ticks. ms_Delay remains independent. Button state and the color table are private far data. The menu arrays use PACK. The popup loader takes kind 6, flag 1, returns an entry count, measures prefixed strings, allocates pointers and text together, inserts a leading space and zero terminator, stops at an empty entry and unlocks. Total length and per-entry length are separate variables. Both popup callers keep real calls to this loader.

InitMenu returns zero on load failure, locks and unhooks the resource, relocates nested pointer lists with 32-bit additions, creates menus, handles separators and # resource references, and sets the main menu. The popup routine builds the selection list, converts coordinates and tracks and destroys the popup, transferring the selected command through popUpMenuId. _DATA at BAE2 spans 38 bytes, CONST at C6BC spans 8 and the named PACK contribution at 7260 spans 42. The first pointer fixup loop retains group initialization and increment although iteration uses outer. Treat this as steering for the group store at +003C. Reusing titles during relocation also affects its stack home. The double-loop indices on the actual menus contribute to command IDs.

**PROVEN diagnostic only.** All 19 failed fixups point to MSC's private INPUT6_DATA. ButtonHeldInit+0009, ButtonHeld+0005 and ConvColor+001B are the first affected instructions. base.packed_menu_check reads the original loader records without supplying placements to the matcher. The four nonadditive selector sites GR:4A91, GR:4B3C, DGROUP:C6BC and DGROUP:C6BE identify segment 9. All 15 offset words independently imply 7230. All 40 bytes there agree, including eight zero bytes for uninitialized state and the 32-byte initialized palette. The following eight bytes are unclaimed before the paragraph-aligned menu handles at 7260. The independent evidence does not confer strict credit.

**NEGATIVE and tool friction.** library_match requires a unique MAPSYM segment name for a private F5 offset. INPUT6_DATA has no such name. Declaring everything based on PACK coalesced selectors and shortened ButtonHeld by four bytes. Declaring everything far produced inconsistent selector constraints. A 20-entry palette also fits the gap, but only 16 colors are indexed, so the final source claims 16. The most useful next step is a fail-closed matcher test for packed private FAR_DATA using unanimous loader selectors, offset constraints, range and overlap checks, and initialized-byte verification. Re-score the unchanged object. No proof tool changes were made here.

## rects

**PROVEN.** GBoxFillOutline through GRectPartialMixedOutline. All sixteen publics now give base 2:0B18. GPutPacked at 2:10A2 is 634 bytes and matches 270/270 opcodes. All fifteen controls, 94 fixups and the 37-byte _DATA contribution at BA08 pass. The three strings are PutPackedBuf, GPutPacked and PutPackedBuf. Outline, checker and fill wrappers expand where called, except GRectPartialOutline in the mixed outline wrapper.

**STRONG.** graphics/screen_rects.c retains its ordering and loops. DOS hooks become direct Win16 drawing functions. Text box Y coordinates use pixels, outlines adjust the inclusive endpoints, checker colors use the full shifted word and the rectangle wrappers check for null. GPutPacked takes a word handle, computes DWORD-aligned depth sizes for flagged rows or uses GImgSize/GPicSize for the others. It replaces the DOS indirect drawing function and type-3 capture/composition with direct GPutPicS for type zero, reverses the flagged full bands, conditionally advances Y and retains a separate remainder call. The original type-3 allocation path stores the second image size in len and reads an uninitialized saveLen at +00EB. This source preserves that questionable read.

### GPutPacked layout

**PROVEN.** Unplaced was entirely a public-offset inconsistency caused by size. The first 13 publics through GPutPacked implied 2:0B18. GMixedFill, GMixedFillBox and GRectPartialMixedOutline implied 2:0B1C because GPutPacked ended four bytes early. The earlier object had the first differing displacement at +016E. Its normal arm jumped over the reversed arm to the shared call, keeping both arms inside the loop. The backward branch then needed JAE plus JMP, and the zero-height spill sat immediately before the remainder. No public was missing. No data placement override was involved.

The original control flow uses the following function-relative offsets in hex.

| Offset | Operation and edges |
|---|---|
| 167..175 | Zero full height jumps to 25A. Otherwise load y into SI and save the buffer offset from DI. |
| 176..196 | Unpack one eight-row band. Failure breaks to 1DB. Nonzero type skips drawing to 1C6. |
| 197..1BA | Store the masked depth at BP-20. JE 1A6 skips a long JMP 232. The normal arm compares AL with one, prepares arguments and pushes SI for y. |
| 1BB..1C5 | Both arms share push x, the GPutPicS call and stack adjustment. The normal arm falls through here. |
| 1C6..1DA | Retest depth after the call, add eight to SI only if clear. Advance row by eight in either case. Unsigned JB 176 is short. |
| 1DB..1DD | Both loop exits save SI back to y. |
| 1DE..231 | Zero remainder skips to cleanup. Otherwise unpack len times rem bytes. Nonzero type skips to cleanup. Type zero draws the remaining rows, then JMP 260 and alignment. |
| 232..259 | Reversed arm compares the saved mask with one, pushes y + hdr.height - row + rem - 8 and jumps back to 1BB. |
| 25A..25F | Zero-height edge saves DI and jumps to 1DE, bypassing the SI spill. |
| 260..279 | Unlock, free and return. |

**STRONG mechanism.** The DOS source had an else-if for type 3 after each type-zero draw. Removing those arms together with the DOS drawing calls lost two block boundaries. The full-band type-3 path now performs the same conditional y advance and continues. The remainder type-3 path releases the handle and returns. In the compiler's pre-merge blocks both eight-row calls now end with jumps to the same advance block. In the earlier version the reverse call fell straight through to that block. A read-only trace of C3 showed the shared suffix first staying with the normal call, with the reverse arm jumping back to it. On the next pass the advance and remainder follow that normal call and the reverse arm moves behind them. The identical advance and release paths coalesce, leaving no type-3 compare in the drawing code.

**PROVEN controls.** Run python -B build/workers/q-gfx/cfg_check.py for CFG.json. This compares the two DOS branch boundaries independently under the same flags and records jump destinations and implied bases.

| Retained type-3 paths | Bytes | Effect |
|---|---:|---|
| Neither | 630 | Earlier object 1d46ecbd3329. Changing the y-test polarity alone gives the same hash. |
| Full bands | 628 | Short backedge restored, reverse arm at 1DE before remainder. |
| Remainder | 632 | Zero-height spill moves behind remainder, reverse arm still inside loop. |
| Both | 634 | Reverse arm at 232 and zero-height spill at 25A. Whole member strict. |

**NEGATIVE.** Changing the direction test, for versus while, the Unpack break, using a conditional argument or adding a next-row label did not reproduce both edges. A switch could reach the correct span with mismatched instructions and fixups.

**Steering and hypothesis.** Recommend EXACT_STEERED for the duplicate type-3 conditional advance with continue, and the duplicate type-3 unlock/free with early return. Each expresses the same work as its common successor. Each affects where C3 merges the paths. The original may simply have disabled the DOS-specific contents inside the two surviving branches. The exact Win16 spelling is unknown.

## strings

**PROVEN.** initStuff through CreateSimPats. The four existing controls and LoadStringAnt pass together. _DATA at 226A contributes 84 bytes and CONST at C2AC contributes 38. No steering proposed.

**STRONG.** resources/game_strings.c retains DOS resource IDs from strings_ids.h, list order and the startup sequence. The generator changes the handle and loader declarations to word handles and flag zero, maps Quit and the Windows startup hooks, installs FracSineTab via lock/unlock, and names the two empty publics SimAllocate and CreateSimPats. The resource failure path passes the failed handle and retains the DOS uninitialized diagnostic word. PrepareStrings and the empty SimAllocate expand into initStuff. LoadStringAnt locks the handle, advances over the prefix, keeps a separate traversal cursor, allocates a pointer table with malloc, moves each string in place with memmove and unlocks before returning.

**NEGATIVE.** Keeping a single cursor allowed MSC to inline the loader at every PrepareStrings call site. PrepareStrings grew by 3968 bytes and the initializer lost its expansion. A distinct data cursor restored the standalone loader size, the original 18 calls and the outer expansion. This demonstrates an inline threshold effect under the one prescribed command line.


## menus placement test case for i-integrate

The unchanged menus.obj SHA-256 is ea36686937387fa4aef59be3bc2dc0d0c4bd381f344181602952f0b8d65570e2. These are all 19 unresolved fixups in the original comparison. Every number in the table is hex except the NE record index, which is decimal. Each is a two-byte absolute OMF fixup with frame method 5, target method 0, target SEGDEF 6 (INPUT6_DATA, class FAR_DATA), displacement zero. Source SEGDEF 1 is GR_MODULE at 2:45FA. Source SEGDEF 3 is CONST at A:C6BC. For location type 1, subtract the object addend from the original ordinary offset word. No loader site touches either byte. For location type 2, the selector target comes from a nonadditive NE source-type-2 relocation at the listed site. The chain word is metadata.

| SEGDEF+offset | NE site | loc | object addend | original word or NE index | constraint |
|---|---|---:|---|---|---|
| 1+043D | 2:4A37 | 1 | 0000 | 7230 | base 7230 |
| 1+0442 | 2:4A3C | 1 | 0002 | 7232 | base 7230 |
| 1+0447 | 2:4A41 | 1 | 0006 | 7236 | base 7230 |
| 1+044E | 2:4A48 | 1 | 0004 | 7234 | base 7230 |
| 1+045C | 2:4A56 | 1 | 0006 | 7236 | base 7230 |
| 1+046D | 2:4A67 | 1 | 0000 | 7230 | base 7230 |
| 1+0474 | 2:4A6E | 1 | 0002 | 7232 | base 7230 |
| 1+047E | 2:4A78 | 1 | 0006 | 7236 | base 7230 |
| 1+048B | 2:4A85 | 1 | 0000 | 7230 | base 7230 |
| 1+0490 | 2:4A8A | 1 | 0002 | 7232 | base 7230 |
| 1+0497 | 2:4A91 | 2 | 0000 | NE 46 | internal 9:0000 |
| 1+049E | 2:4A98 | 1 | 0004 | 7234 | base 7230 |
| 1+0542 | 2:4B3C | 2 | 0000 | NE 46 | internal 9:0000 |
| 1+054D | 2:4B47 | 1 | 0004 | 7234 | base 7230 |
| 1+0555 | 2:4B4F | 1 | 0004 | 7234 | base 7230 |
| 1+055C | 2:4B56 | 1 | 0004 | 7234 | base 7230 |
| 1+0632 | 2:4C2C | 1 | 0008 | 7238 | base 7230 |
| 3+0000 | A:C6BC | 2 | 0000 | NE 3 | internal 9:0000 |
| 3+0002 | A:C6BE | 2 | 0000 | NE 3 | internal 9:0000 |

The 15 offset constraints and four selector sites imply 9:7230..7258. Of that extent 7230..7238 has no initialized OMF range. The initialized palette covers 7238..7258. No original loader sites fall in the extent. SEGDEF 5 starts at 9:7260. Do not assign the intervening eight bytes to the palette. The independent evidence is also in RESULTS.json under menus.far_data_diagnostic.

