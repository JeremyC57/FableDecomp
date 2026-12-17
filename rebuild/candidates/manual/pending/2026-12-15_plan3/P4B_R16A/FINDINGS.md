# P4B_R16A findings

1. **Outside copies of three of the new selves (pre-existing, listed by step 6b, unchanged by this kit).** The landed rows 0x006B0780
   (CTCPhysicsBase::OnCreate), 0x00780D20 and 0x007A0630 define `FABLE_RETAIL_CDEFPOINTER_RESET` (the AddRef form) and so emit their own
   42-byte select-any copy of `?Reset@?$CDefPointer@$$CBV<T>@@@@QAEXPBV<T>@@@Z` for CPhysicsDef / CFlammableDef /
   CSpecialAbilitiesLightningSpellDef (COMDAT_CMP: 45 v 42 bytes, DIFF; HEAD objects identical). Retail's own copy of each symbol is the
   45-byte adopting body this kit lands, so those rows' Reset opt-in emits a copy no retail address holds. For the coordinator: a later
   kit could check whether those rows' `Reset(0)` expansions also prove with the adopting body (then the AddRef opt-in could retire), as
   the brief left the old opt-in and 0x00779CD0 as they are.
2. **0x005D9FF0 (T3):** every row's explicit instantiation also emits the select-any `?Release@?$CDefPointer@$$CBV<T>@@@@QAEXXZ` copy. For
   CInventoryItemDef retail's picked copy (0x004D69BC) is the size-optimised `and dword ptr [esi],0` form of another TU, ours the `mov` form:
   optimisation mode only, so T3 under the gate rule.
3. **Assign groups (brief item 3, ruling 5), PDB search done:** none of FableWin.pdb (fablewin_obj_functions / fablewin_pdb_names), Ego_r.pdb
   (egor_pdb_names / egor_obj_functions) or the Ego_d carved set names a void member of CIVCountedPointer / CCountedPointer / CDefPointer that
   takes a `const&` (`QAEXAB...`); the only const& members are operator= (`QAEAAV0@ABV0@@Z`, 190 FableWin names), whose return the bytes refute.
   So the P4A_TR1 best-guess route applies to the 16 `?Assign@CIVCP@@QAEXPBU1@@Z` rows (47-byte /Os copies, e.g. 0x0042A6C3) and the 26
   `?Assign@AutoTinyCountedHandle@@QAEXPAU1@@Z` rows.
