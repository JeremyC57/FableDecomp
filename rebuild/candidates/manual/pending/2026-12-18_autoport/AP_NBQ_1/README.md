# AP_NBQ_1: 5 CNavBlockedQuadTreeNode self rows move onto engine/CNavBlockedQuadTreeNode.h and take their PDB spellings, 5 rows, 5 tracker moves

Autoport (codex_review/autoport/autoport.py), unit class:CNavBlockedQuadTreeNode. Kit input `logs/AP_NBQ_1.tsv`; source edits `logs/edits.patch` (written by the tool);
proven and assembled by `respell_batch.py prep / build --headers`.

**Rows.** 0x00A7D920 HasNeighbours, 0x00A7D930 GetRegionID, 0x00A7D940 GetNodeType, 0x00A7D970 RemoveRegionZero, 0x00A7D980 ConvertIndexesToPointers.

**Headers.** adds guarded add-only declarations to rebuild/include/engine/CNavBlockedQuadTreeNode.h.

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: 5 CNavBlockedQuadTreeNode self rows move onto engine/CNavBlockedQuadTreeNode.h and take their PDB spellings, 5 tracker moves (autoport kit AP_NBQ_1)`
- Body: `Autoport, unit class:CNavBlockedQuadTreeNode. 0x00A7D920 HasNeighbours, 0x00A7D930 GetRegionID, 0x00A7D940 GetNodeType, 0x00A7D970 RemoveRegionZero, 0x00A7D980 ConvertIndexesToPointers define the members of engine/CNavBlockedQuadTreeNode.h with their PDB signatures (source edits written by the tool, proven by respell_batch). adds guarded add-only declarations to rebuild/include/engine/CNavBlockedQuadTreeNode.h. Built at 19189dfaa1: 5 moves expected (rtti_identified -> agree_pdb), 0 lines left.`
