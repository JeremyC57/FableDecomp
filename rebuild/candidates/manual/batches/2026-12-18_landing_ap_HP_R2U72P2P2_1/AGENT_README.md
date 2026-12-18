# HP_R2U72P2P2_1: 1 binder rows call the PDB member declaration instead of a stand-in, 1 rows, 1 tracker moves

Built by the combined pipeline (tools/decomp_pipeline/linux_lane/lane_tools/pipeline5/pipeline.py, lane P2; proven and assembled by `respell_batch.py prep / build --headers --hand`).
Kit input `logs/HP_R2U72P2P2_1.tsv`, `logs/HAND.tsv`, thin-row plan `logs/PLAN.json`, source edits `logs/edits.patch`. Built at b58b287640. Gated at b58b287640: `KIT_HP_R2U72P2P2_1_GATES_PASS`, 48 s (`logs/gate_HP_R2U72P2P2_1.log`).

**Binder declaration ports (1 records).** 0x00CBE2FF `?IsDistanceBetweenThingsUnder@@YI_NABVCScriptThing@@0M@Z` (binder rows 0x00D9C2B0). Edit (hport/brebind.py): each binder row calls the class member through its PDB declaration (shared header, a guarded add-only opt-in where the header lacked it, or the row's own class where no shared header exists) instead of a stand-in; whole object equal under the rename (objeq_rename), log `logs/brebind.jsonl`.

**Other owners (1).** 00d9c2b0 (includers or binders respell_batch carried).

**Headers.** No shared header changes.

**Addresses taken.** 00d9c2b0.

**Reservation check.** `reserved.py --kit` (producer P2): no address of the kit belongs to another producer (plan6/queue, else plan5/assign) or plan5/assign/parked, is a plan5 RESERVED.tsv line of another lane, a SHARED_ROWS.tsv row without this lane, or a row of an unlanded pending or gated kit, active.txt.

**Moves (1).** 00cbe2ff split_fixable -> agree_pdb.

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: 1 binder rows call the PDB member declaration instead of a stand-in, 1 rows, 1 tracker moves (pipeline kit HP_R2U72P2P2_1)`
- Body: `Combined naming pipeline (symbol map decisions, triage, autoport / ??_G recipe, respell_batch proof). No shared header changes. Built at b58b287640: 1 moves expected (split_fixable -> agree_pdb).`
