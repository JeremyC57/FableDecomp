# CXD_D11_ScriptVtables_1

Base: d3a0c2a2826f003c149fc59b2f8d170a1ca5abc2

19 decisions only. No staged files, header claims or verified moves. 0 unresolved entries.

Each script address occurs in one retail vtable. Slot zero or the adjacent Main method fixes its owner. Slot 5 is between OnPersist and OnInterrupted. The CSpawnedFunc1 specializations occupy slot 4 followed by 00cdd410. Folded PDB aliases are disambiguated by the retail table and its installer, including the Fisticuffs method where the deleting wrapper label conflicts.

The missing override declarations need the vtable emitters, header ownership and F1-H1 checks before landing. Coordinate the spawned methods through the shared CScriptThing table 01238c8c and, for 00d97360, the base table 01231710. CArenaWaveDef has a proven deleting destructor at 00f25cb0. Its source calls the vector destructor at 00f25ce0 under a stand-in. That address belongs to lane C in B6c_self_classmove. Coordinate this change with the binding already present at 00f280a0. No header was changed.

## Evidence

- 00d8f5b0  Vtable 012d597c at 00d8f526, slot 5. Slot 0 00d8f5c0 fixes the owner. Clears a parent game state flag through the reference at +14. Ego_r 00db52e0 and FableWin 037c6d50.
- 00d8f6a0  Vtable 012d5998 at 00d8f616, slot 5. Slot 0 00d8f6b0 fixes the owner. Clears the parent state flag through the reference at +14. Ego_r 00db52e0 and FableWin 037c78d0.
- 00d97360  Vtable 012d613c at 00d95a92, slot 4. Slot 0 00d973a0 fixes the owner. Calls the stored member with the copied CScriptThing and sets the completion flag. Ego_r 00f700d0 and FableWin 03b15cf0.
- 00d9d8f0  Vtable 012d6bf0 at 00d9d577, slot 4. Slot 0 00d9da90 fixes the owner. Calls the stored member with the copied CScriptThing and sets the completion flag. Ego_r 00f700d0 and FableWin 03b16270.
- 00da29b0  Vtable 012d7064 at 00da114f, slot 4. Slot 0 00da29f0 fixes the owner. Calls the stored member with the copied CScriptThing and sets the completion flag. Ego_r 00f700d0 and FableWin 03b16be0.
- 00da5c30  Vtable 012d7564 at 00da5b76, slot 5. Slot 0 00da5c70 fixes the owner. Me slot 18 controls a write to parent +4c. Ego_r 00dd2060 and FableWin 037fd820.
- 00dca660  Vtable 012dac78 at 00dc9984, slot 4. Slot 0 00dca6a0 fixes the owner. Calls the stored member with the copied CScriptThing and sets the completion flag. Ego_r 00f700d0 and FableWin 03b18030.
- 00dd6a00  Vtable 012dc108 at 00dd68d6, slot 5. Slot 0 00dd6a40 fixes the owner. Me slot 18 controls a write to parent +68. Ego_r 00e0d530 and FableWin 0386bc50.
- 00e39100  Vtable 012e37bc at 00e3907d, slot 4. Slot 0 00e39510 fixes the owner. Calls the stored member with the copied CScriptThing and sets the completion flag. Ego_r 00f700d0 and FableWin 03b20080.
- 00e7bb00  Vtable 012ea0ec at 00e7ba76, slot 5. Slot 0 00e7bb10 fixes the owner. Decrements a parent counter through the reference at +14. Ego_r 00edae80 and FableWin 039e8e20.
- 00e83990  Vtable 012eb0f8 at 00e83943, slot 5. Slot 1 00e84b80 fixes the owner. Main in slot 1 identifies the entity. The deleting wrapper name is stale. Ego_r 00ee4d30 and FableWin 03a03720.
- 00ea0ab0  Vtable 012edb5c at 00ea0a26, slot 5. Slot 0 00ea0af0 fixes the owner. Me slot 18 controls a write to parent +68. Ego_r 00e0d530 and FableWin 03a3a640.
- 00ea7610  Vtable 012ee360 at 00ea5b65, slot 4. Slot 0 00ea7650 fixes the owner. Calls the stored member with the copied CScriptThing and sets the completion flag. Ego_r 00f700d0 and FableWin 03b270d0.
- 00eb7990  Vtable 012f05f4 at 00eb78e6, slot 5. Slot 0 00eb79d0 fixes the owner. Me slot 18 controls a write to parent +49. Ego_r 00f23ad0 and FableWin 03a6b560.
- 00ec52f0  Vtable 012f17a8 at 00ec4a89, slot 4. Slot 0 00ec5330 fixes the owner. Calls the stored member with the copied CScriptThing and sets the completion flag. Ego_r 00f700d0 and FableWin 03b29a50.
- 00ed9960  Vtable 012f37d0 at 00ed8771, slot 4. Slot 0 00ed99a0 fixes the owner. Calls the stored member with the copied CScriptThing and sets the completion flag. Ego_r 00f700d0 and FableWin 03b2b2d0.
- 00ef8cc0  Vtable 012f6888 at 00ef8a62, slot 4. Slot 0 00ef8d00 fixes the owner. Calls the stored member with the copied CScriptThing and sets the completion flag. Ego_r 00f700d0 and FableWin 03b2e910.
- 00f06370  Vtable 012f7ebc at 00f0604a, slot 4. Slot 0 00f09c70 fixes the owner. Calls the stored member with the copied CScriptThing and sets the completion flag. Ego_r 00f700d0 and FableWin 03b0c4d0.
- 00f25cb0  Slot zero of 012fb2f0 installed by 00f25c60 and 00f280e0. Destroys the 12-byte creature vector at +2c via 00f25ce0. Transfer at 00f261f0 and Copy at 00f25f50 agree. Ego_r 00cfaae0 and FableWin 03b5c6e0.
