# CXD_C8_RowPairs_1

Base: 3fdab94f5526af1e5fe08b7206902af35131a240

Sixteen decisions, seven unwind dependencies and two existing destructors retained on LEFT. Decisions only. No source edits, header claims, builds or measured moves. The initial scan overlapped the AmbientCallbacks landing. The clean tracker at the stated base confirmed the same statuses across all 49 checked addresses, including 13 stand-ins and 12 unresolved splits in this group. The pending check passed against 850 ledger lines. The kit passed reservation. Six D4 wrappers and five external producer records in the expanded scan are dependencies only.

## Named items and their tables

The three supposed pairs are named items. Each constructor first builds a hashed item with a table at +8 and then retains a CString at +0x18. Each named vtable preserves the slot 5 table getter and slots 6 and 7 of its hashed base. Slot 8 calls the destructor through a deleting wrapper. Destruction releases the CString through 00c0ba40 and then the same table as the hashed base. The names and types agree with libpk/CItem.h, KeyedItems, HashedItems and ItemRoots.

| Named item | Constructor | Table | Slot 8 | Destructor | Member teardown |
| --- | --- | --- | --- | --- | --- |
| CNamedVariationItem | 00c1fcc0 | 012b3594 | 00c200b0 | 00c200d0 | 00c349c0 |
| CNamedSubEventItem | 00c1fd60 | 012b35b8 | 00c20130 | 00c20150 | 00c34b80 |
| CNamedGridItem | 00c1fe00 | 012b35dc | 00c201b0 | 00c201d0 | 00c34e60 |

The CItemTable declarations in 00c348f0 and 00c34930 supply slots 3 through 8 and virtual destruction at slot 11. Validation counts rows then columns. The variation table at 012b4fbc has just one possible nonempty row. The subevent table at 012b4fec has one element per row. The grid at 012b501c holds a variable number of rows and columns. The two latter names agree with the existing CEntryList and CRowTable destructors and the PKCTRTableLookup kit. The ledger rejects repeating those destructors because of their existing unwind symbols.

## Dependency on P3

The constructor 00c34aa0 and vtable 012b4fbc belong to P3. The existing CProfile label comes from the manifest. FableWin TPI 397c5 and Ego_r 35ffd identify a profiler with Manager at +0, StartTime at +8 and size 0x50 or 0x48. Here 00c34aa0 installs the vptr at +0 and initializes a 12-byte row at +4. The containing item places this 16-byte table between +8 and +0x18. The profiler layout is incompatible. CVariationTable is a descriptive proposal pending that producer's review. This kit makes no decision at either P3 address.

## Other dependencies

CPlaybackEntry follows the existing spelling in CRowTable::Insert at 00c34f30. This source and its unwind 0121439d belong to PKCTRTableLookup. Its 12-byte allocation, constructor and Add calls identify the corresponding row inside the variation table. Keep the established argument type CTableEntry*. The current count at 00c42ac0 remains open in Coda3DSource. The scalar and indexed helpers 00c42a70, 00c42ab0 and 00c42b80 are external dependencies. The deleting wrappers 00c200b0, 00c20130, 00c201b0, 00c34b00, 00c34cb0 and 00c350d0 are parked D4. Refresh the tracker, reservations and pending decisions after these dependencies settle.

## Additional address references

- 00c34a10  `?Insert@CVariationTable@@UAEJKPAUCTableEntry@@@Z`  
  one-source:012b4fbc slot 3 and CItemTable::Validate 00c348f0. Accepts only row zero. Adds the CTableEntry pointer via 00c42b50 and returns zero. Nonzero row indices return -2.
- 00c34a40  `?GetColumnCount@CVariationTable@@UAEKK@Z`  
  one-source:012b4fbc slot 4 and CItemTable::Validate 00c348f0. Ignores the row index and asks the embedded row at +4 for its count via 00c42ac0. This table has at most one row.
- 00c34a50  `?GetRowCount@CVariationTable@@UAEKXZ`  
  one-source:012b4fbc slot 5 and CItemTable::Validate 00c348f0. Returns one when the embedded row is nonempty and zero otherwise. Validate consumes slot 5 as an unsigned row count.
- 00c34a70  `?GetAt@CVariationTable@@UAEPAUCTableEntry@@KK@Z`  
  one-source:012b4fbc slot 6 and CItemTable::Find 00c34930. Ignores the row argument and passes the column to 00c42ab0 on the embedded row. Matches the inner operation of 00c34e20.
- 00c34a80  `?GetByIndex@CVariationTable@@UAEPAUCTableEntry@@K@Z`  
  one-source:012b4fbc slot 7 and CItemTable::Find 00c34930. Asks the single embedded row for a shuffled entry via 00c42a70. The corresponding grid method 00c34e40 selects a row first.
- 00c34a90  `?Remove@CVariationTable@@UAEXKK@Z`  
  one-source:012b4fbc slot 8 and CItemTable::Validate 00c348f0. Forwards the column argument to 00c42b80 on the embedded row. The same operation removes one column of a grid at 00c34ff0.
- 00c34b30  `??0CEntryList@@QAE@XZ`  
  one-source:00c1f8a0 and 012b4fec. Initializes the three words at +4 and installs the CEntryList table. The destructor at 00c34b80 and retrieval at 00c34b60 identify the same layout.
- 00c34dd0  `??0CRowTable@@QAE@XZ`  
  one-source:00c1f960 and 012b501c. Initializes the three words at +4 and installs the CRowTable table. Destructor 00c34e60 and two-level retrieval 00c34e20 identify the same layout.
- 00c42a60  `??0CPlaybackEntry@@QAE@XZ`  
  one-source:CRowTable::Insert 00c34f30 and 00c34aa0. Both constructors use this spelling for a 12-byte row. Initializes the three words of the pointer array and returns this.
- 00c42b50  `?Add@CPlaybackEntry@@QAEXPAUCTableEntry@@@Z`  
  one-source:CRowTable::Insert 00c34f30 and 00c34a10. Use the bound row operation in the grid. Both insert paths pass a pointer from CItemTable slot 3 to the same 12-byte row.
