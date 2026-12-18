# CXD_D8_DispatcherLists_1

Base: e418378613351e2c54cee2ad86bd103e35be612e

Twenty-two decisions and ten dependent unwind records. Pending check passed against 420 ledger lines. Kit reservation check passed. Of 73 scanned addresses, five deleting wrappers are parked D4. Decisions only. No source edits, header claims, builds or measured moves.

## Evidence

The LHA::CAtmosSystem fields in FableWin TPI 70af9 and Ego_r 62bcd have 17 pure methods preceding a protected introducing virtual destructor at byte offset 44h (attribute 12h). The base table 012b27e0 contains 17 pure entries then 00c14780. Its concrete child PKCDeferredBank at 012b29f8 is the atmosphere system returned by 00c0a580. 00c14f90 restores this interface and the CFlagOverrideBase table 012b2828. The latter also occurs at 00c2cc60 and corresponds to the two pure operations and public destructor declared in libpk/CEventScript.h.

The bank at 00c14e40 builds its script registry at +10h and its event index at +40h. The 012b29b0 and 012b28d8 tables each differ from their respective 012b2920 and 012b2968 parents in deleting slot 4. The concrete constructors take an allocator, pass it to PKCTRRedblackTree at +8 and point the list implementation at that tree. Their destructors call 00c19250. The parent destructors only restore CTypedListBase at 012b1ab0. The parent spellings preserve CScriptRegistry and CEventIndex. The concrete names distinguish the embedded trees.

Slot 10 of 012b29b0 at 00c15450 constructs the visitor adapter. Its first slot at 00c154b0 dereferences the item before forwarding and its deleting wrapper calls 00c154a0 to restore 012b1c90. The tag follows class CEventScript. The other two container identities follow libpk/PKCTRMorphable.h and libpk/PKCTRRedblackTree.h and their own source file diagnostics. No PDB / RTTI name found for the private list methods. Insufficient naming evidence for proven spellings.

## Dependencies

- Sent 02 names 00c15540 on CEventIndex. Sent 03 names 00c15450 on PKCTRList of CEventScript. UnkeyedLists names 00c15740 and 00c157f0 on CScriptRegistry. Preserve those decisions. Coordinate CEventScript.h, PKCTRList.h, LHASystems, EventScripts, the script and bank constructors and the many tree and morphable binders. PKCTROperations holds 012b2f0c for the 00c194f0 constructor.
- Coordinate the shared T destructor spellings and parked wrappers 00c154d0, 00c15660, 00c158a0, 00c158e0 and 00c159f0 before application. Orders 235 and 251 were transferred for closure.

## Additional address references

- 00c14770  `??1CAtmosSystem@LHA@@MAE@XZ`  
  one-source:FableWin TPI 70af9 and Ego_r 62bcd. Protected virtual destructor slot 17. Restores 012b27e0, the interface under PKCDeferredBank at 00c14f90.
- 00c147b0  `??_GCFlagOverrideBase@@UAEPAXI@Z`  
  compiler. Deleting slot 2 of 012b2828 follows the two pure overrides in libpk/CEventScript.h. Restores the same table as 00c2cc60.
- 00c15170  `??1CEventIndex@@UAE@XZ`  
  one-source:012b2968 and 00c15540. Slot 4 at 00c158e0 calls this restore to CTypedListBase. This table shares all other slots with the tree-backed event index.
- 00c15440  `??1CScriptRegistry@@UAE@XZ`  
  one-source:012b2920 and libpk/CEventScript.h. Slot 4 at 00c158a0 calls this CTypedListBase restore. The tree registry constructor unwind at 01211b70 also reaches it.
- 00c154f0  `??1CEventTreeIndex@@UAE@XZ`  
  one-source:012b28d8 and 00c159a0. Slot 4 at 00c15660 calls this teardown. Destroys the tree at +8 using 00c19250 then restores CTypedListBase.
- 00c155f0  `?IsLess@CEventIndex@@UBEHPBX0@Z`  
  one-source:012b28d8 and 012b2968 slot 1. Compares the unsigned values pointed to by event +8, breaking equal keys by address. CTypedListBase defines the erased signature.
- 00c15620  `?IsKeyEqual@CEventIndex@@UBEHPBX0@Z`  
  one-source:012b28d8 and 012b2968 slot 2. Compares the supplied key with the value reached through event +8. Follows CTypedListBase.
- 00c15640  `?IsKeyLess@CEventIndex@@UBEHPBX0@Z`  
  one-source:012b28d8 and 012b2968 slot 3. Orders the supplied key against the unsigned value reached through event +8. Follows CTypedListBase.
- 00c156a0  `?TransferAllFrom@CScriptRegistry@@UAEXPAV?$PKCTRList@VCEventScript@@@@@Z`  
  one-source:012b2920 and 012b29b0 slot 16. Reserves space then transfers each script by GetFirst, Remove and Add. The registry at +10h is modeled by CEventScript.h.
- 00c15900  `??0CScriptTreeRegistry@@QAE@PAUPKCTRAllocator@@@Z`  
  one-source:00c14e40 and 012b29b0. Constructs the registry over an embedded PKCTRRedblackTree at +8. Forwards the allocator to 00c194f0.
- 00c15950  `??1CScriptTreeRegistry@@UAE@XZ`  
  one-source:012b29b0 and 00c15900. Slot 4 at 00c159f0 calls this teardown. Destroys the tree at +8 via 00c19250 and restores CTypedListBase.
- 00c159a0  `??0CEventTreeIndex@@QAE@PAUPKCTRAllocator@@@Z`  
  one-source:00c14e40 and 012b28d8. Constructs the indexed event list over an embedded PKCTRRedblackTree at +8. Forwards the allocator to 00c194f0.
- 00c17b10  `??1PKCTRMorphable@@UAE@XZ`  
  one-source:libpk/PKCTRMorphable.h and 00c185b0. Restores 012b2dec, deletes the owned implementation at +4 through slot 14 and clears the pointer.
- 00c185b0  `??0PKCTRMorphable@@QAE@J@Z`  
  one-source:libpk/PKCTRMorphable.h and PKCTRMorphable.cpp line 12. Installs 012b2dec and builds either a tree via 00c194f0 or an array via 00c32ba0 according to the mode.
- 012b28d0  `??_7?$PKCTRVisitorAdapter@VCEventScript@@@@6B@`  
  one-source:00c15450 and 00c154b0. ForEach wraps the script visitor. Slot 0 dereferences the item pointer before forwarding. Slot 1 at 00c154d0 calls 00c154a0.
