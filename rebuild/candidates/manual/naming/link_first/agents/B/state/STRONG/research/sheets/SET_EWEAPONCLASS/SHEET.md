# SET_EWEAPONCLASS: the extra ~set<EWeaponClass> of 00739760 (lane B)

src/ (2 files), edits.patch, rows.tsv, tables.tsv. READ = seen in Fable.exe, a source or an object. INFERRED = concluded.

## Cause: the copy is right, its address in the table is wrong
- The second trial of B6 (/opt/fable_lane/p9_b6/try/g3_00739760: size setting at the end of the file) matches; its ~set<EWeaponClass> is 5 bytes, `jmp ~_Rb_tree` (READ).
- Retail has exactly that: 0045358b `jmp 00451b07`, directly after set<EWeaponClass>::set() 00453572 (READ). It is the only `jmp` to 00451b07, and no call, jump or
  address in the exe refers to 0045358b, like the landed unreferenced set destructor 00535790. So 0045358b is ~set<EWeaponClass> (INFERRED from place, target and form; no PDB name read).
- 00451b07 (23 bytes, clear and free) is ~_Rb_tree, as sheet HDR_TREE ruled. The table has ~set there only because 00453e1a declares ~set as a plain call.
- The first trial (k42/later) has no size setting at the end: ~set, ~_Rb_tree, clear and _M_erase then follow speed code (READ in try/mk/00739760.n.obj: 66 66 51 51 bytes).

## Cure: no header edit
1. 00739760: the second trial text. In its object ~_Rb_tree, clear, _M_erase and ??_GCCombatAbilityData all equal retail (READ in its `out`).
2. 00453e1a: the local set gets a member _Rb_tree with the declared destructor, so the row calls ~_Rb_tree. Same code expected; NOT compiled.
3. Tables: delete the ~set line at 00451b07, book the copy at 0045358b in nohome_copies.tsv.
Land 1, 2 and 3 together: while the old line stands, the check still says NEQ.

## Tried by reading and rejected
- `template<> FABLE_FORCEINLINE set<..>::~set() {}`: still leaves a copy (READ in objects of 00cbfb7d and 00ee91e0).
- Declaring ~set only: the object would then need a ~set from another unit for no gain.

## Notes
- OWNNAMES_DELDTOR_1 says no unit ends in a size setting. For 00739760 that is replaced here: the template copies need it.
- 0045358b has no row; rebuild/manifest/manifest-gaps.tsv lists it. A row later: `#pragma optimize("s", on)` and the form of the landed 0052e1e0.
- Not part of this: the object's 43-byte ??_GCCombatAbilityBlockingData expands the destructor; retail's 004549b2 (26 bytes) calls 00453e1a.
  004549b2 has a stand-in name, so no check sees it today. It will show in every unit with this header once 004549b2 gets its name; then the class destructor must be declared only.

STATUS: 00739760 compiled by B6 (only comments added since), 00453e1a ready to try
CHECKED AT 11b723c571e283829eec86ac9782dfb4a99f7f02
