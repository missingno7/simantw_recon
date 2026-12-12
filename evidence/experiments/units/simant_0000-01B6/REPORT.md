# t-tails | SIMTWO and GR strict, shell code exact, one open code decision

## PROVEN | Scope and verdicts

The stock command for all delivery sources is `/AL /G2 /Gs /Oegilwz /Ob2 /GA /NT<segment>`. Segment names are SIMTWO_MODULE, ANTEDIT_MODULE, GR_MODULE and SIMANT_MODULE. All ranges below have exclusive ends. Counts use the recipe snapshot at scoring time. SIMTWO is the new delivery. The earlier shell figures are preserved at the handoff to the integration worker. No publication or changes to shared files.

| Unit | Admitted / open before | Admitted / open if accepted | Whole member | Literals | Fixups |
|---|---:|---:|---|---:|---:|
| SIMTWO 0007:C0B2..E394, simtwo.c | 29 / 12 | 41 / 0 | STRONGLY_SUPPORTED_MEMBER | 7667/7667 | 497/497 |
| SIMANT 0001:0000..45E4, shell.c, SDK 3.00 | 20 / 13 | 20 / 13 | NO_COMPLETE_MATCH | 15019/15051 | 1847/1860 |
| Same shell.c, SDK 3.10 import control | 20 / 13 | 20 / 13 | NO_COMPLETE_MATCH | 15005/15023 | 1854/1860 |
| ANTEDIT 0003:8E56..A4BC, direct macro | 5 / 7 | 5 / 7 | RULED_OUT_MEMBER | unavailable | unavailable |
| GR 0002:7712..A264, sound.c | 22 / 6 | 28 / 0 | STRONGLY_SUPPORTED_MEMBER | 10995/10995 | 988/988 |
| GR 0002:768C..A264, sound_with_decoder.c | 22 / 7 | 29 / 0 | STRONGLY_SUPPORTED_MEMBER | 11129/11129 | 988/988 |

**Choose one GR source.** The 28-function source follows the requested boundary. The 29-function alternative includes the immediately preceding, independently open `_UncompressDACInstrument` and avoids a duplicate private definition of that decoder. It covers one more public with no extra steering and is my recommendation if the supervisor can register that larger range. Exact compilation cannot distinguish historical file boundaries. No unresolved member earns new credit. See the third pass below for the final SIMTWO proof and remaining ANTEDIT blocker.

- `sound.c` real and emulated OMF SHA-256 `a99f8d8da727a8811968609adfd40df59c746b9fa83bd9c04512af82f722c4c3`.
- `sound_with_decoder.c` real and emulated OMF SHA-256 `c7034ccff834e1d854368d8ef46793866782c7f2fabda97276f5288012beb29d`.
- Both use 81 verified LINK translations, no issues, stand-ins or scaffolds. Private contributions agree at 000A:0AF0 for 2378 bytes, 000A:BF78 for 6 bytes and 0008:8D00 for 230 bytes. These counts come from the current matcher, which now places the private FAR_DATA of p-sound. It also scores the unchanged input at 10982/10997 and 987/988. The stale totals in p-sound predate that support.
- The six newly covered bodies occupy 8868 bytes before padding. They are _snd_Install, _snd_Deinstall, _MciMessage, _myBeginSong, _MciOutWave and _myBeginSound. The larger variant adds 133 bytes and a NOP for 9001 body bytes in total. Every public has an empty aligned diff in each strict build. The larger unit changes 129 object-relative words in _myBeginSong by exactly +134. All 129 are code fixups and the strict test checks their targets. The requested 28-function variant changes no peer's raw span.

## PROVEN | Build and option controls

I compared the intact project tree against `C:/tools/msc-7.00-c7patb`. Each real job copied the selected compiler and Windows 3.1 host to a temporary directory here, mounted TMP at W:\ and ran CAPCL under DOSBox-X. All three units produced byte-identical OMF under both drivers and matched the incoming real objects as well as a fresh stock pass emulation. No patch fixed a tail, so the five-unit follow-up did not trigger.

| Binary | SHA-256 in both trees |
|---|---|
| C13216.EXE | 930c889cfe0e662295f7514e6cf6119114cfe1f834b5e8aab644ae8783ad8076 |
| C23216.EXE | 0b80034a134c55b0f50666f2ef51e6b95e81778656af6d6c580f3a1568b44eba |
| C33216.EXE | c3cb7971d19be86da357f2dd0df7f828e172c0d4cc917e3d2782ed82ff3c4697 |

None of the C passes differs. Relative to the project copy, CL.EXE changes 01 to 00 at file offset 0E54. MS32KRNL.DLL changes 01 to 00 at 2B8C and the four bytes 44 69 C1 29 to 66 48 67 2A at BC..BF. This qualifies the single-byte description in MSC7-M4 when comparing these particular trees. The C7PATB readme describes a memory fix. The separate c7patch.zip manifest covers linker, library, debugger and related tools and lists no replacement code-generation pass. Both archive hashes and both driver and DLL hashes are in RESULTS.json.

| Unchanged source | Stock = C7PATB OMF SHA-256 | Initial verdict |
|---|---|---|
| q-winobj/simtwo_C0B2.c | 8db0aaef11f3f96395b42cc9f335befd041a400d59157b6a9f36e15b7e628efb | NO_COMPLETE_MATCH, 7641/7667 and 497/497 |
| q-edmisc/save_load.c | 9ab4b12a2e0f0ebc95485627148ffa2108a85a1d86675cfdb8218364a5fa6646 | RULED_OUT_MEMBER, conflicting anchors |
| p-sound/sound.c | abc4262e5f1e6f4ae1b9ed53b85950e6487c9909639870b8341a3177279b2f90 | NO_COMPLETE_MATCH, 10982/10997 and 987/988 |

### NEGATIVE | No common flag or isolated whole-file exception

The option survey used the three inputs above, including the signed samples copy on the original GR control. It captured CL's actual MSC_CMD_FLAGS on a small input, then compiled each distinct accepted setting on all three **whole files with real CL**. There are 39 labelled settings, 36 without driver diagnostics, 28 distinct pass tuples, and 14, 12 and 13 distinct OMF hashes respectively. Identical argument spellings share a run. Every change to a target's raw object code also changed at least one peer's raw code. No supported row passes the member gate. Counts below are peers with changed raw spans compared with the respective global build. Relocation addends can change raw spans even when semantics agree.

| Setting | SIMTWO / 40 | ANTEDIT / 11 | GR / 27 | Target finding |
|---|---:|---:|---:|---|
| /Oo /Ov /Of /Op individually, /Oxwz, /Oegilwzfv | 0 | 0 | 0 | Raw OMF identical. /Oo already reaches C1. |
| /Or | 6 | 5 | 11 | Only SaveGame changes, to 622 bytes. Adding f, p and v together with r also fails. |
| /Oo- | 39 | 11 | 27 | All targets grow. |
| /Gx | 3 | 0 | 0 | Only selector addends change in ClearObjToEOL. LoadAllWindows loses 20 bytes. |
| /Gt0, /Gt1, /Gt2 | 15 | 6 | 15 | Target spans 292, 630, 806. |
| /Gt8 | 14 | 6 | 15 | Same target spans. |
| /Gt16 | 14 | 6 | 15 | Target spans 292, 628, 800. |
| /Gt32 | 14 | 1 | 2 | SaveGame spans 626 but still loses the MOV. LoadGame grows by two. |
| /Gt64, /Gt, /Gt256, /Gt1024, /Gt32767 | 0 | 0 | 0 | All objects identical. Bare /Gt passes 256. |
| /Zp, /Zp1, /Zp2 | 0 | 0 | 0 | Raw OMF identical. |
| /Zp4, /Zp8 | 7 | 0 | 2 | No target changes. |
| /Zd | 0 | 0 | 0 | Different OMF, same code on every public. |
| /Zi | 0 | 1 | 2 | No target changes. FileSelect, myBeginSong and myBeginSound change. |
| /Gy | 0 | 0 | 1 | No target changes. Separate alignment NOPs excluded only in this diagnostic. |
| /Oq | 40 | 11 | 27 | CL selects p-code and has no ordinary C3 option capture. |
| /Os | 28 | 9 | 16 | All targets change and the GR object gains a separate decoder. |

/Ov-, /Of-, /Op- and /Gd select the baseline tuples. /Or- and /Z7 give D4002. /Gt65535 gives D2021. No equivalence claim for warned or rejected forms. The project parser rejects /Gy COMDATs, /Zi nonempty USE32 debug segments and /Oq's OMF name index. For these three, matrix.py reads the named COMDAT or first code segment payload independently to compare instruction bytes only. Raw OMF is retained unchanged. These observations confer no fixup, placement or member verdict. /Gy lacks the ordinary alignment NOP on 20, 6 and 7 spans. Those names are recorded individually. The GR jump table also has different addends.

### NEGATIVE | Header and macro scope

The shared rootWnd experiment isolates SDK 3.10 STRICT's const near pointer handle, retaining integer conversions at reconstructed fixed integer APIs. Neither window nor save code changes. In MciOutWave a variadic near pointer widens, adding PUSH DS before the word and changing cleanup to 12 bytes. The target cleans 10. Either SDK max operand order makes the window clamp a MAX expression and loses selector placement. LOBYTE on the palette leaves it unchanged. The SDK MAKELONG expansion for the two sound handles loses the signed extension and shrinks the wave body to 780 bytes. The MSC 6.00A DOS ctype.h control agrees with all ANTEDIT code bytes, consistent with q-edmisc's original MSC 7.00 header measurement. These are isolated header rules, not a claim about a complete historic header set.

## PROVEN | _MciOutWave at 0002:959C

Use **EXACT_STEERED** for the single far pointer `unsigned long far *length` naming `&header->length`. Assign through it and print `*length`. It changes expression reuse and push order without an extra runtime address calculation. Drop the earlier signed samples temporary entirely. Both GlobalAlloc and the inlined decoder take the original unsigned size. This is the complete body delta from p-sound's generated unit. The historical spelling remains unknown.

| Focus control | Bytes | ENTER | rootWnd offset field |
|---|---:|---:|---:|
| Direct member, signed samples | 788 | 36h | +014C |
| Direct member, size | 796 | 3Ah | +0154 |
| Field pointer, signed samples | 788 | 36h | +013F |
| Field pointer, size | 788 | 36h | +013F |

At the C23216 statement walk at 43F225h, the direct-member form has a separate assignment and the WinPrintf argument reuses the converted size tree. Through the pointer the assignment to header + 4 is **inside** the argument, after rootWnd in the call tree. C2 has made this distinction before global allocation. The object pushes the window at +013D, loads AX from BP-16h at +0141, clears DX, stores AX and DX, and pushes DX and AX at +014E. The early allocation uses PUSH 0 and PUSH AX. The shared DWORD spill no longer occurs. A focused control using the pointer only for the store and printing header->length still gives 796 bytes. Reading through the pointer is sufficient in the reduced case. The combined form is confirmed in the complete file with 288/288 aligned wave opcodes.

The original DOS interface and the Win16 replacements are recomposed by generate.py from p-sound's generator, asserting byte equality to its input before this delta. The full inherited DOS delta and inline map are in ../p-sound/REPORT.md, sections on scope, inlining and DOS to Win16. MciOutWave still expands the nibble decoder and two vocMciClose sites. myBeginSound still expands the decoder twice and calls MciOutWave. In the 29-function alternative the same decoder becomes a public far function at 768C and expands at the same three sites. All other bodies and declarations come from the same generator.

## STRONG | _win_ClearObjToEOL at 0007:D792

The first-round whole-unit diagnostic in `diagnostics.win_dependency` restores the frame and store schedule at the same 290-byte span. Its OMF SHA-256 is `c02f8cb723cf9b33bfdfd68d1c7249e994b3ad527faaa312d2e005ccf43c90ed`. It is emulated only. No peer changes. The literal deficit falls from 26 to 15. The first difference moves from +0001 to +0071.

The palette index and packed word share the later left local. The selected palette byte uses the top local, killed by the pen y load. C2 must pack before overwriting top and can leave the color copy after that load. The old early-copy experiment instead nested the pack in the color copy and sank both past the pen read. In the new form the window pointer interferes with both left and color. The saved selector moves to BP-8, leaving BP-6 for color, BP-4 for y and BP-2 for x. The rectangle starts at BP-12h. The far load is at +00D6 and the CX store at +00DB. This establishes that an ordinary data dependency can reproduce both effects without padding or a loop.

The remaining differences are concrete. The window offset gets DI instead of SI at +0070 and +0090. The AX/CX choices swap across the two palette branches at +00A8 and +00BC. The compiler copies AX to DX and packs into CL and CH instead of packing through AX and copying back to CX at +00CC..+00D1. Pen y then uses SI instead of DI. The two top ranges have weights 8019h and 8013h, ahead of the pointer at 8010h. The initial top range has eight uses because it now carries the palette result as well as the pen y. Scratch reuse is steering, and this diagnostic is supplied only as an experiment in diagnostics.py and RESULTS.json.

**First-round lead.** Keep that overwrite dependency, but separate the palette lookup result from the live range carrying pen y. A viable source must preserve the early packed assignment as its own C2 statement while giving the window pointer priority over both top ranges. Plain extra copies disappeared, and a pair of aliases on the coordinate or clamp lvalues grew the body. A typed char final parameter adds conversion instructions. The matching global flags remain the control.

## STRONG | _SaveGame at 0003:A23E

The original direct TEST at +0079 and JE at +007E are followed by MOV AX,BX at +0080. The unchanged macro emits the TEST and omits the first copy. The first displaced branch field occurs at +006D. The last public starts two bytes early. The member has no strict literal or fixup counts. Raw opcode alignment on an unplaced object includes unnormalized LINK calls and data operands.

The new reduced trace records the entire instruction window on four C3 register walks and immediately before the final peephole phase. The first walk turns the AX load from the BP-DEh spill into MOV AX,BX. The second still has BX on the AX equivalence list across the memory TEST. Walks three and four have SUB immediately after JE. At C33216 4137F2h the local controlling the extra initial walk is initialized to one. The pair of calls at 4138D7h and 4138E2h has no opportunity for another optimization between them in the first iteration. The last pre-peephole window still lacks the copy. This corroborates q-edmisc's full-unit trace and rules out dependence on exhaustion of an optional second iteration for this input.

Two additional whole-file controls isolate the dependency. A switch on islower with case zero preserves **both** copies, the 08h conditional displacement and the alignment NOP, but changes the five-byte memory TEST to a seven-byte MOV AL and AND AX. That clobbers AX and grows the body to 628 bytes. A near pointer to the initial character gives the requested 626 span with a DCh frame instead of DEh and reloads the byte separately. It also reproduces the separate unaccepted INPUT6_DATA offset-zero fixup noted by q-edmisc. Neither changes another function's raw body. The DGROUP frame for the version pointer will need a fresh check when the code is correct. The existing version-directory data claim also needs the supervisor's ownership review before integration.

**First-round lead.** Look for a source form that creates the BX copy after the register walks or kills the AX equality before them while still reducing to a single memory TEST. Named classification values, signed and unsigned mask results, ordinary pointer aliases, and a switch discriminator did not achieve that combination. No compiler or object bytes were changed.

## First-round reproduction and evidence

Run from the Win16 repository root with the DOS checkout and the three incoming worker directories available.

- `python -B build/workers/t-tails/reproduce.py` regenerates both GR sources, runs real stock CL on both in a private Windows 3.1 session, checks fresh emulation and strict membership, rechecks the stock baseline objects, scores the retained driver matrix, regenerates the focused traces and writes RESULTS.json.
- `--reuse-real` reuses both saved GR real objects and logs with fresh emulated comparison. This was the final verification after each source's separate stock CL build.
- `--refresh` also rebuilds stock and patched controls, captures driver options, recompiles all distinct flag jobs and reruns the header controls. The captured SIMTWO /NT argument is replaced by the appropriate segment for each unit.
- RESULTS.json contains the tool and input hashes, pass settings, per-public spans and instruction diagnostics, whole-member results, raw peer differences, new controls and traces. Follow same_pass_args_as and identical_object_to in the same unit. Unsupported formats have raw comparisons only. Offsets in the trace windows are function-relative. C3's last window lacks the register table columns because it records the instruction list outside the register walker.
- The scripts use the repository's unmodified omf.parse, library_match.compare_member and codegen_diff.diagnose. The diagnostic probes use the stock passes under c2_emu and read-only observers. The private DOSBox driver adapts i-flags' runner. Work stays in this directory. No search ledger, promotion, tool edits or changes to git state.

## Follow-up | PROVEN | Shell code and strict boundary

The new delivery is **shell.c**. The requested functions match in the same 33-public translation unit at 0001:0000..45E4. No other function body changed from q-shell. All 33 original starts and lengths agree, including the 20 previous admissions. No scaffold or stand-in call was used. There are 13 previously open functions and zero new credits until the member passes.

| Function | Start | Bytes plus alignment | Aligned instructions | Code fixups | First difference |
|---|---|---:|---:|---:|---|
| MAINWNDPROC | 0001:2930 | 4953 + 1 | 1742/1742 | 494/494 | none |
| _AdjustWndMinMax | 0001:1A6E | 457 + 1 | 171/171 | 30/30 | none |

The source SHA-256 is `f2fe507ceab95ae2f23377daa122d97a66cf56fc12036e7afbb19f9b8dc877d7`. The private Windows 3.1 stock CL run produced shell.confirmed.obj, SHA-256 `41e7d2b275ce8ca7091ab2db28d1be34025e51346db6f00f9d0489095f2f3017`. The full emulated OMF is identical. shell.confirmed.log contains the compiler banner and no warnings. The common flags apply without changes.

### Two binding checks

1. The repository SDK 3.00 WLIB import map exposes MapVirtualKey in mixed case. The seven uppercase MAPVIRTUALKEY calls in _DoKeyDown consequently fail the default check. The SDK 3.10 WLIB map used by q-shell resolves that exact spelling to KEYBOARD ordinal 131, the same binding as mixed-case MapVirtualKey in SDK 3.00. The target NE relocations agree at all seven sites. No import table or object was edited.
2. With the original SDK 3.10 lookup, the unmodified matcher accepts all **12880/12880 code literals, 1810/1810 code fixups, 65 LINK transformations, 2119/2119 compared _DATA bytes and 44/44 CONST selector fixups**. q-shell's independent check sees the entire 2121-byte initialized pool and all 44 selectors in place. The six remaining failures are the anchored 24-byte SIMANT_DATA_GROUP contribution below. The default comparison masks unresolved fields differently, so the two literal denominators differ. Using another import library changes comparison inputs only.
3. All six are MSC 16:16 location type 3, F1/T0, DGROUP framing its _DATA member. Each source field starts at its public MAPSYM address. The high word is zero in the OMF, the original low word equals the placed displacement and every byte through the string terminator agrees. The executable has exactly one nonadditive type-2 selector relocation to segment 10 at each field +2. The matcher currently permits this group-frame form in independently derived private FAR_DATA. These six public anchors place this table directly. The resulting lack of private-placement evidence prevents that exception. The independent checks are evidence for review and confer no strict credit.

| Public | Pointer site | String |
|---|---|---|
| _graphicsName | 0008:8B26 | 000A:0046 |
| _notEnoughMemoryStr | 0008:8B2A | 000A:0049 |
| _usageStr | 0008:8B2E | 000A:00C9 |
| _configFileMissingStr | 0008:8B32 | 000A:00FE |
| _configFileName | 0008:8B36 | 000A:0120 |
| _helpFileName | 0008:8B3A | 000A:012B |

**Most useful next step for the supervisor.** Review the two binding gaps with this object as a fixture. A narrow check can require the exact import alias and ordinal above, complete public coverage, real DGROUP membership, fixed placement, zero high halves, matching offsets and exact selector records. Keep failures for changed targets, addends, missing or extra selectors, or unanchored tables. Then rerun the normal member gate. I left the matcher and both libraries alone.

### STRONG | Why the two shell decisions changed

The two functions are Windows-specific. generate.py reassembles q-shell's DOS and Win16 sources in memory using startup/main.c, startup/game_session.c, window/move_resize.c, ui/game_menu.c, ui/intro_credits.c and ui/game_events.c from the DOS checkout and the local inputs of q-shell/shell.py. It asserts the result against the complete prior shell.c (SHA-256 d515e7be73876322f2c969f44e434e32c0126176f798ca3141bfc5cfcb7e8fed). The original port delta, unit boundary evidence and caller details remain in q-shell/REPORT.md. Only the following two definitions change.

**MAINWNDPROC.** Replace the ready pointer with direct WinPrintf calls at the ends of the activation and deactivation arms. End the case with an explicit DefWindowProc return. This changes which call survives. The active pushes at +0676 now reach the call at +074A via +067A. Its cleanup initially moved to the low-memory handler. Explicit forwarding after that handler places ADD SP,4 back at +074F and sends +0947 back to it. In WM_SETCURSOR explicitly forward failure of SetFancyCursor, taking a zero exit on success or help. This removes the redundant DI cache at +0760 and restores JE at +0808.

Use int for topWindow, matching the signed DoNextWindow formal. This restores OR SI,SI at +0AAA following the copy to DI. Define point inside WM_MOUSEMOVE, keeping screenPoint in the containing scope. That puts point at BP-0Ah and screenPoint at BP-0Eh without disturbing the two signed half-difference expressions. Grouping the points instead corrected their homes but reversed evaluation of the centering operands.

A second cross-jump emerged at +09ED after those corrections. C3 was keeping SetCursor in the help arm at +09F7. Let the cursor, timer, scroll and MCI success paths break to the post-switch zero return. Keep direct zero returns for mouse motion, child activation, tracking limits and palette exceptions. Preserve the earlier handled return for the sound, paint and canceled quit paths. The original default, paint bypass, missing root, keyboard and mouse button fallbacks share the forward label. With this split, +09EC branches to +09FA, +09F7 jumps to the class-cursor call at +0A05, and +0A0A goes to +04C5. Sending every ordinary zero return through break moves the tracking cleanup and displaces the later code. A narrower change that fixes the call can still shrink _InitApplication from 0138h to 011Eh. The selected grouping preserves the full 0138h frame without adding a buffer. This is a whole-unit result. See the reduced selective and sibling controls in RESULTS.json.

**_AdjustWndMinMax.** The incoming C3 stream of the old focus build has two separate unscaled DI reloads, one after each failed eligibility test. The first jump pass combines them. The next jump pass moves the surviving reload behind the square assignment and shares the later height copy. This is visible with shell2.stages on the reduced control at 413885h and 41389Ah. Giving initialHeight its own lifetime and assigning height on the unscaled edge makes that edge explicit. In the width arm the compiler still tries to combine the height read with the signed divisor. A late near pointer to initialHeight, dereferenced for the copy alone, keeps the load in DI and the division input in AX. Reading through the pointer on the other operand instead puts the load in AX. Grouping the object, outer and client rectangles in that order places them at BP-20h, BP-18h and BP-10h. Compute the area in the guard, preserving the original long multiplication and signed shift. The square falls through to MOV DI,AX at +00E7. The height quotient jumps back there from +0103. The width quotient loads DI at +0106, then copies it to AX at +0109. The unscaled edge reaches +0120. Both divisions and the join at +0123 are in place.

**Steering disclosure.** Recommend EXACT_STEERED only if the binding gate is resolved. Treat the grouped rectangle order, initial height split and near alias, point scope, signed topWindow, choice of direct forwarding versus shared labels, and distinct successful zero exits as steering for review. Each preserves the runtime value or exit. Retain q-shell's disclosures for the DoEvent context union, HelpKeyDown cursor local, ProcessPost work fields, repeated timer inactivity test, local far externs and paired client/resize rectangles. The previous ready pointer is gone. Inlining is unchanged. UpdateUserButtons expands DoUserButtonUpdate twice, DoMenuEntry expands ClearBookmarks, UpdateWindows and MYTIMERFUNC expand DrawRibbonMessage, MAINWNDPROC expands DoNextWindow twice, RedrawWindows three times and SetFancyCursor, and WINMAIN expands LoadFancyCursor. HelpKeyDown stays out of line.


## Follow-up | STRONG | _win_ClearObjToEOL

simtwo_diagnostic.c is the complete emulated follow-up source. Its OMF SHA-256 is a3c4e0be7fc6d9a7678fbb6f0b90416cb6914e4f7e9401bde7aea522bfe50a6c. It preserves all 40 peer bodies, the 290-byte span, frame 16h, the CX spill at +00DB and all 497 fixups. The 13 differing literals are +0071, +0091, +00CC, +00CD, +00CF, +00D0, +00D1, +00D8, +00DF, +00E4, +00E7, +00EC and +0107. There is no strict credit.

Separating the palette result into an int lets the inline window pointer take SI. C2 then sinks packing after the pen fetch, the local frame grows to 18h and the body to 306 bytes. A char instead takes 296 bytes and changes the extension. Keeping both the low or high half in a separate expression and sequencing the color copy in the clamp still lets C2 move the assignment. A saved y with a single packed variable reproduces the store at +00DB but shares the pointer home again. The new best retains the earlier overwrite dependency and explicitly unlocks and returns on a failed bottom check. The compiler shares the final unlock and changes both palette-index selections to their correct register. The window and pen still exchange SI and DI, and DX still participates in the broadcast. The first different decision is still the window offset register at +0070. The repeated unlock exit and reuse of top and left are diagnostic steering.

## Follow-up | NEGATIVE | _SaveGame

The Win16 import is __dos_getdiskfree. No _getdrive or _chdrive call is present. Changing the drive formal to int, short or unsigned short retained the old conversion. Narrow or long formals alter the call sequence. The whole-file int version with a second statement subtracting 'A' - 1 has the same 624-byte body as the single-expression macro. Reading and reusing a signed char for the letter produces a byte stack slot, a DCh frame and a 616-byte function. Sharing that storage with a later success flag or message byte likewise changes the prefix or reloads. Changing only the table index to unsigned char produces independent byte extension work and loses the DEh spill. Selector extraction, bitfield tests and typed shift controls did not yield the target.

The most informative result is an unsigned-char operand for the entire macro. In that case the input goes to BL and the compiler clears BH. At the second C3 walk AX has no BX equivalent. Both MOV AX,BX instructions survive with the direct memory TEST. The prefix now lacks the required AL load, CBW and MOV BX,AX combination. The branch displacement falls from 08h to 07h and the alignment NOP disappears. The complete file still produces 624 bytes. The changed signedness is only a comparison control. The whole-unit controls change no peer body. RESULTS.json stores the first three unsigned register walks alongside the signed control in diagnostics.save_C3, with the same columns.

## Follow-up | Reproduction

- Run `python -B build/workers/t-tails/generate.py` to regenerate the two GR alternatives, shell.c and simtwo_diagnostic.c. The latter is for analysis only.
- Run `python -B build/workers/t-tails/reproduce.py --reuse-real` to regenerate sources, recompile in memory and compare against all saved stock objects. This complete invocation passed after the follow-up. Omit --reuse-real for the private real builds. The earlier --refresh option also refreshes the new drive, window, height and selected cursor controls.
- Run `python -B build/workers/t-tails/followup.py --reuse-real` to update only the follow-up section of an existing first-round RESULTS.json. units.shell has both import maps, hashes, per-public code observations, segment checks, failed OMF records and independent pointer evidence. The 13-literal control is preserved in type_and_lifetime.windows_whole.reference. units.win.latest now holds the third-pass delivery. units.save.whole_letter_controls has the three complete-file drive checks. followup.probes contains the reduced experiments. Their raw offsets, signatures and hashes are diagnostic and omit the placement proof a member requires. The saved first-round surveys and earlier diagnostics remain available.
- All outputs are confined to this worker directory. No publication, tool edits, object patching or changes to shared sources.


## Third pass | PROVEN | SIMTWO 0007:C0B2..E394

**Deliver simtwo.c.** It supersedes simtwo_diagnostic.c. The latter remains a negative control. Stock MSC 7.00 under Windows 3.1 produced the same 13,800-byte OMF as the three emulated passes. Both hashes are 4383f66aabd78d2a87f650c9cb48eae53cc8caef2d1740b0fa6c237a3ce3c3a6. Source SHA-256 is a499ca04e3ee17fe980bd592fa1c3e3c0968b67e2c7be2ece1a79a59f4610344. All 41 public starts match. All 40 peer raw bodies are unchanged. The final _win_ClearObjToEOL at 0007:D792 spans 290 bytes with 117/117 opcodes.

The strict check reports STRONGLY_SUPPORTED_MEMBER, 7667/7667 literal bytes, 497/497 semantic fixups and 77 LINK translations. No issues, scaffolds or stand-ins. The 8930-byte code contribution has 7400/7400 literal bytes and 489/489 fixups. Other contributions are _DATA at 000A:BD0C for 268 bytes, CONST at 000A:C6CC for 16 bytes with eight selectors, and _BSS at 000A:CC5C for two bytes. At the proof snapshot 29 bodies were already admitted. The 12 newly covered bodies are _win_IsWinOpen, _win_IsWinZoomed, _win_SetPalette, _RepointObjects, _win_LoadWindow, _win_Open, _win_Close, _win_FindObject, _win_GetEvent, _win_Swap, _win_ClearObjToEOL and _win_DoProxMenu.

generate.py reconstructs q-winobj's DOS-based core in memory, checks its input byte for byte and changes only _win_ClearObjToEOL. The c and top variables from the DOS src/window/object_attributes.c now survive through GBoxFill. Drop the earlier color and y copies. Retain the Win16 names and direct GBoxFill call. Inside the positive bottom test, unlock and return on a failed left test. Keep the positive right test followed by an explicit else that unlocks and returns. All paths unlock once and the pen x access stays conditional. The full inherited DOS delta and inline map are in ../q-winobj/REPORT.md, C0B2..E394. Both win_GetObjRect and win_ObjAddr still expand in the target. No common helper definition changes.

**Provenance recommendation is EXACT_STEERED.** The two horizontal exits steer the live ranges and final register substitution. Also retain q-winobj's initialization order in _win_Open for its SI/DI tie. The diagnostic palette-to-top overwrite and separate color and y locals are absent. The byte proof does not identify which historical C spelling produced these exits.

### STRONG | How the last three bytes moved together

The first 75 controls varied the bounds and the palette lifetime, including result pointers and the order of stores in inlined helpers. The old 13-byte residue persisted. Addressing the clamped y as a field alone gave 7650/7667 and 497/497. Grouping x and y changed operand sites and gave 7606/7705 and 470/497. Naming an internal table pointer or the returned object did not itself raise the inlined pointer's register priority. Moving the extra unlock from the bottom check to a failed left check changed the lifetimes of the drawing arguments.

| Source control | Frame | First spill | Effect |
|---|---:|---|---|
| Separate y copy and explicit left exit, x low | 12h | CX at +DB | Window home shares space with the coordinates. |
| Direct top and explicit left exit | 16h | CX at +DB | 7664/7667 literals, 497/497 fixups. |
| Direct top and both horizontal exits | 16h | CX at +DB | 7667/7667 literals, 497/497 fixups. |

The window offset gets SI with five uses and degree three. Its four-byte home at BP-0Ah interferes with both top and c. The first top range gets DI with three uses. The second gets DI with four. The palette value has thirteen uses in CX and two in the spilled range. This gives BP-2 for left, BP-4 for top, BP-6 for c, BP-8 for the window selector and BP-12h for r. C2 loads y at +D6, saves CX at +DB and saves DI at +EB, after the bottom check. The original signed palette loads, both byte moves and the three bounds tests survive.

The controls with direct top have the same final allocator choices. Their C3 histories differ. At entry to the C33216 register walker the sources of MOV BX, MOV BX and MOV AH alternate together. A single horizontal exit gives five walks, then AX, CX and AL in the final stream. Two horizontal exits give six walks, then CX, AX and CL. The added right-edge branch leaves 144 nodes at walk three instead of 142. Both streams finish with 142 nodes. The extra walk flips exactly the three ModR/M bytes at +A9, +BD and +CF. The last row of each saved trace is a pre-peephole observation, excluded from the walk count.

## Third pass | NEGATIVE | ANTEDIT 0003:8E56..A4BC

_SaveGame at 0003:A23E remains at 624 bytes versus 626. Its conditional displacement and the earlier exit displacement shorten when C3 removes MOV AX,BX at +80. _ClearLastFileName starts two bytes early. The stock reference remains 9ab4b12a2e0f0ebc95485627148ffa2108a85a1d86675cfdb8218364a5fa6646. RULED_OUT_MEMBER gives no strict literal or fixup counts. No candidate from this round warranted real CL confirmation.

The first 110 focused controls cover path element and pointer declarations, character and int lifetime, separate macro operand types, addressed values and conditional assignments. A prefix hit matches all twelve bytes before the __ctype offset field, through the addressing byte of TEST. A copy hit requires 8B C3 immediately after the short conditional jump. Of these controls, 34 reproduce the prefix, nine keep the copy there, and zero achieve both. Of the nine, eight load BL and clear BH. The ninth is an addressed int from an unsigned byte with a different stack layout. Reinterpreting an unsigned buffer through LPSTR returns the original signed code and loses the copy. A cast at the use of an intermediate byte need not recover the old stack layout.

| Complete emulated input | Bytes | __ctype site | Observation |
|---|---:|---:|---|
| unsigned char array or BYTE array, direct use | 624 | +7A | Both copies, zero extension. |
| BYTE array via LPSTR, or plain array via LPSTR | 624 | +7B | Same raw function as baseline, first copy gone. |
| Named LPSTR on the plain buffer | 632 | +84 | Different address calculation. |
| unsigned char from name[0], cast to char in the macro | 622 | +7F | Byte home disturbs the prefix. |
| int from an unsigned byte | 620 | +7D | Zero extension changes the input. |
| Same int cast back to char in the macro | 630 | +82 | The extra conversion remains. |

All eight complete emulations preserve the raw code of the other eleven functions. All are RULED_OUT_MEMBER. Body equality and placement are separate checks. In particular _ClearLastFileName follows the changed span. The whole-file controls are warning-free.

For all 43 prefix or copy hits the observer samples four C3 register walks at 4219C3h. The 34 signed-prefix controls have one normalized history. AX and BX remain equivalent over the memory TEST and JE. The BP-DEh reload becomes MOV AX,BX, then the second walk removes it. No choice among those signed forms breaks the equality. The seven raw CODE-segment matches of MOV BX,AX, optional word spill, direct indexed TEST and short conditional jump include just one immediately followed by MOV AX,BX, at 0003:A2B1. This byte-pattern observation is a comparison aid only.

A further 49 focused controls vary the classification branch, continuations and inlined return edges. Eight relational switch discriminators give C4144 or C4145 and are retained only as negative diagnostics. They all lose the required TEST. The most useful warning-free case is upper return char near *. Reversing the two helper returns leaves a reload on the opposite edge. C3 exposes MOV AX,BX before SUB at walk three and deletes it before walk four. The unchanged-letter arm also loses its separate reload. Duplicating the query on the two filename paths introduces a real intervening label, but emits two __ctype references and uses CX for the argument. These controls distinguish the drive problem from the alternating substitutions in the solved window function.

**Remaining question.** A useful next test would identify an actual late C3 rewrite that emits a word copy after the equivalence tests, or an instruction record that invalidates AX without changing the final TEST. Branch order alone only delayed elimination in the new controls. This evidence rules out the tested declarations and exits, without proving that the instruction stream is unreachable.

## Third-pass reproduction

- Run `python -B build/workers/t-tails/third.py` from the repository root. It regenerates simtwo.c, verifies the toolchain lock, compares fresh stock pass emulation with win.confirmed.obj, runs the whole-member gate, checks five complete window controls and records the late-pass traces. Add `--refresh` to recompile the focused controls and eight ANTEDIT inputs as well.
- The complete `reproduce.py --reuse-real` path also incorporates this pass. Omitting `--reuse-real` performs fresh private real builds. The focused run was used here to leave the shell integration evidence at its original snapshot. The table above for shell and the earlier survey report the matcher at the time of those tests. The integration worker owns any subsequent binding decisions.
- In RESULTS.json, solved.win and units.win.latest contain the strict result and proof-tool hashes. type_and_lifetime contains 230 window and 110 drive focus cases, the member comparisons and the window allocator records and C3 histories. Its save_edges entry contains the additional 49 branch controls and four multi-stage histories. Case counts include controls with identical code. Only complete member comparisons determine the verdict.

## Fact-register proposals | five lines per solved tail

### _MciOutWave | watched C2 argument trees
- The direct length member lets the following diagnostic call reuse the widened allocation size.
- A far pointer to that single member gives the store and the printed length the same indirect lvalue.
- C2 now nests the assignment inside the diagnostic argument before global register allocation.
- Argument evaluation pushes rootWnd first, then stores both length words and pushes their value.
- Keeping the original unsigned sample count removes the extra temporary while retaining the 788-byte body.

### MAINWNDPROC | common call and return placement
- Two direct READY calls followed by explicit default forwarding put the surviving call in the deactivation arm.
- Direct forwarding after the low-memory message makes its cleanup jump back to the READY cleanup.
- Forwarding cursor failure keeps wParam in memory and fixes the branch polarity after SetFancyCursor.
- Distinct zero exits for cursor and palette handlers put the shared SetCursor after the class-cursor lookup.
- Matching the inline signed formal and limiting point to mouse motion restore the SI test and stack homes.

### _AdjustWndMinMax | explicit unscaled height
- With one height local C2 reloads its old value separately on the two bypass edges.
- C3 combines those reloads, moves one behind the square assignment and shares the later height copy.
- A separate initial height and explicit bypass assignment move the unscaled reload behind both divisions.
- A local near pointer for the output copy keeps the reload in DI and the signed divisor in AX.
- Grouped rectangles preserve stack order while the height quotient jumps back to the square arm's DI assignment.

### _win_ClearObjToEOL | horizontal clipping and C3 register reuse
- Giving a failed left test its own unlock and return splits the packed color and ordinate ranges.
- Using top directly for drawing makes its home interfere with the inlined pointer and restores four frame bytes.
- The window takes SI, the pen takes DI and the color stays in CX until the spill after the pen read.
- An explicit failure return on the right test adds a C3 walk as the unlock exits merge.
- Equivalent register sources alternate on each walk, so that one extra walk fixes three palette operands together.
