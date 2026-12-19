# HP_G1PP2_2: 2 self rows move onto their shared class headers with their PDB spellings, 2 rows, 2 tracker moves

Built by the combined pipeline (tools/decomp_pipeline/linux_lane/lane_tools/pipeline5/pipeline.py, lane P2; proven and assembled by `respell_batch.py prep / build --headers --hand`).
Kit input `logs/HP_G1PP2_2.tsv`, `logs/HAND.tsv`, thin-row plan `logs/PLAN.json`, source edits `logs/edits.patch`. Built at baec89c9b8. Gated at c466757d77: `KIT_HP_G1PP2_2_GATES_PASS`, 194 s (`logs/gate_HP_G1PP2_2.log`).

**Autoport rows (2).** 0x006A4CF0 `?OnDie@CThingPhysical@@MAEXXZ`, 0x007283F0 `?UpdateDecapitationStatus@CTCRandomAppearanceMorph@@QAEXXZ`.

**Header opt-ins (2): the proof of each added declaration** (full records: `logs/autoport/<address>.json`).
- 0x006A4CF0 `?OnDie@CThingPhysical@@MAEXXZ` in rebuild/include/engine/CThingPhysical.h: guarded `#ifdef`, add-only, off by default; sizeof with / without the opt-in 192 / 192 (unchanged); virtual: overrides base `CThing`, retail vftable slot 11 (a slot the base already has), base declaration as VC7.1 resolves it `?OnDie@CThing@@MAEXXZ` (same return type, convention, parameters, const).
- 0x007283F0 `?UpdateDecapitationStatus@CTCRandomAppearanceMorph@@QAEXXZ` in rebuild/include/engine/CTCRandomAppearanceMorph.h: guarded `#ifdef`, add-only, off by default; sizeof with / without the opt-in 44 / 44 (unchanged); non-virtual declaration: no vftable slot, no layout change.

**Headers.** Guarded add-only opt-in declarations added to rebuild/include/engine/CTCRandomAppearanceMorph.h, rebuild/include/engine/CThingPhysical.h.

**Addresses taken.** 006a4cf0 007283f0.

**Reservation check.** `reserved.py --kit` (producer P2): no address of the kit belongs to another producer (plan6/queue, else plan5/assign) or plan5/assign/parked, is a plan5 RESERVED.tsv line of another lane, a SHARED_ROWS.tsv row without this lane, or a row of an unlanded pending or gated kit, active.txt LF2.txt MC1.txt MC2.txt MC4.txt.

**Moves (2).** 006a4cf0 split_fixable -> agree_pdb; 007283f0 split_fixable -> agree_pdb.

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: 2 self rows move onto their shared class headers with their PDB spellings, 2 rows, 2 tracker moves (pipeline kit HP_G1PP2_2)`
- Body: `Combined naming pipeline (symbol map decisions, triage, autoport / ??_G recipe, respell_batch proof). Autoport self rows: 0x006A4CF0 CThingPhysical::OnDie, 0x007283F0 CTCRandomAppearanceMorph::UpdateDecapitationStatus. Opt-in declarations (each add-only, guarded, sizeof unchanged; a virtual one proven an override of a base slot): 0x006A4CF0, 0x007283F0. Guarded add-only opt-in declarations added to rebuild/include/engine/CTCRandomAppearanceMorph.h, rebuild/include/engine/CThingPhysical.h. Built at baec89c9b8: 2 moves expected (split_fixable -> agree_pdb).`
