# CXD_C9_RegionKeys_1

Base: facaa7c9690491b1b445ba6164a25c54ad4b69f7

These eleven decisions passed the pending checker. The tracker confirmed every address was still open. Apply the region node list operations with the shared PKCTRList model, the CRegionList decisions for 012b7df8, and the grid cursor and snapshot header owners. This folder contains decisions only. It has no header changes or gate results.

The retail 012b7df8 table begins with four comparator slots. The concrete dispatcher in libpk/PKCTRList.h takes two const void pointers. Use those signatures and recover the types within each method. The 16-byte SRegionNode in 00c46860 starts with a flag. Its remaining twelve bytes at +4 match the two-component position and length key used by 00c466c0. The equality helper 00c466b0 jumps directly to the position test. Ordering instead checks length before comparing positions.

| Retail | Name | Evidence |
| --- | --- | --- |
| 00c463a0 | `??1CRegionSnapshot@@QAE@XZ` | Retain the registered CRegionSnapshot destructor. Reconcile 00c36b70 and 00c37130 with the typed cleanup in 00c37050. |
| 00c463c0 | `?GetCellOffset@CRegionSnapshot@@QBEPBVC2DVector@@K@Z` | Retain the registered const offset getter. The index selects a cell entry and returns its vector. Update the binder in 00c36c70. |
| 00c464f0 | `??1CRegionCopier@@UAE@XZ` | The copy visitor at 012b7d58 has Visit at 00c46360 and deleting thunk 00c46500 in slot 1. The thunk calls 00c464f0 which restores the base visitor table 012b7d50. |
| 00c466b0 | `??8@YI_NABUSRegionLookupKey@@0@Z` | The equality test passes two region keys by reference. This thunk compares only their leading Position values by forwarding to C2DVector equality at 00c46dc0. |
| 00c466c0 | `??M@YI_NABUSRegionLookupKey@@0@Z` | Keep the current SRegionLookupKey operator. It orders by the float at key +8, breaking ties through the two-component position. |
| 00c46c40 | `?IsEqual@CRegionList@@UBEHPBX0@Z` | The region list tests two region nodes for equality. Each node supplies the key at +4. Use the const void pointer arguments from the shared comparator interface. |
| 00c46c60 | `?IsLess@CRegionList@@UBEHPBX0@Z` | The region list tests two region nodes for order. Each node supplies the key at +4. Use the const void pointer arguments from the shared comparator interface. |
| 00c46c80 | `?IsKeyEqual@CRegionList@@UBEHPBX0@Z` | The region list tests a probe and a region node for equality. Each node supplies the key at +4. Use the const void pointer arguments from the shared comparator interface. |
| 00c46ca0 | `?IsKeyLess@CRegionList@@UBEHPBX0@Z` | The region list tests a probe and a region node for order. Each node supplies the key at +4. Use the const void pointer arguments from the shared comparator interface. |
| 00c46dc0 | `??8@YI_NABVC2DVector@@0@Z` | Keep the registered C2DVector equality operator. The thunk at 00c466b0 forwards both leading position addresses. |
| 00c46e70 | `?AddCellOffset@@YIPAUCGridCellKey@@PAU1@ABU1@PBVC2DVector@@@Z` | Keep the registered AddCellOffset signature. Reconcile the 00c466f0 vector helper with its destination, origin and two-component offset parameters. |

Retain the descriptive registry entries at 00c463a0, 00c463c0, 00c46dc0 and 00c46e70. The remaining names require descriptive bases as given in DECISIONS.tsv. No PDB or RTTI names were found. No selected decision remains unresolved.
