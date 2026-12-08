# runs/invpc (DEF60): 0x00591E5E CTCInventory::ConstructScreenPC self flip, 1 row, gated on ruling R60-2

This was split out of run inv because it respells the binding of its callee 0x00590F0B. That address is account B's reserved row
(UNMATCHED_ROWS: reserved acctB B12A). B's row source is not touched.

| row | HEAD self | new self | slot |
|---|---|---|---|
| 0x00591E5E | `?ConstructScreenPC@CTCInventory@@QAEPAUCComponent@@PAU2@@Z` | `?ConstructScreenPC@CTCInventory@@UAEPAVCComponent@NUISystem@@PAV23@@Z` | 87 |

**Port.**
- The local CTCInventory / CManager model goes onto engine/CTCInventory.h's complete class and engine/NUISystem_CManager.h (`FABLE_RETAIL_CMANAGER`).
- The two calls are `SetInventory(this)` (slot 21) and `SetPlayerThing(&GetParentThing())` (slot 26). Ego_r.pdb names the slots at vftable offsets
  84 and 104, and FableWin's twin 0x02130B97 calls GetInstance / SetInventory / GetInstance / GetParentThing / SetPlayerThing / GetItemsListUIComponentPC.
- No header change. The HEAD test is kept, with the same behaviour.

## Table (TABLE_CHANGES.tsv): 1 delete, 1 add (ruling R60-2)
- delete `?GetItemsListUIComponentPC@CTCInventory@@QAEPAUCComponent@@PAU2@@Z 00590f0b 00591e5e`. This is the local-model spelling, and this is its only witness.
- add `?GetItemsListUIComponentPC@CTCInventory@@QAEPAVCComponent@NUISystem@@PAV23@@Z 00590f0b 00591e5e`. This is the PDB spelling (Ego_r.pdb 0x005FEF40,
  FableWin.pdb 0x02142E25), bound nowhere else.

HAND_TABLE_CHANGES.tsv: the def58_ca held slot-87 line (witness 00590d32), now the row's own self.

## Gates (evidence/)
- **Grades:**
  - HEAD: non-strict RELOCATION_MATCH; strict HEADER_POLICY.
  - New: RELOCATION_MATCH PASS, non-strict and strict. The SHARED_HEADER_AVAILABLE CManager / CTCInventory warnings are gone.
- **relsym:** 1 object, 0 problems.
- **pk_all:** no NEQ. It gained one NOADDR inline copy, `?GetParentThing@CTCBase@@QAEAAVCThing@@XZ`.
- **Tracker (TRACKER_invpc.txt):** 2 moves, agree_unverified -> agree_pdb: 0x00591E5E, and 0x00590F0B (binding only).

## To land
Only after R60-2 is ruled. It is independent of inv otherwise.
