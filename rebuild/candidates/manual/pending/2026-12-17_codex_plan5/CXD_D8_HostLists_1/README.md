# CXD_D8_HostLists_1

Base: 48e4c0771ecf15f3ddc9fa3602aafd1fa610593f

21 decisions and eight dependent unwind records. The tracker reports 16 standin and 13 split_unknown. The pending check passed against 963 ledger lines and the kit reservation check passed. The 50-row caller scan found nine parked D4 deleting wrappers. No source changes, header claims, builds or measured moves.

## Typed lists in CScriptHost

The constructor at 00c0edf0 and destructor at 00c0ece0 identify four inline lists. Each points from +4 to the implementation at +8. The first three take a long mode through 00c185b0, defaulted to 1 by the host. The last takes a PKCTRAllocator pointer through 00c194f0, defaulted to null. Preserve the no-argument CDriverList constructor in libpk/CScriptHost.h and coordinate its separate mode overload before any header edits.

| Host offset | Class | Item | Table | ForEach | TransferAllFrom | Adapter |
| --- | --- | --- | --- | --- | --- | --- |
| +38h | CBufferedSampleList | CBufferedSample | 012b2560 | 00c0f4e0 | 00c0fc00 | 012b2348 |
| +50h | CDriverList | CDriver | 012b2350 | 00c0f6e0 | 00c0f5d0 | 012b2398 |
| +60h | CEventList | CQueuedEvent | 012b23a0 | 00c0f8e0 | 00c0f7d0 | 012b23e8 |
| +74h | CGroupRegistry | CDriverGroup | 012b23f0 | 00c0fae0 | 00c0f9d0 | 012b2438 |

The last three rows use landed typed slots 10 and 16. The first row follows the proposed BufferedSampleList proof. This explicitly supersedes 00c0f4d0 in CXD_C8_TypedListDestructors_1 LEFT. The original review lacked an item type for 012b2440 and 012b2560. Stream load 00c267e0 calls 00c0e7e0 on a miss. Constructor 00c1e110 installs 012b33c0, stores the key at +28h and inserts the sample at host +38h via slot 9. Destructor 00c1e180 removes it through slot 8. Comparators 00c0fc90 through 00c0fcf0 read the same key. The base deleting wrapper 00c0fd10 calls 00c0f4d0. Cleanup 01211260 of 00c0fdf0 jumps to 00c0f4d0 at 01211263, where the typed list base destructor is required. The latter restores 012b1ab0.

Each adapter has a slot 0 that dereferences the incoming item and forwards it to the callback at +4. Retail bodies 00c0f540, 00c0f740, 00c0f940 and 00c0fb40 share the same 17 bytes. Slot 1 wrappers call the four destructors that restore 012b1c90. The specializations follow the typed ForEach bodies and VisitorAdapters. No PDB or RTTI name found for these private specializations. Insufficient naming evidence for proven spellings.

## Dependencies

Preserve the five shared T self records pending coordinator disposition across 175 homes. Parked D4 contacts are 00c0fd10 for the buffered sample list base, 00c0ff80, 00c0fb80, 00c0fba0 and 00c0fbc0 for the four concrete lists and 00c0f560, 00c0f760, 00c0f960 and 00c0fb60 for the adapters. Coordinate the host and unwind binders with ScriptHost and BankLists, the embedded implementations with DispatcherLists, and the three sibling cleanup targets with TypedListDestructors. DriverGroups and DriverSamples establish the sample spelling. Keep the proposed BufferedSampleList work first, then refresh tracker, reservations and pending decisions before any further source work.

## Additional address references

- 00c0f530  `??1?$PKCTRVisitorAdapter@UCBufferedSample@@@@UAE@XZ`  
  one-source:00c0f4e0 and 012b2348. Slot 1 calls this destructor through 00c0f560. It restores 012b1c90. The same table wraps the buffered sample visitor in list slot 10.
- 00c0f580  `??1CDriverList@@UAE@XZ`  
  one-source:libpk/CScriptHost.h and 012b2350. Slot 4 wrapper 00c0fb80 calls this destructor. It releases the embedded morphable at +8 through 00c17b10. Slot 16 is CDriverList::TransferAllFrom.
- 00c0f730  `??1?$PKCTRVisitorAdapter@UCDriver@@@@UAE@XZ`  
  one-source:00c0f6e0 and 012b2398. Slot 1 calls this destructor through 00c0f760. It restores 012b1c90 after visiting CDriver elements.
- 00c0f780  `??1CEventList@@UAE@XZ`  
  one-source:00c0f7d0 and 012b23a0. Slot 4 wrapper 00c0fba0 calls this destructor. It releases the embedded morphable at +8 through 00c17b10. Slot 16 is CEventList::TransferAllFrom.
- 00c0f930  `??1?$PKCTRVisitorAdapter@UCQueuedEvent@@@@UAE@XZ`  
  one-source:00c0f8e0 and 012b23e8. Slot 1 calls this destructor through 00c0f960. It restores 012b1c90 after visiting CQueuedEvent elements.
- 00c0f980  `??1CGroupRegistry@@UAE@XZ`  
  one-source:00c0f9d0 and 012b23f0. Slot 4 wrapper 00c0fbc0 calls this destructor. It releases the embedded PKCTRRedblackTree at +8. Slot 16 is CGroupRegistry::TransferAllFrom.
- 00c0fb30  `??1?$PKCTRVisitorAdapter@UCDriverGroup@@@@UAE@XZ`  
  one-source:00c0fae0 and 012b2438. Slot 1 calls this destructor through 00c0fb60. It restores 012b1c90 after visiting CDriverGroup elements.
- 00c0fe40  `??1CBufferedSampleList@@UAE@XZ`  
  one-source:00c1e180 and 012b2560. Slot 4 wrapper 00c0ff80 calls this destructor. It releases the embedded morphable at +8 through 00c17b10. Individual buffered samples unlink through the same list at host +38h.
- 00c0fe90  `??0CDriverList@@QAE@J@Z`  
  one-source:libpk/CScriptHost.h and 00c185b0. Installs the driver list table 012b2350 and forwards its mode to the embedded morphable at +8. This one-argument overload requires a coordinated header declaration.
- 00c0fee0  `??0CEventList@@QAE@J@Z`  
  one-source:00c0f7d0 and 00c185b0. Installs 012b23a0 at the start of the list and forwards its mode to the morphable at +8. Slot 16 moves CQueuedEvent records.
- 00c0ff30  `??0CGroupRegistry@@QAE@PAUPKCTRAllocator@@@Z`  
  one-source:libpk/PKCTRRedblackTree.h and 00c0f9d0. Installs 012b23f0 and passes the allocator to 00c194f0 for the embedded tree. Slot 16 moves CDriverGroup records.
