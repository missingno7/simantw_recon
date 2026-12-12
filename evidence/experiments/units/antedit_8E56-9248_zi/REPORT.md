# _SaveGame solved under unit-zi

**STRONGLY_SUPPORTED_MEMBER, EXACT_STEERED.** The complete source is [save_load.c](save_load.c). Real MSC 7.00 and instruction-level emulation agree byte for byte. All 6,828 ordinary bytes, 726 fixups and 2,187 aligned opcodes match. All 12 public sizes and spans agree. _SaveGame is 626 bytes with 253/253 opcodes. Only the disk query expression differs from the original M87 source used for this investigation. No publication or executable rebuild was performed.

**Steering disclosure for the supervisor.** Six repeated `(unsigned)name[0]>65535U` disjuncts keep a branch reference to the lowercase reload for all four C3 register walks. Three repeated `(unsigned)useLast<=65535U` conjuncts give the comparison group a different operand and destination and keep the last branch from becoming a jump to the next label too soon. The groups are a redundant true condition joined to `islower(name[0])` by logical AND. All nine comparisons, all their branches and the extra label disappear. Their purpose is to delay C3's local cleanup until it will no longer revisit MOV AX,BX.

The first group is always false and the second always true for 16-bit unsigned. Only the selected lowercase path even evaluates the extra condition. The operands are ordinary initialized values without side effects. Classification still uses the signed byte and subtraction still uses the promoted signed value, including for high-bit inputs. The added unsigned casts apply only to the guards. The source retains M87's line count and filename-dependent CodeView can be reproduced. The spelling is deliberate steering. No evidence identifies the historic C spelling.

| Evidence | Result |
| --- | --- |
| [save_load.check.txt](save_load.check.txt) | `unit_check.py --segment FILES --profile unit-zi --real` with INPUT.C. Identical real and emulated OMF. Strict FILES placement at 0003:8E56, 5734 bytes, 4628/4628 code literals and 399/399 code fixups, all other contributions exact |
| [confirmed.json](confirmed.json) | Separate real stock CL run as SAVE.C, the M87 manifest stem. Independently checked complete member from the real object, same strict result and no compiler diagnostics |
| Candidate source SHA-256 | `ef278c58a0f3d814159356f803387704b9bbd1f6e04a9f6580fc312f91eff345` |
| SAVE.C object SHA-256 | `0f1556b954b600d2f812893c731e560f77492fd31eaa9672db35f91d7dfc7fea` |
| INPUT.C object SHA-256 | `8efaaffd77a133f89bfa3917615dcd75173b53b0b1c3b7e2a587a1d2fda56c28` |

## What preserved the copy

**Mechanism A was sufficient.** The last register walk sees a genuinely referenced label at the instruction that will land at +0080. No AX write between the forward copy and the reverse copy is needed. The last walk still sees a comparison on the far side of the final JA. It prevents the jump-to-next-label rule from firing. Three further local passes run without register tracking, two of them deleting code.

The condition can be read as `islower(c) && (P || P || P || P || P || P || (Q && Q && Q))`, where P is the impossible unsigned test of c and Q is the unsigned upper bound on useLast. The following is the C3 stream after the first jump pass. The original signed load and spill precede it.

```text
TEST byte [BX+_ctype+1],2
JE unchanged
6 times    CMP [BP-DEh],FFFFh / JA lower
3 times    CMP [BP+6],FFFFh   / JA unchanged
lower      MOV AX,[BP-DEh] / SUB AX,20h / JMP join
unchanged  MOV AX,[BP-DEh]
join       MOV [BP-2],AX
```

Local cleanup compares two successive CMP/Jcc pairs at 425A74. It recognizes equal comparisons at 425A93, deletes the second comparison at 425AA2, and can delete one of two equal branches via 425AD3. A lone unsigned JA following a comparison with FFFFh is impossible. 425AE6..425B1E removes that branch via 4257B3. A later pass finds the unused comparison through 425A10 and 420E84, then removes it via 4257B3. The second operand group separates the surviving JA to lower from the lower label while this takes place.

| Outer iteration | Register budget on entry | P CMP / JA after local | Q CMP / JA after local | Register walks | Decisive event |
| --- | ---: | ---: | ---: | --- | --- |
| 1 | 2 | 3 / 3 | 2 / 1 | 1, 2 | The first walk collects label state. Walk two changes both spill loads to MOV AX,BX at 421F25 |
| 2 | 2 | 2 / 1 | 1 / 1 | 3 | Lower still has one incoming edge. Register budget falls to 1 |
| 3 | 1 | 1 / 1 | 1 / 0 | 4 | Last walk sees JA 1009CFA to L100A075, then CMP [BP+6],FFFFh, then the label. Register budget reaches 0 |
| 4 | 0 | 1 / 0 | 0 / 0 | none | 4257B3 drops JA 1009CFA and CMP 1009FBE. 413B4A drops L100A075 with an empty list |
| 5 | 0 | 0 / 0 | 0 / 0 | none | 4257B3 drops CMP BX,FFFFh at 1009C25 |
| 6 | 0 | 0 / 0 | 0 / 0 | none | No further local changes. Exit to the return pass |

Addresses here are C33216 virtual addresses or node IDs for this particular SAVE.C compile. Node 100A094 survives as the first MOV and 100A124 as the second. At both nodes in both walks 3 and 4, AX lists BX, BX lists only the spill and the skip flag is clear. The actual lookup results at 421FB4, 421FCC and 421FFA are **1, 0, 0** in all four instances. No reciprocal equality and no common descriptor means no deletion at 42289E. The original plain unit instead gets **1, 1** at the first copy on walk two. For why a label keeps only one representative, see [ROUND1.md](ROUND1.md).

This also explains the near misses. In `pair_and3` the three P comparisons collapse one iteration too soon. Walk four deletes the first copy. In `multiple_ja` the jump phase changes the control flow when the budget is already zero, which forces another register walk. In `loopin3` a label and a CMP really do disappear after the last walk, but C2 moved the subtraction out of the loop. The winning expression places the extra incoming edge at the reload and keeps both reloads in AX.

## Ordered C3 passes and possible late removals

1. **Preparation.** 4137D8 starts two budgets at 2. 420C50 normalizes byte operands. 413879 starts an outer iteration.
2. **Control flow.** 413885 calls 413948. It handles dead instructions after jumps (414154), jumps to the following label (414438), inversion of a branch over a jump (414478), threading (414504), block movement and suffix sharing (4142F4 and 4141E4). The iteration saves the change flag in ESI. A changed jump pass forces a visit to 421950 even at zero budget. In the winner the first pass removes one duplicate result store at 413733 and redirects the join at 4143AA. Both reload nodes already exist. Neither comes from late cross-jumping.
3. **Local peepholes and labels.** 41389A calls 413A78, including 42512C for instructions. This phase can still remove code after the last register visit. It can fold comparisons and branches, drop unused flag producers, remove empty labels at 413B4A, coalesce adjacent labels, and remove redundant line records. Its dirty bit is saved separately at [EBP-4]. It requests another outer iteration without itself forcing a register walk. This separation is the key finding. A line marker (kind 5) or ordinary /Zi block marker does not clear equality. The subtype 24h special skip/reset at 421B28 is absent here.
4. **Liveness.** 4138BA calls 4236A4 when the jump phase changed or the liveness budget is nonzero. Its edits, including dead loads and stores, affect the shared dirty flag before the register decision. Its budget decreases on a quiet jump/liveness iteration. It therefore reaches zero no later than the register budget. In `ax_guard` a temporary definition of AX survives walks 1 and 2. Liveness removes it at 424CF1 before walk 3, then the copy dies. MOV CX,DS remains in the gap, giving 6826/6828 literals. This was a useful negative for mechanism B.
5. **Registers.** 4138CF chooses a walk if ESI or EDI is nonzero. 4138D7 and 4138E2 are the only calls to 421950. The second runs only on the first iteration. 421B64 dispatches MOV to 421E90. 42289E calls 413630 to delete a redundant copy. 414AF0 marks the deletion dirty. 4138EE..4138FB decrements EDI only when the jump pass and combined liveness/register work are quiet. 413906..413916 repeats on the saved local change, jump change or either remaining budget. The successful EDI sequence is 2, 2, 1, 0, 0, 0.
6. **Return expansion.** After convergence, 41391C calls 4231D0. It can replace an unconditional jump with a tiny return suffix, remove its old label and remove an unreachable suffix. 423414 also recognizes a short frame-only body. The suffix walk rejects calls and a length over six bytes. The two observed drops at 42339F and 4233D1 in the winning function are an exit jump and its label outside the query. The subtraction and disk call cannot be such a suffix.
7. **Loop motion and byte encoding.** 413921 calls 4276FC. 4279CC can move an ES load or split an LES and move its segment load, with a possible companion setup. There was no such operation in the query. 420D98 restores byte register encodings and calls 41318C for initial sizes. It does not erase word copies.
8. **Branch sizing and padding.** 413934 calls 413C74. 413F68 reduces the JE from 5 to 2 bytes and the arm JMP from 3 to 2. With [440140]=1, 420F98's DEC CX/JNE to LOOP deletion and 426890's shared long-branch rewrite are disabled. The label path at 413DBA calls 4234A8, which checks the previous significant node through 413280. An unconditional JMP before a label at an odd position causes 4234E4 and 423544 to insert a one-byte A9h padding node before the label, stepping back over line records. In sizing pass one this happens at section offset 146Fh, relative +0087. Pass two converges. 410908 emits the nodes, with 41099E handling the padding as 90h. The unchanged label is at 1470h. The emitted +0080..+0089 window is `8B C3 2D 20 00 EB 03 90 8B C3`.

**What the original bytes establish.** For this compiler path a visited, ordinary MOV AX,BX cannot reach the end with the plain fallthrough equivalences intact on its final visit. The stream had to avoid that deletion test, defeat it on the last visit, or acquire the copy later. This reconstruction proves a live reference followed by local-only cleanup is sufficient. The final bytes do not uniquely identify the historical intermediate stream or mandate these nine comparisons.

## Evidence and replay

[round2.json](round2.json) holds 82 complete-unit traces with the precise source replacement, node windows, iteration checkpoints, deletions, register states and emission addresses. [timeline.tsv](timeline.tsv) indexes them. A phase name denotes entry to that phase. A label marked off has disappeared by that checkpoint. The edits array gives its exact removal. Eight cases had a local deletion after their final register walk. The 73 wrong-length objects were rejected by length. Eight of the nine 626-byte cases failed the full comparison and one passed. No final recorded case has compiler diagnostics. Earlier counted for-loop spellings triggered C1035 and were superseded by the one-trip break form. The switch control uses an explicit integer result to avoid C4144. The duplicate-call control uses a later end anchor because the first call itself gets merged.

[postwalk.json](postwalk.json) is a separate survey of the 88 unit-zi manifest objects available at 17c3e2f2. M87 retained the original pinned hash during the work. All 88 object hashes agreed. Across 676 procedures and 2,865 register walks, three procedures continued with zero-budget cleanup and none of those three unlinked code in that cleanup. The return pass removed 362 jumps, 129 labels and three suffix instructions. Two late ES-motion calls occurred in M252. No final-walk spill substitution was seen there. The additional controlled inputs supplied the missing positive example. [late-decisions.txt](late-decisions.txt) records the pertinent unmodified compiler instructions.

From this directory, the first two commands below replay just the solution. `confirm.py` checks the saved trace against a new emulation and a real private SAVE.C compile. `round2.py` and `postwalk.py` reproduce the wider experiments with the original M87 and survey manifest. The older evidence in ROUND1.md describes the starting point.

```powershell
$env:TEMP = $PWD.Path
$env:TMP = $PWD.Path
python -B confirm.py
python -B ../../../tools/unit_check.py save_load.c --segment FILES --profile unit-zi --real
python -B round2.py
python -B timelines.py
python -B postwalk.py 0 90
```

No raw code, assembler, pragmas, volatile qualifiers, absolute-address casts, object patches, tracked writes or background builds were used to produce the solution.

