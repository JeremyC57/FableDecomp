# P2_R2U71P2_1: CCompressorZlib::InternalCompress loses its last stand-in caller and CEnginePrimitiveOcclusionManager::CheckVisibilityResult takes its PDB spelling on the shared header, 2 rows, 1 tracker move

Built by the combined pipeline (tools/decomp_pipeline/linux_lane/lane_tools/pipeline5/pipeline.py, lane P2; proven and assembled by `respell_batch.py prep / build --headers --hand`).
Kit input `logs/P2_R2U71P2_1.tsv`, `logs/HAND.tsv`, thin-row plan `logs/PLAN.json`, source edits `logs/edits.patch`. Built at 3d122b7e30. Gated at 3d122b7e30: `KIT_P2_R2U71P2_1_GATES_PASS`, 62 s (`logs/gate_P2_R2U71P2_1.log`).

Queue unit batch:P2:R2:006 (order 71); unattended hport run (tool first), no hand edit. 0x00B2F8E0's self is ported and gated but its record does not move yet (another binder row still carries a stand-in).

**Autoport rows (1).** 0x00B2F8E0 `?CheckVisibilityResult@CEnginePrimitiveOcclusionManager@@QAEXAAVCEnginePrimitiveOcclusionInfo@@@Z`.

**Binder declaration ports (1 records).** 0x00A3AA40 `?InternalCompress@CCompressorZlib@@QAEKPBXKPAXK@Z` (binder rows 0x00A3ADD0). Edit (hport/brebind.py): each binder row calls the class member through its PDB declaration (shared header, a guarded add-only opt-in where the header lacked it, or the row's own class where no shared header exists) instead of a stand-in; whole object equal under the rename (objeq_rename), log `logs/brebind.jsonl`.

**Header opt-ins (1): the proof of each added declaration** (full records: `logs/autoport/<address>.json`).
- 0x00B2F8E0 `?CheckVisibilityResult@CEnginePrimitiveOcclusionManager@@QAEXAAVCEnginePrimitiveOcclusionInfo@@@Z` in rebuild/include/engine/CEnginePrimitiveOcclusionManager.h: guarded `#ifdef`, add-only, off by default; sizeof with / without the opt-in 56 / 56 (unchanged); non-virtual declaration: no vftable slot, no layout change.

**Other owners (1).** 00a3add0 (includers or binders respell_batch carried).

**Headers.** Guarded add-only opt-in declarations added to rebuild/include/engine/CCompressorZlib.h, rebuild/include/engine/CEnginePrimitiveOcclusionManager.h.

**Addresses taken.** 00a3add0 00b2f8e0.

**Reservation check.** `reserved.py --kit` (producer P2): no address of the kit belongs to another producer (plan6/queue, else plan5/assign) or plan5/assign/parked, is a plan5 RESERVED.tsv line of another lane, a SHARED_ROWS.tsv row without this lane, or a row of an unlanded pending or gated kit, active.txt.

**Moves (1).** 00a3aa40 split_fixable -> agree_pdb.

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: P2_R2U71P2_1, CCompressorZlib::InternalCompress loses its last stand-in caller and CEnginePrimitiveOcclusionManager::CheckVisibilityResult takes its PDB spelling through header opt-ins, 2 rows, 1 tracker move (PLAN6 hport kit P2_R2U71P2_1)`
- Body: `Combined naming pipeline (symbol map decisions, triage, autoport / ??_G recipe, respell_batch proof). Autoport self rows: 0x00B2F8E0 CEnginePrimitiveOcclusionManager::CheckVisibilityResult. Opt-in declarations (each add-only, guarded, sizeof unchanged; a virtual one proven an override of a base slot): 0x00B2F8E0. Guarded add-only opt-in declarations added to rebuild/include/engine/CCompressorZlib.h, rebuild/include/engine/CEnginePrimitiveOcclusionManager.h. Built at 3d122b7e30: 1 moves expected (split_fixable -> agree_pdb).`
