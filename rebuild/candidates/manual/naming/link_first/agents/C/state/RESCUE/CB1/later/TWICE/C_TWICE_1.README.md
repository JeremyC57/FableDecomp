# C_TWICE_1: three functions stop being defined twice

Account C link-first kit, 3 rows. No name, no shared header and no compiler flag changes.

## What was wrong

Each of the three functions had a second, strong definition: one in its own row, one in the object of another landed row. A link that takes both objects stops with LNK2005. C_LHNET_2 and C_ATEXIT_2 named them as open work.

| Row | Function | Second definition | Now |
|---|---|---|---|
| 0x005907AB | `CTCInventory::ConstructItemCategoryListPC` | the unit of 0x00590F0B `CTCInventory::GetItemsListUIComponentPC` | Option S thin row: includes the text of 0x00590F0B |
| 0x005A30A1 | `CTCInventoryTrade::InitialiseBuyableItems` | the unit of 0x005AC10E `CTCInventoryTrade::ConstructActualBuyInventoryPC` | Option S thin row: includes the text of 0x005AC10E |
| 0x00428B10 | `CCountedPointer<NUISystem::CComponent>::DeleteData` | every unit that uses the shared template with the complete class | an instance of the shared template in engine/CCountedPointer.h |

## Why these units

- 0x005907AB and 0x00590F0B: FableWin.pdb and Ego_r.pdb have both functions in tc_inventory.obj, and 0x00590F0B calls 0x005907AB five times (0x005917C8 to 0x005919D1).
- 0x005A30A1 and 0x005AC10E: both PDBs have both functions in tc_inventory_trade.obj, and 0x005AC10E calls 0x005A30A1 at 0x005AC184.

The two units define the functions already; their texts do not change. The two old row texts were second versions of the same functions with switches of their own. Their call and data references have the same names as the ones in the units (83 and 34, compared one by one).

**0x00428B10.** The row had an explicit specialization with a body of its own over a local class. Its comment said that the header's in-class body gives no symbol. That is so for an explicit specialization that is only declared; an explicit instantiation with the complete class (engine/NUISystem_CComponent.h) gives it. The local class goes. The home 0x00428B10 goes from strong to pick-any, as a member of a class template.

## Proof

- **Bytes.** Every row's own function was compiled and compared with Fable.exe: the bytes with the relocation fields masked, and the length. All 3 are equal (1415, 917 and 11 bytes), and every call and data reference with a known name goes to the address it has in Fable.exe.
- **Copies.** usedcopies.py finds no used copy in the three objects that differs from its home.
- **Copies outside the kit (step 6b).** OUTSIDE
- **Selection change (step 7d).** SELX
- **Link (step 7b).** LINKX
- **Tests.** The test of 0x00428B10 is new and runs the row's own function: it checks the null pointer, the slot and the flag. The old one only printed its line. The other two are unchanged; they are models of their own, as before. All 3 pass (logs/kit_tests.log).
- **Local models.** LOCALS

**Names closed.** EXPECTED_MOVES.tsv: MOVES. No name of A's wait list.

**LEFT.tsv.** LEFTX

**Not checked.** The game was not run.

## Landing

- Queue subject: land: three functions stop being defined twice
- Body: two inventory functions had a second text beside the one in the unit of their caller; they are thin rows of that unit now. The deleter of CCountedPointer<NUISystem::CComponent> is an instance of the shared template in place of a hand-written specialization. No name, header or flag changes; every own function still equals Fable.exe.
