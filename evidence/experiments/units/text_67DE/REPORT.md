# q-misc | Win16 module port results

## PROVEN   Real builds and stock verdicts

Four complete DOS units regenerated in descending order of open bytes. Real MSC 7.00 and emulated C1/C2/C3 produced identical raw OMF for each unit. Only the segment changes in the following command.

```
CAPCL /c /FoOUTPUT.OBJ /AL /G2 /Gs /Oegilwz /Ob2 /GA /NT<segment> INPUT.C
```

All ranges below are half-open, in hexadecimal. Prior status comes from src/recovery.json via recipes(). The stock matcher passes three units with no issues, stand-ins or scaffolds. They contain 15 previously admitted functions and five previously open functions covering 2,165 body bytes. The other four previously admitted functions and five open functions belong to info_cards. No publication or image validation took place.

| Unit | NE code | Prior admitted / open | Stock open remaining | Stock result | Literals | Fixups | LINK translations |
|---|---|---:|---:|---|---:|---:|---:|
| info_cards | 0004:52D8..67DE | 4 / 5 | 5 | NO_COMPLETE_MATCH | 4888/4974 | 163/206 | 10 |
| cheats | 0004:67DE..6C62 | 0 / 1 | 0 | STRONGLY_SUPPORTED_MEMBER | 959/959 | 173/173 | 7 |
| red_initiator | 0006:967C..9AF4 | 3 / 1 | 0 | STRONGLY_SUPPORTED_MEMBER | 866/866 | 135/135 | 2 |
| pheromones | 0006:91DE..967C | 12 / 3 | 0 | STRONGLY_SUPPORTED_MEMBER | 1054/1054 | 67/67 | 0 |

Stock literal totals for info_cards include 86 bytes at unresolved fixups and omit its unplaced far contribution. The independent placement experiment below accounts for both. It remains separate from the stock result.

| Unit | OMF SHA-256 from both engines |
|---|---|
| info_cards | a23c7700907733bb34a226634d7974e34667af8ae5f738e25e7fb2e22faa4ac4 |
| cheats | 5666b22d5874afb38c637ec0d058994bb25bed645d3a083eff0869492bf69d17 |
| red_initiator | 9d59e750e6a489c63291ff97dfe28b3da97b28d804dd92fd1d1b417e4e44ee71 |
| pheromones | 3ef71429e03cd7ff4dee2fb3ccaf505a8d9f4a95753d70b712357b06b98b3e6a |

### Reproduction

Run from the Win16 repository root. Each generate_UNIT.py also runs independently.

```powershell
python -B build/workers/q-misc/generate.py
python -B build/workers/q-misc/reproduce.py --emu-only
python -B build/workers/q-misc/reproduce.py
python -B build/workers/q-misc/test_far_check.py
```

The full run verifies the toolchain lock, regenerates all four ASCII LF sources from the sibling read-only DOS checkout, runs the captured i-flags/MATRIX.json driver arguments in memory, and uses one private Windows 3.1 DOSBox-X boot for four fresh real builds. The captured pass strings are embedded in reproduce.py. This retains the -Oz option and the driver's omission of -On, which the catalogued CLFlags parser cannot express. The final session used a clean temporary Windows tree, MSC tree, W: drive and environment, W:\ as TMP and TEMP, and identical INPUT.C and OUTPUT.OBJ filenames per job. It exited with an OK marker, no warnings or errors and byte-for-byte equality on all four objects. The runner reaps the process and cleans its mounts.

RESULTS.json records source and object identities, both compiler receipts, stock totals, placements, function spans, solved sizes, prior status, aligned opcode counts and first differences. Each exact field requires the enclosing proof. A null first difference in a rejected member only indicates that its aligned rows agree. The optional experimental block reports the separate placement check. All comparisons use the same unaltered EXE, SYM, SDK bindings and OMF. No other flag settings were tested.

## STRONG   info_cards   _TEXT 52D8..67DE

### Scope and placement

The coarse topology range beginning at 47DD includes fifteen preceding assembly entries through EditMultipleScrollDownAsm. The nine public routines from XFlipLong through ProcInfoEvent form a contiguous C unit in DOS order, ending at CheatKeys. There are 5,376 body bytes and six alignment bytes. The ledger also lists win_PrintStyleTextInRect and DisplayCard as open. They contribute 2,949 bytes beyond the three named targets, for 5,184 open bytes total. XFlipLong, FlipWords, win_DrawInfoWindow and OpenInfoWindow are admitted controls.

| Contribution | Location | Length | Literal equality with placement | Fixups |
|---|---|---:|---:|---:|
| _TEXT | 0004:52D8..67DE | 5382 | 4744/4744 | 204/204 |
| _DATA | 000A:1BDE..1C6E | 144 | 144/144 | 0 |
| CONST | 000A:C284..C288 | 4 | 0 | 2/2 |
| INPUT5_DATA | 0008:9F30..A7F0 | 2240 | 956/956 initialized | 0 |

**Stock blocker.** The private offset rule in library_match.compare_member searches MAPSYM for a segment whose name equals the target SEGDEF. MSC's generated INPUT5_DATA name has no such entry. The stock matcher resolves the code, strings and selector pool locations, then leaves 43 fixups unresolved. Every one targets this SEGDEF. The four admitted functions reproduce inside the placement experiment. No individual function receives new stock credit.

| Function | First differing aligned instruction in stock diagnostic | Referenced item |
|---|---|---|
| XFlipLong, FlipWords, win_GetStyleTextHeight | none | enclosing member unresolved |
| win_DrawInfoWindow | +000D push es:[A456] | cardNumber |
| win_PrintStyleTextInRect | +00A6 mov es:[A432],0 | textCount |
| DisplayCard | +0017 mov es:[A456],di | cardNumber |
| OpenInfoWindow | +0016 mov es:[A456],ax | cardNumber |
| PopUpInfoWindow | +02BF mov bx,A7EE | popup |
| ProcInfoEvent | +0044 cmp es:[A1B0],di | pictureCount |

**Worker-only experiment.** far_check.py uses the two solved CONST sites and seven direct selector sites. All nine NE relocations independently require segment 8. Each of 34 code offset fixups gives the same base 9F30 after subtracting the OMF addend. The complete file-backed range contains no intervening MAPSYM public or NE relocation and ends exactly at NB_RETCODE. The check compares all 2,240 bytes, including 1,284 zero bytes before the initialized records. It supplies this single additional segment inference to a private in-memory copy of compare_member, retaining all other checks. Output is STRONGLY_SUPPORTED_MEMBER, 5,844/5,844 literals, 206/206 fixups, 1,984/1,984 aligned opcodes, no issues or scaffolds. Neither canonical tools nor input objects were modified. test_far_check.py passes four tests, with source-only controls for a wrong resource identifier, inconsistent history offset and changed popup instruction.

**Next step for integration.** Review the fallback for module-private FAR_DATA in the canonical matcher. Require all applicable selector relocations and offset constraints to agree, verify range and ownership including the zero prefix, then run ordinary verification. This one placement rule is the remaining dependency.

### DOS delta and inlining

- Replace DOS headers with the three used window IDs, Rect, Point and an event view with x/y at +8/+A and code at +C. Use far cdecl for game services, far Pascal for API imports and near for the five DGROUP window/DC globals. Use ordinary large-model string and memory routines. Static far storage follows the two 64-entry hotspot arrays and their respective counts, 16 history words, cursor, initial card 0x80, unchanged resource table and initialized popup handle. Data before code shares C284. The later popup handle uses C286.
- XFlipLong and FlipWords retain the DOS implementations. win_DrawInfoWindow tests a byte of flags. win_PrintStyleTextInRect drops the run diagnostic, measures the following word up to space/CR/LF or length, and only commits the style change when the word fits. Otherwise it sets done and backs up the position. The width/switch/increment block is guarded by !done. The uppercasing and hotspot paths remain. win_GetStyleTextHeight retains the DOS body.
- DisplayCard uses unsigned handles, db_LoadObject and unsigned db_GetObjectSize, locks the main card before the title, releases title and main handles, and checks off + 4 against size. The P and T cases verify the remaining ICT and EXT bytes. The card number and size diagnostic replaces the DOS entry, text-frame and text debug calls. Text locks before style load, absent style clears both pointers, and text length is fetched after style processing. NUL removal uses a separate signed word offset. Styles are unlocked and purged before text. The DOS k reuse across frame and style loops is preserved.
- OpenInfoWindow loses the DOS display-mode modal loop. PopUpInfoWindow adds eight pixels to the clamped width, logs the resource, locks text before style loading, measures into a separate height word and computes the lower edge from bottom, height and window top. It uses system metrics for borders and caption, parent and info screen rectangles, and a reusable GenericWindow child with INDEX property. Preserve the observed frame.right minus box.left width. Position/show or create it, bring it forward, update, rebase the text rectangle, fill and draw via clipWind/clipDC, release both, purge style then release text. The held-button loop maintains stacking. Hide the popup and raise the info window at release. The target has clip_Push but no clip_Pop or DOS save/restore here.
- ProcInfoEvent replaces the two redraw calls with InvalidateRect and UpdateWindow. The history, back and popup paths retain DOS logic. MSC expands FlipWords in DisplayCard for picture, picture link, text record, resource number and style data, and once in PopUpInfoWindow. Both functions also expand XFlipLong in the style loop. Other same-unit calls remain out of line.

### NEGATIVE and steering

Using __based for all the private objects merges the two selectors and changes address generation, including a shorter DisplayCard. Combining far with __based also failed. Placing the first table between functions allocated an extra selector. A single scan/index lifetime selected different stack homes. A separate post-incrementing word scan matches. Reusing the style counter as height changes the popup homes. With public offsets fixed, equivalent expression reordering alone left reversed operands. Declaring start after pos, off after base, pic before r and the popup rectangles in wr/box/frame/root/info/client order followed by height solved those differences. Conservatively disclose those declaration orders and grouping the initial far storage before the first function as EXACT_STEERED for allocation, operand and selector order. No runtime operations were added for steering.

## PROVEN   cheats   _TEXT 67DE..6C62

CheatKeys is the sole public between ProcInfoEvent and the assembly CopyChar. The 1,155-byte body and one alignment byte match, including the 26-way table. Private _DATA at 000A:1D8C..1E4F holds the registration word and packed literals. CONST at C28A..C2AA has 16 selectors. No same-unit helper is available to inline. All 436 aligned instructions/table rows match.

**DOS delta.** Use the DOS audio and string IDs. Win16 passes the already decoded index directly to WinPrintf and the switch. Remove the DOS prefix, key count and code table scan. Keep cases 0..22 with the sound-list entry bound to myBeginSoundList. Queen stores, MeLocX/Y, colony health and MeHealth are near. Keep the two 12 by 16 populations far. Add far calls for the Windows database and network services. Cases 23..25 register/initiate DDE and set its flag, add the server name, or initialize the client queue, allocate and lock the Net BIOS buffer if needed, add the client name and post the listen with NetBIOSPost. Preserve the observed MessageBox messages and literal order. The buffer handle and pointer have far references even though their targets are in DGROUP.

**NEGATIVE and steering.** Carrying i from earlier loops into the two outer population loops emitted an extra mov [bp-2],di in each. Using the decoded index as i did not fix that. A distinct row variable for cases 18 and 19 removes those stores and restores the branch alignment. Disclose row as EXACT_STEERED for the induction-variable lifetime.

## PROVEN   red_initiator   SIMANT1_MODULE 967C..9AF4

MakeRedInitiator through GetRedBestDirs terminate segment 6. Four public bodies occupy 1,142 bytes plus two alignment bytes. CONST at 000A:C62E..C64C supplies 15 selectors. The three admitted controls and the 619-byte DoRedInitiator match. All 393 aligned instructions match.

**DOS delta.** Inline the used ant IDs. Bind AlistT/M/S/X/Y to SIMANT_DATA_GROUP. BpopT, MePlane, MeLocX, LifeA and CastePopR are near, as is RandTurn. Keep DOS far functions, array dimensions and every executable statement. MSC expands GetNewRedTask in DoRedInitiator, preserving the public copy. GetRedBestDirs and YellowFight have translated far calls.

**NEGATIVE and steering.** With DOS local order all sizes matched, but DoRedInitiator +01EA loaded BP-4 before BP-A for the low-byte OR. Declaring dir before caste restores BP-A then BP-4. Disclose this declaration swap as EXACT_STEERED for commutative operand order.

## PROVEN   pheromones   SIMANT1_MODULE 91DE..967C

FillHolesBN through GetSmellT form one contiguous 15-public DOS unit. The topology inventory splits the selector-free prefix at 9612. The DOS order, whole-object match and shared declarations support including the final GetSmellT before MakeRedInitiator. All 1,176 body bytes and six alignment bytes agree. CONST at 000A:C472..C478 supplies three selectors. All 516 aligned instructions match, including 12 admitted controls and the three open bodies totaling 391 bytes.

**DOS delta.** Copy the used world constants. Bind the snapshot to TemDensity, all scent grids and TemDensity to SIMANT_DATA_GROUP, and MapA to near DGROUP. Hole maps and signed direction arrays stay far. All definitions are near except JamScentBT, whose target returns far. No body changes, same-unit calls, steering or failed builds. Recommend EXACT_NATURAL.

## HYPOTHESIS   Transferable compiler observation

When frame sizes, homes and control flow agree yet two local inputs of a commutative operation appear reversed, test their relative declarations. The red empty-tile OR and the card pointer additions both changed operand order while preserving homes. This is distinct from choosing stack homes by declaration order. The source arrangements reproduce these builds. Their historical spelling and the uniqueness of the inferred translation-unit boundaries remain open.
