# PL_A2_1: 7 self rows move onto their shared class headers with their PDB spellings, 7 rows, 7 tracker moves

Built by the combined pipeline (codex_review/pipeline/pipeline.py; proven and assembled by `respell_batch.py prep / build --headers --hand`).
Kit input `logs/PL_A2_1.tsv`, `logs/HAND.tsv`, thin-row plan `logs/PLAN.json`, source edits `logs/edits.patch`. Built at be1edcb117. Gated at be1edcb117: `KIT_PL_A2_1_GATES_PASS`, 94 s (`logs/gate_PL_A2_1.log`).

**Autoport rows (7).** 0x006CDA90 `?PeekNavigatorPosition2D@CGroundNavigatorExternalInterface@@UBE?AVC2DVector@@XZ`, 0x008CFF10 `?GetAngleXY@CGameScriptThing@@UBEMXZ`, 0x008CFF30 `?IsUnconscious@CGameScriptThing@@UBE_NXZ`, 0x00A026B0 `?GetPointerFromHandle@CHandleBasedMemoryPool@@QAEPAXJ@Z`, 0x00A75C00 `?GetRegion@CNavSwitchableLeafNode@@UBEPBVCNavRegion@@XZ`, 0x00A75C10 `?GetPreferabilityCost@CNavSwitchableLeafNode@@UBEEXZ`, 0x00A84E20 `?AddNavigableNodeNeighbouringSwitchableNodeToRegion@CNavSwitchableLeafNode@@MAE_NPBVCNavRegion@@AAV?$list@PAVCANavQuadTreeNode@@V?$allocator@PAVCANavQuadTreeNode@@@std@@@std@@@Z`.

**Headers.** Guarded add-only opt-in declarations added to rebuild/include/engine/CNavSwitchableLeafNode.h.

**Addresses taken.** 006cda90 008cff10 008cff30 00a026b0 00a75c00 00a75c10 00a84e20.

**Reservation check.** `reserved.py --kit`: no address of the kit is in plan5 RESERVED.tsv, assign/codex, assign/b, assign/c or a lane PAUSE_STATE.

**Moves (7).** 006cda90 rtti_identified -> agree_pdb; 008cff10 rtti_identified -> agree_pdb; 008cff30 rtti_identified -> agree_pdb; 00a026b0 split_fixable -> agree_pdb; 00a75c00 rtti_identified -> agree_pdb; 00a75c10 rtti_identified -> agree_pdb; 00a84e20 rtti_identified -> agree_pdb.

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: 7 self rows move onto their shared class headers with their PDB spellings, 7 rows, 7 tracker moves (pipeline kit PL_A2_1)`
- Body: `Combined naming pipeline (symbol map decisions, triage, autoport / ??_G recipe, respell_batch proof). Autoport self rows: 0x006CDA90 CGroundNavigatorExternalInterface::PeekNavigatorPosition2D, 0x008CFF10 CGameScriptThing::GetAngleXY, 0x008CFF30 CGameScriptThing::IsUnconscious, 0x00A026B0 CHandleBasedMemoryPool::GetPointerFromHandle, 0x00A75C00 CNavSwitchableLeafNode::GetRegion, 0x00A75C10 CNavSwitchableLeafNode::GetPreferabilityCost, 0x00A84E20 CNavSwitchableLeafNode::AddNavigableNodeNeighbouringSwitchableNodeToRegion. Guarded add-only opt-in declarations added to rebuild/include/engine/CNavSwitchableLeafNode.h. Built at be1edcb117: 7 moves expected (rtti_identified/split_fixable -> agree_pdb).`
