# P2_R1B_1: 1 self rows move onto their shared class headers with their PDB spellings, 1 rows, 1 tracker moves

Built by the combined pipeline (tools/decomp_pipeline/linux_lane/lane_tools/pipeline5/pipeline.py, lane P2; proven and assembled by `respell_batch.py prep / build --headers --hand`).
Kit input `logs/P2_R1B_1.tsv`, `logs/HAND.tsv`, thin-row plan `logs/PLAN.json`, source edits `logs/edits.patch`. Built at 184e8cd590. Gated at 184e8cd590: `KIT_P2_R1B_1_GATES_PASS`, 58 s (`logs/gate_P2_R1B_1.log`).

**Autoport rows (1).** 0x005DAD10 `?IsBlockBrokenOnBlock@CTCWeapon@@QBE_NABVCThing@@PBV2@1@Z`.

**Header opt-ins (1): the proof of each added declaration** (full records: `logs/autoport/<address>.json`).
- 0x005DAD10 `?IsBlockBrokenOnBlock@CTCWeapon@@QBE_NABVCThing@@PBV2@1@Z` in rebuild/include/engine/CTCWeapon.h: guarded `#ifdef`, add-only, off by default; sizeof with / without the opt-in 40 / 40 (unchanged); non-virtual declaration: no vftable slot, no layout change.

**Headers.** Guarded add-only opt-in declarations added to rebuild/include/engine/CTCWeapon.h.

**Addresses taken.** 005dad10.

**Reservation check.** `reserved.py --kit` (producer P2): no address of the kit belongs to another producer (plan6/queue, else plan5/assign) or plan5/assign/parked, is a plan5 RESERVED.tsv line of another lane, a SHARED_ROWS.tsv row without this lane, or a row of an unlanded pending or gated kit, active.txt.

**Moves (1).** 005dad10 split_fixable -> agree_pdb.

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: 1 self rows move onto their shared class headers with their PDB spellings, 1 rows, 1 tracker moves (pipeline kit P2_R1B_1)`
- Body: `Combined naming pipeline (symbol map decisions, triage, autoport / ??_G recipe, respell_batch proof). Autoport self rows: 0x005DAD10 CTCWeapon::IsBlockBrokenOnBlock. Opt-in declarations (each add-only, guarded, sizeof unchanged; a virtual one proven an override of a base slot): 0x005DAD10. Guarded add-only opt-in declarations added to rebuild/include/engine/CTCWeapon.h. Built at 184e8cd590: 1 moves expected (split_fixable -> agree_pdb).`
