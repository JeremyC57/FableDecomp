# CXD_D8_ItemRoots_1

Base: facaa7c9690491b1b445ba6164a25c54ad4b69f7

Twenty-two decisions and three dependent unwind records. Pending check passed against 274 ledger lines. Kit reservation check passed. Scanning all 65 addresses found one parked D6 caller and eight parked D4 wrappers. Decisions only. No staged changes, header claims, builds or measured moves.

## Evidence

The two roots in libpk/CItem.h have distinct retail vtables. CItem has nine slots at 012b3420 ending with the deleting destructor. CItemTable has twelve slots at 012b3444 in the complete model at 00c34870. Its slots 9 and 10 are Validate and Find. The clone path 00c1f2fd calls CopyFrom after obtaining the source and destination tables. The class tag follows the shared header, while the local model uses a struct. The three hashed subclasses are identified by their deleting slots in HashedItems and distinct embedded table destructors. The shared trigger reference constructor follows the calling convention of 00c10400 and the two-field layout in libpk/CBankProcessor.h.

The five two-slot visitor tables following the pure interface at 012b260c each pair a callback with a deleting wrapper. The existing 00c104f0 bindings distinguish the two matching visitors. RunAllItems at 00c10400 binds the collector. The other two visitors are descriptive. The caller at 00c102b0 invokes slot 10 on +0 and +10h, the id and name lists of CItemDispatcher as used in 00c10400 and 00c104f0. Both callbacks invoke CItem slot 3 Validate. Their receiver is unused and the stack argument is a CItem pointer. They currently have free function signatures. No PDB / RTTI name found for these private methods. Insufficient naming evidence for proven spellings.

## Dependencies

- Coordinate BankLists, SoundSystem, TriggerRefs, KeyedItems and HashedItems at the shared dispatcher, trigger reference, item and table declarations. Do not land the root table without its derived classes, factory, unwind references and header review. The shared T destructor has multiple homes.
- Parked wrappers 00c107e0, 00c10800, 00c10820, 00c10840 and 00c10860 call the five visitor destructors. The first two tables are installed by parked 00c102b0. Include 00c19d90 and all CItemVisitor restorations in a later port. The other parked wrappers 00c20050, 00c20070 and 00c20090 select the three hashed bases. Orders 240 and the two callback addresses of 152 were transferred here.

## Additional address references

- 00c10730  `??1CCollectFreeMatchesA@@UAE@XZ`  
  one-source:00c104f0 and 012b2614. Visitor on the 012b1b78 list. Its deleting slot 00c10820 calls this CItemVisitor restore.
- 00c10740  `??_GCItemVisitor@@UAEPAXI@Z`  
  compiler. Deleting slot 1 of 012b260c restores the same table then conditionally frees the visitor.
- 00c10760  `??1CCollectFreeMatchesB@@UAE@XZ`  
  one-source:00c104f0 and 012b261c. Visitor on the 012b1c40 list. Its deleting slot 00c10840 calls this CItemVisitor restore.
- 00c10770  `??1CCollectAllItems@@UAE@XZ`  
  one-source:00c10400 and 012b2624. RunAllItems collects every item via 00c10720. Deleting slot 00c10860 calls this base restore.
- 00c10790  `?Visit@CValidateIdItems@@UAEXPAUCItem@@@Z`  
  one-source:00c102b0 and 012b262c. First enumeration over the dispatcher id index invokes CItem slot 3 Validate.
- 00c107a0  `??1CValidateIdItems@@UAE@XZ`  
  one-source:012b262c slot 1. Deleting wrapper 00c107e0 for the id validation visitor calls this CItemVisitor restore.
- 00c107c0  `?Visit@CValidateNamedItems@@UAEXPAUCItem@@@Z`  
  one-source:00c102b0 and 012b2634. Second enumeration over the +10h name index invokes CItem slot 3 Validate.
- 00c107d0  `??1CValidateNamedItems@@UAE@XZ`  
  one-source:012b2634 slot 1. Deleting wrapper 00c10800 for the name index validation visitor calls this CItemVisitor restore.
- 00c1ed80  `??1CItem@@UAE@XZ`  
  one-source:libpk/CItem.h and 012b3420. Restores the nine-slot item root also restored by 00c1f550 after embedded table teardown.
- 00c1ed90  `??_GCItem@@UAEPAXI@Z`  
  compiler. Deleting slot 8 restores 012b3420 and conditionally frees the item.
- 00c1edb0  `??1CItemTable@@UAE@XZ`  
  one-source:00c34870 and 012b3444. Restores the twelve-slot abstract item table. Its last slot is the deleting destructor.
- 00c1ede0  `??_GCItemTable@@UAEPAXI@Z`  
  compiler. Deleting slot 11 restores 012b3444 and conditionally frees the table.
- 00c1ee00  `??0CEventTriggerRef@@QAE@PAUCItemDispatcher@@PAUCItem@@@Z`  
  one-source:00c10400 and libpk/CBankProcessor.h. RunAllItems builds a reference from dispatcher and collected item. Same two fields as numerical trigger constructor 00c1ee60.
- 00c1f550  `??1CHashedVariationItem@@UAE@XZ`  
  one-source:012b3528 slot 8. Wrapper 00c20050 calls this body. Destroys variation table via 00c349c0 then restores CItem.
- 00c1f5a0  `??1CHashedSubEventItem@@UAE@XZ`  
  one-source:012b354c slot 8. Wrapper 00c20070 calls this body. Destroys subevent table via 00c34b80 then restores CItem.
- 00c1f5f0  `??1CHashedGridItem@@UAE@XZ`  
  one-source:012b3570 slot 8. Wrapper 00c20090 calls this body. Destroys grid via 00c34e60 then restores CItem.
- 012b262c  `??_7CValidateIdItems@@6B@`  
  one-source:00c102b0 first visitor. The dispatcher enumerates its id index using 00c10790 to validate each item. Deleting slot 00c107e0.
- 012b2634  `??_7CValidateNamedItems@@6B@`  
  one-source:00c102b0 second visitor. The dispatcher enumerates its name index at +10h using 00c107c0 to validate each item. Deleting slot 00c10800.
