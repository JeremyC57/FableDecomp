# CXD_C9_RegionMap_1

Base: 00aee8db4f465928a41095a2bd0d0ef00b8cc1fc

These six descriptive decisions cover the cursor, its region map and the concrete node list. The pending checker accepted all six decisions after exclusion of the constructor noted below. The tracker confirmed all six and their five unwind rows remain open.

Port the cursor first against libpk/CGridCursor.h and CGridCursorOwners.h. The declaration for the map currently exposes only the constructor and destructor. Coordinate both models with their owners before changing source or binder rows. These decisions include no local build, gate or header edits. No PDB or RTTI names were found. Use the per-name descriptive bases in DECISIONS.tsv.

## Placement

| Retail | Name | Evidence |
| --- | --- | --- |
| 00c36cf0 | `?GetRegionCount@CGridCursor@@QBEJM@Z` | Loads CellSize at +4. Constructs a stack CRegionMap from the radius and CellSize, obtains GetCount and destroys the map. CAmbientEmitter constructor 00c44eb0 allocates an array of this size. |
| 00c465d0 | `?GetCount@CRegionMap@@QBEJXZ` | Keep the landed const self and caller 00c46400. The method forwards to slot 15 on this +4. Reconcile 00c36cf0. |
| 00c46860 | `??1CRegionMap@@QAE@XZ` | Drains the region list at +4 before its cleanup. The stack object is destroyed after snapshot construction in 00c37050 and after GetCount in 00c36cf0. |
| 00c46ce0 | `??0CRegionList@@QAE@PAVCNodeAllocator@@@Z` | CRegionMap builds the +4 list with the address of its node allocator. Installs table 012b7df8 and forwards the allocator to 00c194f0 to initialize the tree at list +8. |
| 00c46d30 | `??1CRegionList@@UAE@XZ` | Slot 4 deleting thunk 00c46d80 calls this destructor. Restores 012b7df8, destroys the embedded tree via 00c19250, then restores the abstract list root. |
| 012b7df8 | `??_7CRegionList@@6B@` | Concrete 18-slot table with deleting thunk 00c46d80 in slot 4. Shares slots 5 through 15 with 012b7d68. The extended region list adds transfer and key lookup. |

At 00c36cf0 the four-byte argument and the word at +4 feed the two-float constructor used by CGridCursor::UpdateRadius at 00c37050. CGridCursor.h identifies CellSize at +4, and the nearby 00c36b90 reads it in GetCell. The proposed const count method describes that read-only operation. The only caller at 00c44eb0 uses its return value for array construction. Reconcile the resource table proxy there and in PKCTRRedblackTree.h.

The constructor caller 00c467d0 uses CRegionList at map +4. Its cleanup calls 00c46d30 and the map destructor 00c46860 inlines the same cleanup. The retail 012b7df8 table shares slots 5 through 15 with the abstract 012b7d68 table. Slot 4 points to 00c46d80 and the final two slots to 00c46bb0 and 00c46c20. Use PKCTRList<SRegionNode> as the common typed prefix and CRegionList for the concrete 0x30-byte object including the tree. Change the table binders at 00c46ce0 and 00c46860 together.

| Parent | Associated unwind rows |
| --- | --- |
| 00c36cf0 | 01214510 |
| 00c46860 | 0121558a, 01215595 |
| 00c46ce0 | 012155d0 |
| 00c46d30 | 012155f0 |

## LEFT

The current two-float CRegionMap constructor at 00c467d0 and the cleanup at 01215575 carry the same symbol. The pending checker rejected that name under ONE_ADDRESS. Keep its established spelling when reconciling the 00c36cf0 constructor call. Resolve the ledger collision before applying the port.
