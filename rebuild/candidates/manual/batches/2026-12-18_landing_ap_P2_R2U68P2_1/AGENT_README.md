# P2_R2U68P2_1: CTCHeroOpinionDeedLog::RemoveDeed and RemoveCrimeFromVillage lose their last stand-in caller (binder declaration ports through engine/CTCHeroOpinionDeedLog.h), 1 row, 2 tracker moves

Built by the combined pipeline (tools/decomp_pipeline/linux_lane/lane_tools/pipeline5/pipeline.py, lane P2; proven and assembled by `respell_batch.py prep / build --headers --hand`).
Kit input `logs/P2_R2U68P2_1.tsv`, `logs/HAND.tsv`, thin-row plan `logs/PLAN.json`, source edits `logs/edits.patch`. Built at 687bbb3a2c. Gated at 687bbb3a2c: `KIT_P2_R2U68P2_1_GATES_PASS`, 53 s (`logs/gate_P2_R2U68P2_1.log`).

**Kit row (1).** 0x006C6010 (the binder; its own self `?ClearDeed@CDeedOwner_006c6010@@QAEXXZ` is unchanged, the pipeline lists it under autoport only because it is the row edited). Queue unit batch:P2:R2:003 (order 68); unattended hport run (tool first), no hand edit.

**Binder declaration ports (2 records).** 0x006C59E0 `?RemoveDeed@CTCHeroOpinionDeedLog@@QAEXJ@Z` (binder rows 0x006C6010), 0x006C5F80 `?RemoveCrimeFromVillage@CTCHeroOpinionDeedLog@@QAEXJ@Z` (binder rows 0x006C6010). Edit (hport/brebind.py): each binder row calls the class member through its PDB declaration (shared header, a guarded add-only opt-in where the header lacked it, or the row's own class where no shared header exists) instead of a stand-in; whole object equal under the rename (objeq_rename), log `logs/brebind.jsonl`.

**Headers.** Guarded add-only opt-in declarations added to rebuild/include/engine/CTCHeroOpinionDeedLog.h.

**Addresses taken.** 006c6010.

**Reservation check.** `reserved.py --kit` (producer P2): no address of the kit belongs to another producer (plan6/queue, else plan5/assign) or plan5/assign/parked, is a plan5 RESERVED.tsv line of another lane, a SHARED_ROWS.tsv row without this lane, or a row of an unlanded pending or gated kit, active.txt.

**Moves (2).** 006c59e0 split_fixable -> agree_pdb; 006c5f80 split_fixable -> agree_pdb.

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: P2_R2U68P2_1, CTCHeroOpinionDeedLog::RemoveDeed and RemoveCrimeFromVillage lose their last stand-in caller through binder declaration ports on the shared header, 1 row, 2 tracker moves (PLAN6 hport kit P2_R2U68P2_1)`
- Body: `Combined naming pipeline (symbol map decisions, triage, autoport / ??_G recipe, respell_batch proof). hport binder ports in row 0x006C6010 (its self unchanged) to CTCHeroOpinionDeedLog::RemoveDeed 0x006C59E0 and RemoveCrimeFromVillage 0x006C5F80. Guarded add-only opt-in declarations added to rebuild/include/engine/CTCHeroOpinionDeedLog.h. Built at 687bbb3a2c: 2 moves expected (split_fixable -> agree_pdb).`
