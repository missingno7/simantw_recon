# SIMTWO_MODULE resource and database units

## PROVEN   Whole objects

MSC 7.00 reproduced all 29 functions. The 17 previously open bodies total 5,450 bytes. The 12 admitted bodies still match. The four objects cover 6,874 code bytes including alignment, 6,589/6,589 literal comparisons across contributions and 361/361 semantic fixups. All returned empty issues, scaffolds and helper stand-ins. There are no remaining function differences. These are member proofs only. No admission, image build or publication was run.

Every build used `/AL /G2 /Gs /Oegilwz /Ob2 /GA /NTSIMTWO_MODULE` as specified in PORT-COMMON's update. The gates are omf.parse and library_match.compare_member against the locked EXE, SYM and SDK imports. STRONGLY_SUPPORTED_MEMBER includes inferred private placements. Opcode counts from codegen_diff.diagnose are diagnostic. All extents below are hexadecimal and end-exclusive. Code lives in 0007 and data and selectors in 000A.

| Unit | Code | Prior exact/open | Now exact/open | Result | Literal bytes | Fixups | Opcodes | LINK translations |
|---|---|---|---|---|---:|---:|---:|---:|
| object_cache | 8F46..9A86 | 4/7 | 11/0 | CONFIRMED_MEMBER | 2727/2727 | 116/116 | 1086/1086 | 4 |
| font_resources | AA4C..B02A | 2/5 | 7/0 | STRONGLY_SUPPORTED_MEMBER | 1425/1425 | 47/47 | 573/573 | 2 |
| database_records | 858A..8BF0 | 3/2 | 5/0 | STRONGLY_SUPPORTED_MEMBER | 1592/1592 | 111/111 | 608/608 | 10 |
| database_files | 8BF0..8F46 | 3/3 | 6/0 | STRONGLY_SUPPORTED_MEMBER | 845/845 | 87/87 | 327/327 | 3 |

| Unit | Raw OMF SHA-256, equal in real CL and c2_emu |
|---|---|
| object_cache | `f138c665eede53bf2e71919cf4472697217219f79ece0f5a584cad01b7ee233c` |
| font_resources | `aa08603c62bdfdd199636722850dae2d4bedd62f95c6f0786a1aed4a2a403a55` |
| database_records | `e0e9465fae50e7bc533230305bbce90e1b793abd4abeb0cc5da46b067a56c727` |
| database_files | `b97fbf982a3b7b34673548f5c25142859bba7ec37d3929f9c9ee8402bb53b15d` |

### Reproduction and tool friction

Run from the Win16 root. `generate.py` dispatches the four standalone `generate_UNIT.py` scripts. Each consumes its DOS file with no write to that checkout. DOS introductory and per-function comments are replaced by a short unit description. RESULTS.json records target offsets, unpadded sizes, spans, prior admissions, per-setting status, candidate offsets relative to the object, opcode counts, first differences, placements, tool and input hashes. Original .obj files from CL are retained here.

```powershell
python -B build/workers/q-resdb/generate.py
python -B build/workers/q-resdb/reproduce.py --check
python -B build/workers/q-resdb/reproduce.py
```

The check regenerates C in memory, compares it with delivered files, replays emulation and scoring and checks the saved objects and results. The last command does full regeneration including one private DOSBox-X Windows 3.1 session per unit, completion marker, log and raw object equality checks. Optional unit names restrict the run. `--emu-only` skips DOSBox and writes per-function diagnostics without changing RESULTS.json. No compiler cache, persistent service or publication commands. The local harness adapts the pilot and p-lifetiles. CLFlags lacks /Oz and inserts -On. The pass strings follow the i-flags full_ga driver capture, removing -On and adding -Oz after -Ow in C1 and C2. Every real build agreed byte for byte with this translation. Public displacement errors suppress strict placement and obscure LINK translations until spans agree. The harness therefore prints padded deltas as well as instruction counts.

## object_cache

**PROVEN.** DOS 1A96 maps in order from _ch_CreateTable through _ch_SetCacheHooks. _OpenIndex begins at 9A86. 2,880 code bytes, including five bytes between bodies. The old controls are RemoveEntry, DeleteEntry, CleanupTable and SetCacheHooks. _DATA B580..B65C starts with the two public callbacks. It contains 219 initialized bytes and a one-byte alignment gap at B593 after the table label. No selectors. Code contributes 2,508 literal bytes and all 116 fixups.

**STRONG.** ch_GetPrime expands into CreateTable. CleanupTable expands once into LookUpId and twice into AddEntry. All have separate public bodies. Calls to LookUpId in RemoveEntry, AddEntry and DeleteEntry and the call to DumpOldest in AddEntry stay far and undergo LINK translation. Changes from DOS follow the word handle loads, lock calls and record strides.

- Replace the far master pointer and four-byte handle union member with unsigned word handles and a separate trailing handle vector. Retain four-byte id/type keys. HANDLES adds a zero-extended word displacement of four times count plus one header entry to the long representation of the locked address. The stored count is unsigned and local counters are signed. Replace the DOS string include by a memset prototype, use the Win16 mem_* declarations and name the near hooks cacheHook and releaseHook. The near label, found index, four long probe/hit counters and initialized additions counter follow the hooks.
- CreateTable defaults to 150, allocates six bytes per slot plus four, locks, fills header and keys with -1, sets count and used, and unlocks. GetPrime uses mem_malloc with the primes tag and mem_free. SetCacheHooks keeps the DOS assignments with the new callback types.
- RemoveEntry and DeleteEntry lock on success, clear key and word handle and unlock. PurgeCache locks, scans keys and frees handles by index, unlocks and frees the table. LookUpHandle walks one key and one word at a time and unlocks on both exits.
- LookUpId retains the initial hook and hash. It locks after a hook miss, clears foundIndex and continues probing past empty keys, recording a vacancy only while foundIndex is zero. A miss preserves that index. A hit fetches the word handle, cleans discarded entries or freshens live ones. Both paths unlock.
- AddEntry locks before checking use, prints dump and purge diagnostics, cleans once, flushes memory if still full, then retries cleanup before eviction. It unlocks on failure and after insertion. CleanupTable prints and clears each stale handle, prints a newline and saves used before unlocking. DumpOldest uses unsigned word mem_Age widened to unsigned long, prints the victim after freeing, clears both vectors and saves used before unlocking.

**NEGATIVE / HYPOTHESIS.** A separate remaining local in cleanup left the inline copy in LookUpId eight bytes short. Reusing the exhausted count fixed that. A signed count field then left 14 differing bytes in PurgeCache starting at +17. The compiler tested memory directly. An unsigned field converted to signed local produces the target AX load, SI copy and AX test. Unsigned local plus signed test also worked. Precomputing the vector changed the loop and span. The field type is plausible, not uniquely identified.

## font_resources

**PROVEN.** DOS 25E7 maps to _font_ReadFont through _font_MakeImage. Both admitted height routines pass. There are 1,502 code bytes including five alignment bytes. B02A..B033 holds nine bytes before _DrawChar, outside the font member. The final RETF is at B029. _DATA B8E0..B90D has 45 bytes of dimensions and literals. CONST C696..C69C supplies three selectors for out_buffer, source_bitmap_width and dest_bitmap_width. Code contributes 1,380 literals and 44 fixups.

**STRONG.** The DOS word reader becomes static and expands three times in ReadFont for the header, location table and offset/width table. There is no out-of-line Win16 body. _font_StringWidth expands into MakeImage and remains public. The two far assembly calls to ClearBuffer and DrawChar undergo LINK translation. _fstrlen becomes an intrinsic. Use the DOS bitmap.h struct directly, near buffer_max_height and buffer_max_width declarations in DOS order, width then height definitions, far raster globals, and mem_free throughout. The reader uses an unsigned word, derives unsigned bytes by conversion and shift, and adds the shifted low byte to the high byte. Font fields, allocation sizes, glyph logic, metric routines and raster loop otherwise retain DOS source.

**NEGATIVE / HYPOTHESIS.** Addressing the bytes of w as in DOS gave 507 instead of 509 bytes. Directly combining word shifts gave the right size but a 26-byte frame instead of 20 and a spill in each swap. Keeping the two byte locals gave the target ADD. Dropping the DOS extern declarations reversed the width/height fixups at code +3AE and +3B2. Commuting the multiply did not fix that. Restoring declaration order did.

## database_records

**PROVEN.** DOS 19A9 has a limited read-only implementation. Win16 begins at _DBAdd after _db_SaveObject and ends after _DBReplace before _OpenDB. The five bodies occupy 1,634 bytes plus four alignment bytes. _DBRecall, _DBDelete and _DBReplace are prior controls. _DATA B39A..B4B2 holds 280 bytes of literals. CONST C688..C68A holds the openDBData selector. Code contributes 1,312 literals and 110 fixups.

**STRONG.** DBDelete expands into DBReplace. DBAdd remains a call. No other local expansions. Keep DOS IndexEntry, 80-byte name, index pointer, 20-byte index header, 14-byte database header and 124-byte slot. Expose both counts, magic and byte totals. Use a ten-byte record header with long magic, word flags and long length. Replace DOS cached I/O by Pascal KERNEL file calls and use Win16 allocator, index and packing declarations. Remove the DOS hook setters, callback and type-name table, absent in this range. The write stubs are reconstructed from Win16 and the new Replace public follows Pack.

- DBAdd passes an allocation of size plus two to the packer, stores the original length prefix only when compression wins and flag 8 permits it, updates bit 0, writes header and payload at the append position, updates the index and slot, and frees the temporary. One long holds the packed length then the append offset.
- DBRecall initializes the size output before lookup. It seeks past the file header, reads the record header, formats a short type/id label in 32 bytes and reads into one locked allocation with three extra bytes. The literal branch shifts data for the -1 marker. The compressed branch takes its output size from the prefix, allocates and unpacks a second handle, reports a mismatch to WinPrintf and releases the first. The common tail unlocks and reports size without a recall hook.
- DBDelete reads the header, removes the current index, decreases count, adds the record length including its header to waste and marks dirty. DBReplace calls delete then add.
- DBPack reports waste, creates dbtmp.x00, writes a 14-byte header and copies indexed records through a 65,000-byte buffer, logging movement and updating each offset. It closes both files, removes the old file, frees the buffer, renames and reopens the replacement and adjusts waste, append position and dirty state.

**NEGATIVE / HYPOTHESIS.** Separate size and extra word stores in DBAdd made it two bytes short. A long size reproduces the immediate high-word zero. Distinct packed length and append offset locals, even in sibling scopes, gave ENTER 30 instead of 28. The same BP-6 long serves both in the target. DBPack has no success return instruction sequence setting a result. An explicit return 0 there added two bytes. The reconstruction preserves the fall-through and the explicit zero on create failure. Only magic and count are initialized in the temporary header before writing it. These unusual behaviors follow the binary and should be reviewed as historical behavior. No defined success value is assumed.

## database_files

**PROVEN.** DOS 1A28 maps to _OpenDB through _DosPunt before _ch_CreateTable. The formerly unnamed empty function is _FlushDB. It and _GetFreeHandle and _DosPunt remain exact. Code spans 854 bytes with five alignment bytes, 640 literals and 86 fixups. _DATA B4B2..B57F has 205 initialized bytes. CONST C68A..C68C supplies one openDBData selector.

**STRONG.** GetFreeHandle, CopyRootName and DosPunt all expand into OpenDB and retain their own far bodies. Replace DOS open flags and CRT file calls with Pascal _lopen mode 2, _lcreat attribute 0, _lread, _llseek, _lwrite and _lclose. Replace the hardware header and _fstr names with declarations for strncpy and strrchr. Keep the 100-byte local path, 79-byte copy bound, slot strides, error formatting and the two four-slot DOS loops. CreateIndex follows creation. An existing database opens its index only on a full 14-byte read and correct magic. Creation, short reads and bad magic share the header reset and dirty path. Place the initialization flag inside GetFreeHandle, between the two runs of literals.

**NEGATIVE / HYPOTHESIS.** No failed compile hypothesis for this unit. The first complete port passed. The previous wrapper's B4B0 prefix is the end of the preceding DBPack format string. Its inclusion here would overlap the record object.

## Integration and provenance

The four DOS files correspond to four independent Win16 ranges within the broader candidate groups in docs/build-topology-units.md. No second DOS module was needed in any one range. The inline maps are inferred from the successful source, public order, call sites and target code. The exact historical flags, names and spelling remain uncertain. No artificial steering constructs, stubs, volatile qualifiers, pragmas or assembly were used. The shared DBAdd long and cleanup count carry required values with lifetimes visible in the target.

- Replace the old database_files wrapper before integrating database_records, or supersede them together. The old GetFreeHandle/DosPunt receipt eed58991bb owns B4B0..B57F. B4B0..B4B2 now belongs to the end of DBPack's %s.dat string. The records object also consolidates three old C688 selector claims.
- The admitted data_data_font_buffers-72d3beb8fd.c owns B8E0..B914. Split ownership so the font object supplies B8E0..B90D and the suffix including source_bitmap_width remains accounted for.
- The old cache composite 9dcbac957e explicitly initialized B593. In the delivered object, the natural cachetable array ends before this alignment byte. This byte is outside OMF initialized ranges and the strict literal count. As a separate emulation-only integration check, declaring tableName[12] instead of tableName[] also gave CONFIRMED_MEMBER with 2,728 literals and 116 fixups, SHA-256 `961a53e41cbaf00cc031b72bedb41d1d3976ee0a3888f499689a6200c8b88787`. That alternative is excluded from the delivered results and real builds. Check byte ownership at supervisor acceptance.

