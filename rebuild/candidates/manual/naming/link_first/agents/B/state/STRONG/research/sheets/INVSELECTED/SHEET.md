# INVSELECTED: 005bfd5e defines a second body of 005beaf5 (OPEN_1 finding 15)
Problem: 005bfd5e CTCInventoryBase::OnSerialise holds a strong body of GetAllSelectedItems, and that body calls GetHighlightedItem. Retail 005bfd5e calls 005beaf5 (at 005bfdc1), and retail 005beaf5 calls 005bc99c = GetSelectedItem (at 005beb28).

## Names
- 005beaf5 ?GetAllSelectedItems@CTCInventoryBase@NInventory@@IBEXAAV?$vector@JV?$allocator@J@std@@@std@@@Z: Ego_r 006213ab, FableWin 02367fc4.
- 005bc99c ?GetSelectedItem@CCategory@NInventory@@QBEJXZ: Ego_r 0061f7c5, FableWin 023637cb (005bc988 is GetHighlightedItem). Respelt in B_STRONG_31.

## Rows to edit
- 005bfd5e only. It JOINS B_STRONG_31 (p9_b7/k31x), unit INVCATEGORY: with 005bc99c and 005beaf5 changed there and 005bfd5e not, the link would still find the wrong body.
- Try src/a first: the body and its define go, the header declares the member (ORIGINAL_COMPLETE_METHODS_PASS22).
- If the caller then differs: src/b, Option S unit, owner 005bfd5e with the corrected body first, 005beaf5 thin (replaces k31x/p/005beaf5.cpp). The caller's bytes cannot change there, only one callee name does; check that 005beaf5 keeps its 98 bytes with this row's vector opt-ins.

## Claims
- 005bfd5e has none (B parked it on 2026-11-20 and released it): claim it. 005beaf5 is claimed.

## Read or inferred
- Read: both sources, the draft kit, xrefs of 005beaf5 (005b4795, 005bfd5e), disassembly of the call.

STATUS: READY TO TRY (compile src/a, else src/b, inside B_STRONG_31)
