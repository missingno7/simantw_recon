# SIMTWO_MODULE helper and database index recovery

## PROVEN

All three open functions (670 body bytes) and all eight admitted neighbours match in the two full units. No issues, scaffolds, helper stand-ins or remaining first differences. These are fresh member comparisons only. No publication or image build. All ends are exclusive, all addresses hexadecimal. The middle row overlaps the first and is an integration alternative.

| Source | Segment 7 | Prior exact/open | Candidate exact/open | Strict member | Literal bytes | Semantic fixups | Diagnostic opcodes |
|---|---|---|---|---|---:|---:|---:|
| block_helpers.c | 783E..78CA | 3/1 | 4/0 | STRONGLY_SUPPORTED_MEMBER | 120/120 | 8/8 | 62/62 |
| flip_handle_words.c | 7860..78B2 | 0/1 | 1/0 | CONFIRMED_MEMBER | 70/70 | 3/3 | 37/37 |
| database_index.c | 9A86..A16C | 5/2 | 7/0 | STRONGLY_SUPPORTED_MEMBER | 1745/1745 | 152/152 | 660/660 |

Raw OMF SHA-256, identical for c2_emu and real CL 7.00 in each row.

| Unit | SHA-256 |
|---|---|
| block_helpers | 268736192892cf4f227ee6dd3c5ad3d19a936a87bc903ab53dc19fa0d8b47fac |
| flip_handle_words | 6acb8fa087d1c3324bd959b2c58c4787630423e15301c9851a587b744edb51b9 |
| database_index | cec45288fd87e3a3646920c35c71629ad0a7ab502cfa0cfb6458f6a14e647676 |

All builds use only `/AL /G2 /Gs /Oegilwz /Ob2 /GA /NTSIMTWO_MODULE`. The real builds verified the toolchain lock and used separate temporary Windows 3.1, MSC and work volumes under this directory. Each CAPCL run completed without diagnostics. Each real object was byte-compared with the emulated object, parsed and scored with library_match.compare_member against the locked EXE, SYM and SDK 3.00 imports. The harness asserts exact public names, offsets and padded spans, strict verdict, all comparisons equal, empty issue and stand-in lists and matching codegen_diff results.

## STRONG boundaries and inlining

The context component simtwo:7860 contains only _FlipHandleWords. Its 82 bytes have three far calls and no private data. The DOS 0244 unit in platform/block_helpers.c maps consecutively to _BlockMove at 783E, _FlipHandleWords at 7860, _OverlayOutsideTiles at 78B2 and _OverlayInsideTiles at 78BE. _FinishVertStep precedes this group and _Feedback follows. The full unit contributes 140 code bytes including the NOP after BlockMove, seven code fixups and the shared Barrier selector at 000A:C65A..C65C. Both overlay routines remain separate. BlockMove expands _fmemcpy as an intrinsic. No same-file function inlines. Prefer the full unit when the supervisor can register that range. The standalone source is the identical generated helper for the existing component.

The DOS 1986 unit in resources/database_index.c has the same seven positions. The Win16 object begins immediately after the cache unit's _ch_SetCacheHooks. The five admitted members come from tu_simtwo_9A86_OpenIndex_5_reviewed-82f11e2c63.c. All pool fills and split code runs disappear. _DeleteIndex ends at A16B, followed by one compared NOP. The admitted LZSS assembly proof asmmod_asmmod_LZSS_statics_candidate-43a16275bb starts at A16C. The next MAPSYM public _PackWriteByte at A201 is inside that assembly contribution.

| Public | Offset | Body bytes | Span | Prior |
|---|---|---:|---:|---|
| _OpenIndex | 9A86 | 194 | 194 | admitted |
| _CreateIndex | 9B48 | 251 | 252 | admitted |
| _CloseIndex | 9C44 | 222 | 224 | admitted |
| _FindIndex | 9D24 | 237 | 238 | open |
| _DeleteCurrentIndex | 9E12 | 259 | 260 | admitted |
| _AddIndex | 9F16 | 351 | 352 | open |
| _DeleteIndex | A076 | 245 | 246 | admitted |

The index object contributes 1766 code bytes including seven padding bytes, 1392 code literals and 150 code fixups. The 353 bytes of diagnostic and filename strings occupy 000A:B65C..B7BD. CONST at 000A:C68C..C690 holds two selectors for openDBData and lastTop. The matcher inferred these private placements. FindIndex loads its far selectors directly. AddIndex and DeleteIndex both call the separate FindIndex public. Those two calls and three DosPunt calls account for five verified LINK translations. No same-file helper expands. The three array-edit functions use intrinsic _fmemcpy and AddIndex also copies an eight-byte structure by value.

## STRONG source deltas from DOS

The generator removes DOS file and function commentary, keeps definition order and derives both helpers from the same read-only file. The DOS BlockMove, Barrier declaration and both overlay setters survive unchanged. FlipHandleWords takes a word handle. The unsigned long mem_Size result is divided by 2UL and narrowed to a signed loop bound. mem_Lock replaces the master pointer dereference. The two debug WinPrintf calls and prototype disappear. mem_Unlock follows the unchanged ascending for loop and unsigned shift/OR swap.

The index generator replaces the DOS hardware include and file, error and heap declarations with Win16 equivalents. IndexEntry uses the record unit's long file offset and trailing flags byte. Its signed id and unsigned kind, the 20-byte IndexHeader and the 124-byte OpenDBRec layout remain. The DOS search globals bind to far lastTop and lastPos. DosPunt is declared variadic here because CreateIndex passes the path and errno in addition to the message.

- OpenIndex keeps the DOS local declarations and call order. It uses _lopen mode 2, _lread, mem_malloc with unsigned byte count and _lclose.
- CreateIndex replaces a DOS stub. It creates the .ndx, clears the seven header fields, writes 20 bytes, allocates a table only if the resulting size is nonzero and closes the file.
- CloseIndex formats the name and recreates, seeks, writes the header and optional entries and closes only for a dirty record. It then uses mem_free for the shared DOS release path.
- FindIndex preserves the DOS midpoint, lower bound and upper bound loop. It saves the initial last valid slot, compares the low unsigned byte of kind, forms lastPos after the loop and short-circuits on lastTop <= last before checking id and kind.
- The three DOS trailing returns become DeleteCurrentIndex, AddIndex and DeleteIndex in Win16 order. DeleteCurrentIndex removes the slot at lastTop, handles zero remaining entries and frees the previous table. AddIndex rejects duplicates, constructs an entry in id, kind, flags, offset order and increments the count. It allocates a replacement, checks the live header for the first entry and otherwise reloads the table and copies around lastTop. The pointer and count homes are BP-4, BP-8 and BP-A for new, old and count. The entry begins at BP-12h. The compiler saves the table address and record displacement at BP-16h and BP-18h. No union or volatile qualifier is needed.
- DeleteIndex retains the admitted lastTop+1 and lastTop+2 copy boundaries and zero return on lookup failure. The success path falls through without an explicit return value as in the admitted source. No success constant was added. AddIndex returns zero or one in this definition. The separate database_records caller ignores the result.

## HYPOTHESIS and provenance

The original Win16 filenames and grouping cannot be established uniquely by these matches. DOS order and the matching shared selector support the larger helper grouping. Recommend EXACT_NATURAL for both helper forms and the six index functions other than FindIndex. For FindIndex retain EXACT_STEERED for the inherited DOS GOTO-1 form. The forward goto high with its else-if and continue shares the upper-bound assignment and selects JA to the upper update, JNE to the lower update and JL to the lower update without changing the search result. No other steering. The original loop spelling remains unknown.

## NEGATIVE controls and tool friction

Run from the Win16 root with Python -B. The emulated full-unit controls in study.py write CONTROLS.json and aligned .test files. Every control uses the delivery flags.

- Reversing the shift operands gives an identical helper object. Replacing the ascending loop with a guarded countdown and postincrement store gives 80 bytes, a six-byte frame, swapped SI/DI and PUSH DI at +43 instead of the original stack argument. The original itself spills the swap word at BP-A.
- A separate final out-of-bounds return gives 241 bytes for FindIndex. At +10 it introduces MOV DI,[BP+6] before clearing lastTop. It later switches DS for the final candidate check. The combined test restores 237 bytes. A compound upper-bound loop test gives 236. A compound lower-bound test gives 237 but branches JB at +72 and reverses the following JNE destination.
- Testing cached n after allocation in AddIndex gives 342 bytes. At +7E the count goes to SI, then CMP SI,1 replaces the header reload. The original reads the field again after calls.
- xver.py show found no exact pair for FlipHandleWords. Searching the DOS source by identifier found the complete module. AddIndex has no populated DOS body. context.py also writes a packet to build/context/ even when stdout is redirected. The initial three requested context calls wrote FlipHandleWords.json, FindIndex.json and AddIndex.json there. Those files were left untouched afterwards. All source, builds, controls and receipts are in r-index. The current c2_emu already supports the global flags directly.
- No blockers. Reproduction adapts the pilot and q-resdb harness. The check compares a fresh emulation against the saved real builds and the prior admission snapshot. Run it before integration.

```powershell
python -B build/workers/r-index/generate.py
python -B build/workers/r-index/reproduce.py --emu-only
python -B build/workers/r-index/study.py
python -B build/workers/r-index/reproduce.py
python -B build/workers/r-index/reproduce.py --check
```

