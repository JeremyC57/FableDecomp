# P3_CPG_1: 1 scalar deleting destructors become Option S thin rows binding their ??_G spellings, 1 rows, 2 tracker moves

Built by the combined pipeline (tools/decomp_pipeline/linux_lane/lane_tools/pipeline5/pipeline.py, lane P3; proven and assembled by `respell_batch.py prep / build --headers --hand`).
Kit input `logs/P3_CPG_1.tsv`, `logs/HAND.tsv`, thin-row plan `logs/PLAN.json`, source edits `logs/edits.patch`. Built at 184e8cd590. Gated at 184e8cd590: `KIT_P3_CPG_1_GATES_PASS`, 252 s (`logs/gate_P3_CPG_1.log`).

**??_G thin rows (1).** Each row becomes `// Leaf:` plus one `#include "../src/compiled/..."` of a landed emitter whose `??_G` COMDAT is
leafeq-equal to the row's HEAD leaf (LEAFEQ.tsv, OPTION_S.tsv); every other landed emitter is comdat_cmp IDENTICAL to the parent's copy.
- 0x00444F20 `??_GCPlayerGui@@UAEPAXI@Z`: parent 0x0043A570; vftable 0x0123177C slot 0; callee 0x0043A570; name basis: egor_pdb_names, fablewin_pdb_names (one PDB name set).

**Headers.** No shared header changes.

**Addresses taken.** 00444f20.

**Reservation check.** `reserved.py --kit` (producer P3): no address of the kit belongs to another producer (plan6/queue, else plan5/assign) or plan5/assign/parked, is a plan5 RESERVED.tsv line of another lane, a SHARED_ROWS.tsv row without this lane, or a row of an unlanded pending or gated kit, active.txt.

**Moves (2).** 0043a570 split_fixable -> agree_pdb; 00444f20 split_fixable -> agree_pdb.

**Left.** 0 lines (LEFT.tsv).

## Handoff (P2 -> P3)
0x00444F20 was handed from P2 (main ruling (b) 2026-12-18; queue edit 558f7006b6 lists it explicitly in P3.tsv; 0x0043A570 SHARED_ROWS lanes A,B,C since 184e8cd590).
Survey by P3 (fresh, not P2's seed): two emitters pass LEAFEQ with the single pair ?Dtor@CPlayerGui@@QAEXXZ -> ??1CPlayerGui@@UAE@XZ: 0x0043A570
(the ??1 row itself) and 0x0043B570 (the ctor TU named in the handoff, chosen there while 0x0043A570 was reserved). gd_edit prefers the callee's own
row, so the thin row's parent is 0x0043A570. The thin row removes the stand-in ?Dtor@CPlayerGui@@QAEXXZ binding, so 0x0043A570 moves too.
DECISIONS lane: 0x00444F20 lane C (decisions_check: plan5 assign/c E1_rtti_emit_deleting_dtor), basis compiler (??_G); 0x0043A570 lane B.

## Landing
- Queue subject: `land: 1 scalar deleting destructors become Option S thin rows binding their ??_G spellings, 1 rows, 2 tracker moves (pipeline kit P3_CPG_1)`
- Body: `Combined naming pipeline (symbol map decisions, triage, autoport / ??_G recipe, respell_batch proof). ??_G thin rows (0x00741370 / 0x008D4720 precedent, each of a landed row of the same class whose TU emits the ??_G pick-any, leafeq against the HEAD leaf): 0x00444F20. No shared header changes. Built at 184e8cd590: 2 moves expected (split_fixable -> agree_pdb).`
