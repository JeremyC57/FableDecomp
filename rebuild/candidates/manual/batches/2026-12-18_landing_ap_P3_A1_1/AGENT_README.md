# P3_A1_1: 1 self rows move onto their shared class headers with their PDB spellings, 1 rows, 1 tracker moves

Built by the combined pipeline (tools/decomp_pipeline/linux_lane/lane_tools/pipeline5/pipeline.py, lane P3; proven and assembled by `respell_batch.py prep / build --headers --hand`).
Kit input `logs/P3_A1_1.tsv`, `logs/HAND.tsv`, thin-row plan `logs/PLAN.json`, source edits `logs/edits.patch`. Built at 1772606368. Gated at e93d723b18 (built at 1772606368; gd_gate moved BASE, no staged path or included header changed): `KIT_P3_A1_1_GATES_PASS`, 50 s (`logs/gate_P3_A1_1.log`).

**Autoport rows (1).** 0x007BED90 `?SetDieInSeconds@CTCShotDefinitionBase@NThingShot@@IAEXM@Z`.

**Header opt-ins (1): the proof of each added declaration** (full records: `logs/autoport/<address>.json`).
- 0x007BED90 `?SetDieInSeconds@CTCShotDefinitionBase@NThingShot@@IAEXM@Z` in rebuild/include/engine/NThingShot_CTCShotDefinitionBase.h: guarded `#ifdef`, add-only, off by default; sizeof with / without the opt-in 156 / 156 (unchanged); non-virtual declaration: no vftable slot, no layout change.

**Headers.** Guarded add-only opt-in declarations added to rebuild/include/engine/NThingShot_CTCShotDefinitionBase.h.

**Addresses taken.** 007bed90.

**Reservation check.** `reserved.py --kit` (producer P3): no address of the kit belongs to another producer (plan6/queue, else plan5/assign) or plan5/assign/parked, is a plan5 RESERVED.tsv line of another lane, a SHARED_ROWS.tsv row without this lane, or a row of an unlanded pending or gated kit.

**Moves (1).** 007bed90 split_fixable -> agree_pdb.

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: 1 self rows move onto their shared class headers with their PDB spellings, 1 rows, 1 tracker moves (pipeline kit P3_A1_1)`
- Body: `Combined naming pipeline (symbol map decisions, triage, autoport / ??_G recipe, respell_batch proof). Autoport self rows: 0x007BED90 NThingShot::CTCShotDefinitionBase::SetDieInSeconds. Opt-in declarations (each add-only, guarded, sizeof unchanged; a virtual one proven an override of a base slot): 0x007BED90. Guarded add-only opt-in declarations added to rebuild/include/engine/NThingShot_CTCShotDefinitionBase.h. Built at 1772606368: 1 moves expected (split_fixable -> agree_pdb).`
