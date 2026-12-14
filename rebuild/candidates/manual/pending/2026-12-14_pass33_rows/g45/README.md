# Pass 33 rows kit g45: 0x0065A5BB CTCVillage::GetRegionLeavingDurationForCurrentCrimes on shared headers, landed as pick-any debt (2026-12-14)

Staged and gated; nothing landed. Base: HEAD 52bdf9b791. Gated by `land_check.sh` on a clean worktree at that HEAD (log
`logs/land_check.log`). The script is g44's, with the changes listed under "Script changes". No script from the Codex package was run.

## Why
0x0065A5BB is landed as NOT_GRADED. The row-local models of 10 classes fail strict headers, and the census found that it matches only
with the verify_and_land `/EHsc` sweep. Moving it onto shared headers leaves one pick-any NEQ: `?HasTC@CThing@@QBE_NW4ETCInterfaceType@@@Z`
(0x004118C0). Kit g49 holds the row with two failed probes. The coordinator ruled that the row lands under EXTRA_RULES 2026-11-24 ("a new
row whose leaf calls a NEQ copy identical to one already landed").

## What this kit does
- Row source (replace): g49's `probes/0065a5bb_shared_headers.cpp` with the old comment lines rewritten (a new Re-author block and a
  `// Pick-any:` note). It sits on the shared headers of its landed sibling 0x0065A41C CTCVillage::GetFineAmountForCurrentCrimes (same
  TU). Its define block is the sibling's, minus the FINEAMOUNT / CREGION_PREGIONDEF / `<string.h>` lines, plus three opt-ins:
  - `FABLE_RETAIL_CTCVILLAGE_REGIONLEAVINGDURATION` (new, below).
  - `FABLE_RETAIL_STLP_RB_INCREMENT_SIZE_OWNER_PASS27` (existing size scaffolding: the 0x004292C0 copy, EQ).
  - `FABLE_RETAIL_CVECTORMAP_LOWERBOUND_SPEED_OWNER` (existing speed scaffolding: the 0x0040F020 copy, EQ).
  - `// Flags: /EHsc`. The leaf is SAME at 203 B. The test is unchanged.
- `engine/CTCVillage.h` (replace, add-only): the opt-in `FABLE_RETAIL_CTCVILLAGE_REGIONLEAVINGDURATION` declares
  `long GetRegionLeavingDurationForCurrentCrimes();` as public. Sources: Ego_r.pdb 0x0069BFC6 and FableWin.pdb 0x02166124
  `?GetRegionLeavingDurationForCurrentCrimes@CTCVillage@@QAEJXZ`. It is a declaration only, with no layout change. Header equivalence
  (4b): of 154 includers, only the kit row preprocesses differently.
- `CATALOG_EDITS.tsv`: CompilerFlags `-` -> `/O2 /Oy /W3 /EHsc` (CRLF kept).
- `SELF_REPLACE.tsv`: same symbol, status NOT_GRADED -> RELOCATION_MATCH.
- `LABELS.tsv`: one line.
- `T3_ADD.tsv`: the 0x004118C0 T3 line, unit `pick-any debt (copy)` as the nf340 debt lines (step 8b appends it to
  `naming/T3_PORT_QUEUE.tsv`, which the coordinator's landing must stage; no tracker reads that file, so 8b cannot move the tracker).
- `PK_DEBT.tsv`: the one copy step 5 may excuse.
- `EXPECTED_MOVES.tsv`: 0x0065A5BB unmeasured -> agree_pdb (as measured).

## EXTRA_RULES 2026-11-24 conditions
1. **Same copy already landed (object level).** `tools/comdat_cmp.py` compares the row object's HasTC COMDAT with the HEAD object of landed
   0x0065A41C. land_check compiles that object in step 0d, before any kit file is applied. Result in `logs/COMDAT_CMP.txt`: IDENTICAL.
   - selection 2 / 2;
   - size 8 / 8;
   - bytes sha1 `25945de74dfca1c00081d9e357a439fbb7f5a071` on both;
   - one relocation, +4 type 20 `?test@?$bitset@$0BBC@@std@@QBE_NI@Z`, on both.

   Step 5 re-measures this on every run. A gained NEQ is excused only when PK_DEBT.tsv names its (row, symbol) and comdat_cmp exits 0
   against the named emitter's HEAD object. Every other gained NEQ still counts and stops the gate (`logs/PK_DEBT_used.txt`).
   Negative checks, replaying the step 5 loop on this run's pk files and objects: a header-only PK_DEBT.tsv keeps the line (1 gained, so
   the gate stops); an emitter object with one byte of the HasTC section flipped gives comdat_cmp `DIFFERENT` (rc 1) and keeps the line.
   Control with the real files: 0 kept.
2. **No fix on record.** Pass 33 g49 (commit 8c6a16af51, `FINDINGS.tsv` + `probes/`) holds the two measured probes:
   - (a) `FABLE_RETAIL_CTHING_HASTC_FORCEINLINE`: the 8-B copy is still emitted.
   - (b) `FABLE_RETAIL_TARGET_INFO_PASS30` + `..._HASTC_SPEED_OWNER_PASS27` without `FABLE_RETAIL_STLP_BITSET_TEST_DECL`: HasTC is EQ
     (58 B), but the leaf DIFFs (202 v 203) and bitset::test goes NEQ.
3. **Nothing else.** Measured on the land_check object (`lv/00/65/0065a5bb/0065a5bb.obj`):
   - `pickany_vs_retail.py` (nf355, `--leaf`; `logs/PICKANY_VS_RETAIL_0065a5bb.txt`): NEQ 004118c0 "not referenced by the leaf";
     EQ 004292c0, 0041c830, 0040f020.
   - `pk_all.py --leaf` (`logs/pk_all_0065a5bb.tsv`): the same four copies plus 19 NOADDR.
   - HEAD's object (`logs/pk_all_0065a5bb_HEAD.tsv`) had a NEQ at 0040f020, which this kit fixes.
4. **Booked.** The source carries the `// Pick-any:` note. The T3 line (`T3_ADD.tsv`, source `p33g45`, 0x004118C0) lists emitters
   0x0065A41C and 0x0065A5BB.

## Script changes (g44 -> g45)
- **0d:** PK_DEBT.tsv emitters are compiled from HEAD into `$L/debt/`.
- **5:** the PK_DEBT excuse described above. The summary line reports PK_DEBT copies apart from HEAD-shared copies.
- **8b:** T3_ADD.tsv lines are appended to T3_PORT_QUEUE.tsv; an identical line already there is skipped. This runs after the tracker
  gate.
- **4b:** the new include tree is passed as an absolute path (`$PWD/rebuild/include`). With the relative path, gcc drops the `-I`
  duplicate of the absolute `-idirafter` directory. `__FILE__` then expands to the absolute path, and equiv_check's
  `replace(tree,'TREE')` leaves the worktree prefix behind. That caused a false DIFF on 0076cce0 (src+test), 0093aa40 and 0093ab70;
  their token text is otherwise identical (checked). Tool note for the coordinator: equiv_check.py could take `os.path.abspath(tree)`
  itself.

## Gates (`land_check.sh`; `logs/`)
| Gate | Result |
|---|---|
| Grade + test, strict headers + strict leaf | 1 / 1 RELOCATION_MATCH, test PASS |
| Byte purity | no `__asm` / `naked` / `_emit` |
| Header equivalence (4b) | 154 includers; only 0x0065A5BB differs (`logs/EQUIV.tsv`) |
| pk_all `--leaf` | EQ 3, NOADDR 19, NEQ 0 gained; 1 PK_DEBT copy object-identical to 0x0065A41C's |
| vtgate2 | no vftable in the object |
| Residual binders (3b) | no TABLE_CHANGES replace / delete lines |
| Real VC7.1 link, owner | new object + 4 definers (0040f020 004118c0 0041c830 004292c0) v HEAD's object + the same: 0 v 0 LNK2005/LNK1169, 0 gained |
| Tracker | 1 move == `EXPECTED_MOVES.tsv`: 0x0065A5BB unmeasured -> agree_pdb; 0 addresses gain a spelling outside it |
| T3 | 1 line added |

Last line of a passing run: `P33_G45_GATES_PASS`.
