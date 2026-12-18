# CXD_D8_BankLists_1

Base: 184e8cd590ffecc720fd4e347b77c04ea5ee67d0

Eighteen decisions and 22 dependent unwind records. Pending check passed against 177 ledger lines. Kit reservation check passed. Scanning 65 addresses also identified three parked D4 wrappers. Decisions only. No staged files, header claims, builds or measured moves.

## Identity and layout

GetScope at 00c19680 returns bank +0ch or sound system +3ch. Find at 00c196a0 uses the result for the established CItemDispatcher::FindItem at 00c10140, the corresponding hash lookup and the name search. The same offsets hold the paired containers built at 00c0a6d0 and destroyed at 00c10320. libpk/CItem.h defines these as the id-keyed dispatcher and the name index at +10h. It also establishes CItem::Detach and the deleting destructor as slots 7 and 8 in the drain loop. Keep the existing CItemDispatcher::FindItem with the TriggerRefs caller group.

The 18-slot concrete tables 012b1c40 and 012b1b78 share the PKCTRList operations at slots 5 through 15. The first has key getter 0 and the second getter 1, per the comparator bodies at 00c0a010 and 00c09d20. Slot 4 distinguishes them from the corresponding keyed tables 012b1d50 and 012b1d98 even though both pairs share their slot 16 transfers. CItemIdIndex is the descriptive name for the first concrete base list. Its separate destructor destroys one list. The outer CItemDispatcher destructor drains both lists. Coordinate the shared CItem.h inheritance model before any change to these tables. The caller 00c08d40 uses the two lists from the global or bank-local event trigger scopes specified by CLoadBankOptions. The earlier g14 and g26 failures on the owner callers remain unresolved.

## Event range

At 012b2f98 slot 4, FableWin LF_CLASS 70c28, field list 70c27 and LF_MFUNCTION 70c18 identify GetRange. The 70c01 argument list references 70bca, 70bc9 and 70bc8 for const LHA::CET&. Ego_r 62cfc, 62cfb and 62cec independently agree via 62cd5, 62c9e, 62c9d and 62c9c. Both return T_REAL32. The maximum is computed via GetMaxDist at 00c1ba70 from SoundPlayParameters. The public name is supported by both type streams. The concrete implementation names remain descriptive. No PDB / RTTI name found for the private implementations. Insufficient naming evidence for proven concrete spellings.

## Dependencies

- Coordinate the six callers 00c19ad0 through 00c19d90 with EventTriggers. Retain its public signatures and PKCEventTriggers name. Its overloads currently view the resolved item through CTriggerItem. The canonical item for the dispatcher is CItem. Coordinate the bank table with EventScripts and 00c0edf0, plus SoundSystem at 00c104f0.
- Preserve the existing class tags of CItem and CItemDispatcher in libpk/CItem.h. The CNamedSet alias model in CBankProcessor.h needs coordination with the name lookup and bank load wrappers. The CListItem comparator specializations are separate existing decisions. Reconcile those before any slot emission.
- Parked wrappers 00c09dc0, 00c0a450 and 00c0ffa0 invoke the list and bank destructors. Coordinate truth-owned 01210c80 with the CItemNameIndex destructor. No edits to any of these callers or other kits.

## Additional address references

- 00c09b70  `??1CItemNameIndex@@UAE@XZ`  
  one-source:libpk/CItem.h and 00c0a6d0. The +10h member has table 012b1b78, whose deleting slot 4 at 00c09dc0 calls this body. Destroys the embedded morphable list at +8.
- 00c09c90  `?TransferAllFrom@CItemNameIndex@@UAEXPAV?$PKCTRList@UCItem@@@@@Z`  
  one-source:012b1b78 slot 16 and libpk/PKCTRList.h. Reserves combined capacity then removes from the source and inserts into this name-hash list. Also slot 16 of its keyed base table 012b1d98.
- 00c09f30  `??1CItemIdIndex@@UAE@XZ`  
  one-source:00c10320 and 012b1c40. The first index destructor restores table 012b1c40 before destroying its embedded list at +8. Called through deleting wrapper 00c0a450 and the base unwind.
- 00c09f80  `?TransferAllFrom@CItemIdIndex@@UAEXPAV?$PKCTRList@UCItem@@@@@Z`  
  one-source:012b1c40 slot 16 and libpk/CItem.h. The id list transfer uses the combined count, then removes and inserts each item. Also slot 16 of keyed base 012b1d50.
- 00c0a5c0  `??0CItemIdIndex@@QAE@J@Z`  
  one-source:00c0a6d0 and libpk/PKCTRMorphable.h. Installs 012b1c40 at 00c0a5f0, points the list at its embedded +8 object and passes the single long mode to PKCTRMorphable at 00c185b0.
- 00c0ece0  `??1CScriptHost@@UAE@XZ`  
  one-source:libpk/CScriptHost.h and 00c0edf0. Deleting slot 6 of 012b25a8 calls this body. Removes the bank from the owner tree and destroys its lists, sample array and item dispatcher in reverse order.
- 00c100f0  `?RebuildIdIndex@CItemDispatcher@@QAEXXZ`  
  one-source:00c08d40 and libpk/PKCTRList.h. After loading a bank, invokes slots 5 then 6 on the same first list, converting it to array and back to tree.
- 00c10100  `?MorphIndexesToTree@CItemDispatcher@@QAEXXZ`  
  one-source:00c08d40 and libpk/PKCTRList.h. Before loading, invokes slot 6 MorphToTree on both the first list and the list at +10h in each requested trigger scope.
- 00c10120  `?FindByHash@CItemDispatcher@@QAEPAUCItem@@K@Z`  
  one-source:00c196a0 and libpk/CItem.h. The alternate key path passes its value by address to slot 17 on the +10h name index. The adjacent name lookup uses a CString hash there.
- 00c101d0  `?Find@CItemDispatcher@@QAEPAUCItem@@ABVCString@@PAJ@Z`  
  one-source:libpk/CItem.h and 00c196a0. The same receiver used by FindItem searches its +10h index for the CString hash, then compares any retained text and tracks collisions.
- 00c199a0  `?GetRange@PKCEventTriggers@@UAEMABVCET@LHA@@@Z`  
  one-source:LHA::CEventTriggers slot 4 in FableWin TPI 70c28 and Ego_r 62cfc. Table 012b2f98 slot 4. Both GetRange records 70c18 and 62cec return float and take a const CET reference. Returns minus one for a missing item, else the greatest driver MaxDist read through 00c1ba70.
- 012b25a8  `??_7CScriptHost@@6B@`  
  one-source:libpk/CScriptHost.h and engine/LHA_CBank.h. Seven slots from DeleteMe at 00c0e970 through the deleting destructor at 00c0ffa0. The constructor and destructor both install this bank table.
