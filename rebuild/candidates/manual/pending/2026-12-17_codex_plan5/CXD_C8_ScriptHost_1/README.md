# CXD_C8_ScriptHost_1

Base: facaa7c9690491b1b445ba6164a25c54ad4b69f7

## Scope

Orders 130 and 2120 intersect at the destructor's call to DeleteAllGroups and its call to DeleteGroup. Of 23 records, eight have decisions, eleven inherit their constructor under RP-1 and four remain open in LEFT.tsv. The pending check accepted eight decisions against 28 ledger lines. The reservation check returned RESERVED_OK. No staged changes or header claims.

## CScriptHost

The seven retail entries at 012b25a8 are 00c0e970, 00c0e980, 00c0eb70, 00c0ea10, 00c0e6b0, 00c0e600 and 00c0ffa0. The constructor at 00c0edf0 installs that table at 00c0ee1b. Keep CScriptHost as the private implementation name in libpk/CScriptHost.h. The public CBank interface in engine/LHA_CBank.h gives slot 3 as RemoveDeferredTriggerTable. Coordinate that declaration with the separate EventScripts header work on slots 1, 2 and 5. The new spelling is a decision only.

The destructor at 00c0ece0 calls four methods directly. At 00c0ed0e it drains driver groups from +74h through 00c0eb40. Its inner call to 00c0eb20 reaches the group destructor at 00c1e850. At 00c0ed15 it drains the driver list at +50h. At 00c0ed1c it drains the sample array at +2ch. At 00c0ed23 it removes the deferred trigger table at +60h. The second and third calls keep their existing names in the shared header. CItemDispatcher at +0ch is destroyed after these calls.

Carry 01211105, 0121110d, 01211118, 01211123, 0121112b, 01211136, 0121113e, 01211149, 01211151, 0121115c and 01211164 with 00c0edf0. The memory sample factory and its unwind stay untouched because of the prior g12 rejection. The driver and group factories have matching unwind aliases that tripped ONE_ADDRESS. Keep their existing names pending coordinator review.

## Misattributed OnDie functions

The actual CTCMapwho::OnDie is slot 13 at 0071a7c0 per engine/CTCMapwho.h. Of the three functions in the old group, 00c0eb20 is the host method described above.

The MAP_LEADS entry at 005c1981 is P1, one source. CCountedPointer of the CCharString vector stores this deleter in Reset at 005c1e91. The row is shared with lane C. Preserve its destructor binder when applying the proven static fastcall signature.

The exact Boost checked_delete spelling at 006b5870 is one-PDB, FableWin. Retail takes the pointer in ECX and conditionally destroys the stack at +90h and frees the enclosing object. The Ego_r member offset in engine/CEnvironmentSpellEffectInterpolator.h and the same adjustment in its 006b83e0 method identify the type.

## Additional address references

- 00c0eaf0  `?DeleteAllScripts@CScriptHost@@QAEXXZ`  
  one-source:libpk/CScriptHost.h and 00c0ece0. Retain the existing private header and landed method spelling. Destructor call 00c0ed15 invokes this loop over Drivers at +50h. At 00c0eb06 the loop calls DeleteDriver at 00c0ead0 and repeats until GetFirst returns null.
- 00c0ec60  `?ClearAll@CScriptHost@@QAEXXZ`  
  one-source:libpk/CScriptHost.h and 00c0ece0. Retain the existing shared method. The third cleanup at 00c0ed1c walks Samples at +2ch in reverse through the count at +34h and calls DestroyOwner at 00c0ec10 via 00c0ec7a.
