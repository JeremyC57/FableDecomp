# INVENTORY_005BF482: 005bf77d calls 005bf482 CTCInventoryBase::GetAllItems
- Home 005bf482 NInventory::CTCInventoryBase::GetAllItems is right (PDBs) and not edited.
- 005bf77d CTCInventoryBase::GetResurrectionItemInInventory with the shared header gives 324 v 334 (SR10/try/005bf77d_005bf77d): retail keeps thingDef in edi and spills the item pointer.
- Next step (from SR10, not tried): real bodies of GetAllItems and GetAllItemsInCategory visible in one unit (engine/CTCInventoryBase.h).
- 005bf77d is in the pending claim S2_FC3.

STATUS: OPEN (one-unit trial with the visible bodies missing; the caller belongs to S2_FC3)
