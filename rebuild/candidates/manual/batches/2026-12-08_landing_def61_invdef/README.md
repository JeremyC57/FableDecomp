# Landing def61_invdef (2026-12-08): one add-only opt-in in engine/CInventoryDef.h (D60-5)

Agent DEF61 (brief `pending/2026-12-06_alloc_factories/BRIEF_DEF61.md`, queue `PRIORITY def61`), coordinator account A. Agent README: AGENT_README.md.

## Change (header only; no row, no table, no catalog line)
- `FABLE_RETAIL_CINVENTORYDEF_BASE_ENUMS` in engine/CInventoryDef.h. With it, the header drops its empty `NInventory::EInventoryIdentifier` stub
  and includes engine/NInventory_CTCInventoryBase.h for the real enum (Ego_r enumerators). It `#error`s unless
  FABLE_RETAIL_CTCINVENTORYBASE_ORIGINAL_COMPLETE_METHODS_PASS22 is also defined.
- So one TU can take CInventoryDef.h's FULL / TRANSFER model and the base's PASS22 model together. Before, they collided (C2011). This closes D60-5.
- Both enums are 4 bytes, so InventoryIdentifier (+0x1F0) does not move.

## Gates
- Coordinator ppid: 13 includers, 0 differ (logs/ppid.txt).
- Agent: hdrcheck2 same for the default and each single macro; probes compile in both include orders, and 0x00591E8C stays EQ (evidence/, probe/).
