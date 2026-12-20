# Witness check, A rule 1 (log 2657), for B_RTREEDTOR_17 / _18 / _20 and the _19 pair (B1b, 2026-12-20, HEAD ead02e1e72)

Method: neighbours from rebuild/oracles/self_symbols.tsv at HEAD (two below, two above each address); status from the naming_status
run (ns/ at b1fa8730e1). "Other container" check: grep -F of each tree's key/value fragment in egor_pdb_names, fablewin_pdb_names,
egod_pdb_names, egod_carved_names, and the census (self_symbols.tsv + reloc_bindings.tsv), counting ?$map@ / ?$multimap@ / ?$set@ /
?$multiset@ / ?$_Rb_tree@ spellings. No set or census holds a multimap / set / multiset over any of these four trees; only map.

## B_RTREEDTOR_17: map<unsigned long, CDefPointer<CDefClassBase> >, pair 0x009B6010 (~_Rb_tree) / 0x009B6F80 (~map) -- NO WITNESS
- 0x009B6010: 0x009B5C10 sort_heap<pair<ulong,ulong>> | 0x009B61F0 vector<pair<ulong,long>>::_M_insert_overflow. No tree ctor before it,
  no member of this _Rb_tree instantiation next to it.
- 0x009B6F80: 0x009B6EB0 CArray<CInstantiatedDefInfo*>::DeallocateUnusedMemory | 0x009B70D0 stand-in CRetailVector_009b70d0. No container ctor.
- Other container: PDB sets map only (egor 1, fablewin 3 hits); census map / _Rb_tree only.
- Verdict: no positive witness. HOLD (drop from A's queue).

## B_RTREEDTOR_18: map<CWideString, CChecksumCacheFile::CEntry>, pair 0x00A61460 / 0x00A61770 -- NO WITNESS (strict)
- 0x00A61460: directly after 0x00A61400 = ?CTCCarryable_OnKill stand-in at HEAD (the tree's second clear body; B_RTREECLEAR_8 would name it
  _Rb_tree::clear, but only as an R-B1-4 best guess and that kit is held); two above is 0x00A61360 _Rb_tree::insert_unique of this exact
  instantiation (agree_std). Next above: 0x00A61730 stand-in ??0_Rb_tree_T_node0x34_00a61730 (ctor of this tree's node size, map vs tree unproven).
- 0x00A61770: after the stand-in ctor 0x00A61730; before 0x00A617E0 map::operator[] (agree_pdb, a container member).
- Other container: PDB sets map only (egor 1, fablewin 3); census map / _Rb_tree only.
- Verdict: the directly adjacent neighbour is a stand-in, so rule 1's "adjacent non-stand-in member" is not met. The run
  insert_unique 0x00A61360 -> clear 0x00A61400 -> 0x00A61460 is suggestive (a tree member run), but it only becomes a witness if the
  clear is named on its own evidence (not by R-B1-4 order). HOLD unless A accepts a one-gap run.

## B_RTREEDTOR_20: map<long, CCountedPointer<CEngineSceneMap> >, pair 0x00B97D90 / 0x00B98040 -- NO WITNESS for the twin
- 0x00B97D90: after 0x00B97CB0 vector<CCountedPointer<CUnprovenPointee_00b97cb0>>::_M_insert_overflow (unproven pointee); before
  0x00B97DE0 map::map(const map&) (agree_std, a CONTAINER member, not a member of the _Rb_tree instantiation).
- 0x00B98040: directly after that container copy ctor 0x00B97DE0 (container dtor follows a container ctor: the family pattern supports
  the ~map side); then 0x00B980C0 stand-in ??0CRetailTree_node0x1c.
- Other container: PDB sets map only (egor 55, fablewin 339 -- all map); census map / _Rb_tree only.
- Verdict: the ~map side has a container-ctor neighbour, but the ~_Rb_tree twin has no adjacent tree-instantiation member, which is what
  rule 1 asks. HOLD (drop from A's queue) unless A counts "~map side decided by its ctor neighbour" -- rule 1 says it does not.

## B_RTREEDTOR_19 pair: map<CCharString, CArray<CMeshDataBank::CLipSyncEntry> >, 0x00A2E1B0 / 0x00A2E240 -- WITNESS PRESENT
- 0x00A2E1B0: directly after 0x00A2DEF0 = ?insert_unique@?$_Rb_tree@VCCharString@@U?$pair@...CArray@VCLipSyncEntry... -- a non-stand-in name of
  exactly this _Rb_tree instantiation (status split_unknown only because of extra binders, not a stand-in). Below that: 0x00A2DEB0 (the
  tree's clear, stand-in, this kit's clear row).
- 0x00A2E240: after stand-in ctor 0x00A2E200 (??0_Rb_tree_T_node0x20_00a2e200); before 0x00A2E290 map::operator[] (container member; its
  HEAD self is a mis-spelt vector<CLipSyncEntry> form of the same map, tracker name CArray, split_fixable -- the same container, not another).
- Other container: PDB sets map only (egor 1, fablewin 3); census: map / _Rb_tree only (the vector<CLipSyncEntry> spellings are the
  mis-spelt self of 0x00A2E290 and its binders, the same container).
- Verdict: rule 1 met (adjacent non-stand-in tree member 0x00A2DEF0 + no other container). Rebuild B_RTREEDTOR_19 with the note naming
  the witness. Rule 2: the kit respells 0x00A2DC20's self; its exact HEAD spelling (V?$pair) has one binder, 0x00A2DC20 itself (recursion),
  which the kit carries.
