# run fina (agent DEF75, 2026-12-09): 0x00859A20 FinishAction: all ten public non-virtual binders onto the PDB protected virtual; ten selfs become the PDB virtual overrides

HAND_TABLE_CHANGES: 0 lines. No header change. Tests unchanged (self-contained models that do not include the row), not shipped. No catalog or descriptive change; relabel.tsv empty. SELF_SYMBOLS: 10 lines. 11 tracker moves. T3_PULL: 0 lines. Base wt_T1B2 at d25509e7fb.
Rows (10; rowchk + bchk + bchk2 2026-12-09: UNMATCHED 0, B pools 0, no B claim, not a landed row of any acctB / hand3c / landB batch (every file searched), T3 and claims as listed in evidence/ROWCHK.txt): 008c55b0 008c8f70 008c91e0 008cd820 008cda30 008cf610 008cf700 008ec470 008ec700 008f47e0.

| row | self (old = new) | change |
|---|---|---|
| 0x008C55B0 | `?FinishAction@CCreatureAction_ScorpionCharge@@UAEXXZ` (old `?FinishAction@CCreatureAction_ScorpionCharge@@QAEXXZ`) | self respell + access fix (queue lines 894 3873 3888 7593 12970 13811 on 0x00859A20): the row-local CCombatActionBase declared FinishAction public non-virtual (?FinishAction@CCombatActionBase@@QAEXXZ) |
| 0x008C8F70 | `?FinishAction@CCreatureAction_BanditKingStuck@@UAEXXZ` (old `?FinishAction@CCreatureAction_BanditKingStuck@@QAEXXZ`) | self respell + access fix (queue lines 894 3873 3888 7593 12970 13811 on 0x00859A20): the row-local CCombatActionBase declared FinishAction public non-virtual (?FinishAction@CCombatActionBase@@QAEXXZ) |
| 0x008C91E0 | `?FinishAction@CCreatureAction_BanditKingStuckGetHit@@UAEXXZ` (old `?FinishAction@CCreatureAction_BanditKingStuckGetHit@@QAEXXZ`) | self respell + access fix (queue lines 894 3873 3888 7593 12970 13811 on 0x00859A20): the row-local CCombatActionBase declared FinishAction public non-virtual (?FinishAction@CCombatActionBase@@QAEXXZ) |
| 0x008CD820 | `?FinishAction@CCreatureAction_BattleChargeImpact@@UAEXXZ` (old `?FinishAction@CCreatureAction_BattleChargeImpact@@QAEXXZ`) | self respell + access fix (queue lines 894 3873 3888 7593 12970 13811 on 0x00859A20): the row-local CCombatActionBase declared FinishAction public non-virtual (?FinishAction@CCombatActionBase@@QAEXXZ) |
| 0x008CDA30 | `?FinishAction@CCreatureAction_BattleChargeMiss@@UAEXXZ` (old `?FinishAction@CCreatureAction_BattleChargeMiss@@QAEXXZ`) | self respell + access fix (queue lines 894 3873 3888 7593 12970 13811 on 0x00859A20): the row-local CCombatActionBase declared FinishAction public non-virtual (?FinishAction@CCombatActionBase@@QAEXXZ) |
| 0x008CF610 | `?FinishAction@CCreatureAction_TentacleRise@@UAEXXZ` (old `?FinishAction@CCreatureAction_TentacleRise@@QAEXXZ`) | self respell + access fix (queue lines 894 3873 3888 7593 12970 13811 on 0x00859A20): the row-local CCombatActionBase declared FinishAction public non-virtual (?FinishAction@CCombatActionBase@@QAEXXZ) |
| 0x008CF700 | `?FinishAction@CCreatureAction_TentacleStrikeInto@@UAEXXZ` (old `?FinishAction@CCreatureAction_TentacleStrikeInto@@QAEXXZ`) | self respell + access fix (queue lines 894 3873 3888 7593 12970 13811 on 0x00859A20): the row-local CCombatActionBase declared FinishAction public non-virtual (?FinishAction@CCombatActionBase@@QAEXXZ) |
| 0x008EC470 | `?FinishAction@CCreatureAction_UndeadRiseUp@@UAEXXZ` (old `?FinishAction@CCreatureAction_UndeadRiseUp@@QAEXXZ`) | self respell + access fix (queue lines 894 3873 3888 7593 12970 13811 on 0x00859A20): the row-local CCombatActionBase declared FinishAction public non-virtual (?FinishAction@CCombatActionBase@@QAEXXZ) |
| 0x008EC700 | `?FinishAction@CCreatureAction_UndeadReturnToEarth@@UAEXXZ` (old `?FinishAction@CCreatureAction_UndeadReturnToEarth@@QAEXXZ`) | self respell + access fix (queue lines 894 3873 3888 7593 12970 13811 on 0x00859A20): the row-local CCombatActionBase declared FinishAction public non-virtual (?FinishAction@CCombatActionBase@@QAEXXZ) |
| 0x008F47E0 | `?FinishAction@CCreatureAction_DragonTakeOffIntoFlying@@UAEXXZ` (old `?FinishAction@CCreatureAction_DragonTakeOffIntoFlying@@QAEXXZ`) | self respell + access fix (queue lines 894 3873 3888 7593 12970 13811 on 0x00859A20): the row-local CCombatActionBase declared FinishAction public non-virtual (?FinishAction@CCombatActionBase@@QAEXXZ) |

## What
0x00859A20 `CCombatActionBase::FinishAction` is `?FinishAction@CCombatActionBase@@MAEXXZ` (protected virtual; Ego_r.pdb + FableWin.pdb; the self row and witness 0x008BA140 already spell it). The tracker showed one wrong binder (0x008CF610, the table witness of `...@@QAEXXZ`), but a table line keeps one witness per spelling: the compile census (evidence/CENSUS_compile.txt: all 201 landed sources that name both CCombatActionBase and FinishAction, compiled at HEAD with their catalog flags) finds **ten** objects referencing the QAEXXZ spelling. All ten are rows of this run. Each declared, in its row-local CCombatActionBase, `void FinishAction();` (public, non-virtual) and a non-virtual override in the derived action class.

Change per row (two declaration lines, no body change): the base member becomes `protected: virtual void FinishAction();`, the override `virtual void FinishAction();`. Consequences:
- callee: QAEXXZ -> MAEXXZ in all ten (evidence/CENSUS_new_objects.txt: no new object references QAEXXZ; evidence/COPYCMP_head_new.txt: bytes equal, same relocation offsets and types, only that substitution plus the self rename);
- self: each row's own symbol goes `?FinishAction@<Class>@@QAEXXZ` -> `...@@UAEXXZ`, the spelling both PDBs carry for all ten classes (evidence/PDB_names.txt) and the tracker's `emit` suggestion (RTTI): ten self respells (SELF_SYMBOLS.tsv, RESULTS old -> new). No table line binds any of the ten old selfs (the functions are reached through vtables only).
- The qualified `CCombatActionBase::FinishAction()` call stays a direct call. Every row-local CCombatActionBase already had virtual members, so no layout changes (10 of 10 RELOCATION_MATCH PASS).

## Decision point: five short vtable copies grow by one slot
Five of the rows build a temporary of ANOTHER action class through an inline constructor and so emit that class's vtable as a short pick-any COMDAT from the row-local model (`v00`, destructor): 008c8f70 / 008c91e0 `??_7CCreatureAction_BanditKingUnstuck@@6B@`, 008cf610 `??_7CCreatureAction_TentacleIdle@@6B@`, 008cf700 `??_7CCreatureAction_TentacleStrikeLoop@@6B@`, 008ec700 `??_7CCreatureAction_UndeadIdleUnderground@@6B@`. Making the base FinishAction virtual (the only way to spell MAEXXZ) adds a third slot to these stand-in tables: 8 -> 12 bytes, one more relocation (to `?FinishAction@CCombatActionBase@@MAEXXZ`), evidence/COPYCMP_head_new.txt ("bytes DIFFER", the only non-identical sections besides the self rename). The tables were already wrong-size stand-ins (retail's are full tables; vtgate2 / vtmi BAD at HEAD and new for exactly these five rows; T3 nf459 "short COMDAT vftables" family debt) and nothing derives slot facts from them (witness: no slot pairs). The leaf code and its relocations are byte-identical. If the coordinator does not want that debt to change shape, the fallback is to land the five rows without a vtable copy (008c55b0 008cd820 008cda30 008ec470 008f47e0) and keep the QAEXXZ table line with its witness 0x008CF610: say so and I (or the successor) re-cut the run; the queue lines then stay partial.

## Evidence / inference
- Names: two PDBs for the callee and for each of the ten selfs.
- Inferred: nothing in the names. The census candidate list is a grep (files naming both identifiers); a row that reaches 0x00859A20 through some other spelling of the class would be listed by the tracker as another table spelling, and there is none.
- T3 nf374 on 0x00859A20 still names binder 0x0085BAF0 "left": that row already binds MAEXXZ (its source says so; the compile census lists it under spelling 1) but keeps a generated extern "C" self. Not touched; after this run the address has one spelling, so the line's binder part is answered. Coordinator: re-read nf374.

## Not done / inherited (all identical at HEAD)
- relsym 9 problems (the `v00` stand-in slots of the row-local models and `??_GCIntelligentPointer`), vtgate2 / vtmi BAD on five rows (008c8f70 008c91e0 008cf610 008cf700 008ec700), strict 0 (row-local models). The witness stage grades 5 of the 10 rows: the same five rows are NOPRECHECK (its clang syntax pre-check fails on them at HEAD too; the grade's clang gate compares against HEAD and passes).
- passchk "2 bad" (008c55b0, 008f47e0): tests are HEAD's, unchanged and not shipped; the tool misreads pass strings printed through a format (F-DEF74-8).
- pk NEQ `?GetPItem@CCreaturePointer@@...` 0x00A01B50 in 008c8f70 / 008c91e0 is HEAD's.
- Tests keep their own self-contained non-virtual models.

## Table (TABLE_CHANGES, 1 lines: 1 deletes, 0 adds)
- delete `?FinishAction@CCombatActionBase@@QAEXXZ` -> 00859a20 (witness 008cf610)
- Census before the delete: evidence/CENSUS_compile.txt (compile census at HEAD: ten objects reference the old spelling, all rows of this run) and evidence/CENSUS_new_objects.txt (none does after).

## Queue lines (evidence/QUEUE_STATUS_diff.txt, main tracker before v after)
- 894 | 566 | 00859a20 | ?FinishAction@CCombatActionBase@@MAEXXZ | partial -> closed
- 3873 | c708 | 00859a20 | ?FinishAction@CCombatActionBase@@MAEXXZ | partial -> closed
- 3888 | c706 | 00859a20 | ?FinishAction@CCombatActionBase@@MAEXXZ | partial -> closed
- 7593 | land1011bb | 00859a20 | ?FinishAction@CCombatActionBase@@MAEXXZ | partial -> closed
- 12970 | land1122nf253 | 00859a20 | ?FinishAction@CCombatActionBase@@MAEXXZ | partial -> closed
- 13811 | nf458 | 00859a20 | ?FinishAction@CCombatActionBase@@MAEXXZ | partial -> closed

## Gates (evidence/)
- Non-strict: RELOCATION_MATCH PASS head 10, new 10, after 10 of 10 rows. Strict: head 0, new 0; verdict lines identical at head and new (R-NFB11-3: strict exactly as at HEAD).
- relsym: head `relsym: 10 objects, 9 problems, 0 vftables unbound at the retail address`; new `relsym: 10 objects, 9 problems, 0 vftables unbound at the retail address`; after `relsym: 10 objects, 9 problems, 0 vftables unbound at the retail address`.
- pk (main tables + run): 1 distinct NEQ: 00a01b50 `?GetPItem@CCreaturePointer@@QBEPAVCThingCreatureBase@@XZ` (each also at HEAD: PK_WORKTREE.txt head column; postsim). postsim holds: 0.
- purity: wl/purity.py classify, HEAD (orig/) / new (rows/): 008c55b0 genuine/genuine 008c8f70 genuine/genuine 008c91e0 genuine/genuine 008cd820 genuine/genuine 008cda30 genuine/genuine 008cf610 genuine/genuine 008cf700 genuine/genuine 008ec470 genuine/genuine 008ec700 genuine/genuine 008f47e0 genuine/genuine
- passchk: passchk: 2 bad; ppcheck: 10 same / 0 DIFF; vtgate2 / vtmi: see VTGATE2.txt.
- land_check pre: PASS pre: /tmp/claude-0/-home-user-FableDecomp/40effb6c-294b; rest: PASS (after the claim check).
- witness: {'reproduced': 4, 'reproduced_leaf': 4, 'table_lines': 4, 'not_graded': 5}; missing pairs: 0.
- Tracker (main, fresh before): 00859a20 split_fixable -> agree_pdb; 008c55b0 rtti_identified -> agree_pdb; 008c8f70 rtti_identified -> agree_pdb; 008c91e0 rtti_identified -> agree_pdb; 008cd820 rtti_identified -> agree_pdb; 008cda30 rtti_identified -> agree_pdb; 008cf610 rtti_identified -> agree_pdb; 008cf700 rtti_identified -> agree_pdb; 008ec470 rtti_identified -> agree_pdb; 008ec700 rtti_identified -> agree_pdb; 008f47e0 rtti_identified -> agree_pdb.
