# HP_G1PP2_1: 2 self rows move onto their shared class headers with their PDB spellings, 2 rows, 2 tracker moves

Built by the combined pipeline (tools/decomp_pipeline/linux_lane/lane_tools/pipeline5/pipeline.py, lane P2; proven and assembled by `respell_batch.py prep / build --headers --hand`).
Kit input `logs/HP_G1PP2_1.tsv`, `logs/HAND.tsv`, thin-row plan `logs/PLAN.json`, source edits `logs/edits.patch`. Built at 9ee0a0e2c1. Gated at 9ee0a0e2c1: `KIT_HP_G1PP2_1_GATES_PASS`, 128 s (`logs/gate_HP_G1PP2_1.log`).

**Autoport rows (2).** 0x009A52B0 `?OnPreDeviceReset@CSystemManager@@QAEXXZ`, 0x009A52C0 `?OnPostDeviceReset@CSystemManager@@QAE_NXZ`.

**Header opt-ins (2): the proof of each added declaration** (full records: `logs/autoport/<address>.json`).
- 0x009A52B0 `?OnPreDeviceReset@CSystemManager@@QAEXXZ` in rebuild/include/engine/CSystemManager.h: guarded `#ifdef`, add-only, off by default; sizeof with / without the opt-in 384 / 384 (unchanged); non-virtual declaration: no vftable slot, no layout change.
- 0x009A52C0 `?OnPostDeviceReset@CSystemManager@@QAE_NXZ` in rebuild/include/engine/CSystemManager.h: guarded `#ifdef`, add-only, off by default; sizeof with / without the opt-in 384 / 384 (unchanged); non-virtual declaration: no vftable slot, no layout change.

**Headers.** Guarded add-only opt-in declarations added to rebuild/include/engine/CSystemManager.h.

**Addresses taken.** 009a52b0 009a52c0.

**Reservation check.** `reserved.py --kit` (producer P2): no address of the kit belongs to another producer (plan6/queue, else plan5/assign) or plan5/assign/parked, is a plan5 RESERVED.tsv line of another lane, a SHARED_ROWS.tsv row without this lane, or a row of an unlanded pending or gated kit, active.txt LF2.txt MC1.txt MC2.txt MC4.txt.

**Moves (2).** 009a52b0 split_fixable -> agree_pdb; 009a52c0 split_fixable -> agree_pdb.

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: 2 self rows move onto their shared class headers with their PDB spellings, 2 rows, 2 tracker moves (pipeline kit HP_G1PP2_1)`
- Body: `Combined naming pipeline (symbol map decisions, triage, autoport / ??_G recipe, respell_batch proof). Autoport self rows: 0x009A52B0 CSystemManager::OnPreDeviceReset, 0x009A52C0 CSystemManager::OnPostDeviceReset. Opt-in declarations (each add-only, guarded, sizeof unchanged; a virtual one proven an override of a base slot): 0x009A52B0, 0x009A52C0. Guarded add-only opt-in declarations added to rebuild/include/engine/CSystemManager.h. Built at 9ee0a0e2c1: 2 moves expected (split_fixable -> agree_pdb).`
