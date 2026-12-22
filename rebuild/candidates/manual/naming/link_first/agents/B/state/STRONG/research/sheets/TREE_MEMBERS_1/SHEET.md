# TREE_MEMBERS_1: map<CCharString,...> members: three lower bounds, distance, two erase members and the two operator[] rows that call them
Nothing was compiled for this sheet. "Read" = seen in retail bytes, a source or a table; "inferred" is marked.
## Names
- 0042ad34 ?_M_lower_bound@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@K@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@K@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@K@std@@@3@@s. Self right. Landed 009CCEF0 binds this name; 0042D131 = map<CCharString, unsigned long>::operator[] and CBankFile::FilenameIndices use the same tree type.
- 00cd2884 ?_M_lower_bound@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@W4EScriptActiveStatus@@@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@W4EScriptActiveStatus@@@std@@@3@U?$less@VCCharString@@@3@V?$allo. Self right (T from its only landed user, SetScriptActiveStatus 00CBFAB8).
- 009d2ba0 ?_M_lower_bound@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@V?$CArray@K@@@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@V?$CArray@K@@@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVC. Only caller, landed 009D4810 (map<CCharString, CArray<unsigned long> >::operator[]), binds this name (read).
- 004753b1 ??$distance@U?$_Rb_tree_iterator@U?$pair@$$CBVCCharString@@J@std@@U?$_Nonconst_traits@U?$pair@$$CBVCCharString@@J@std@@@2@@std@@@std@@YAHABU?$_Rb_tree_iterator@U?$pair@$$CBVCCharString@@J@std@@U?$_Non. Only caller 0047536C = _Rb_tree<CCharString, pair<const CCharString,long> >::erase(key) calls std::distance on the two equal_range iterators (read). The sibling homes take a third tag argument and are __distance; here retail pushes two arguments, so it is distance.
- 008ae380 ?erase@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@V?$vector@VCCharString@@V?$allocator@VCCharString@@@std@@@std@@@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@V?$vector@VCCharString@@V?$alloca. Only caller, landed 008AE420 (erase(key)), binds this name; the present self lacks vector's allocator argument.
## Rows to edit (8; symbols, drafts and opt-ins: rows.tsv)
- 009d2ba0 (home): explicit instantiation of the shared _M_lower_bound in speed mode (draft in src/, form of landed 006BCEC0); the extern "C" stand-in Tree_Lbound leaves
- 004753b1 (home): template std::distance over the map iterator, own body kept (two arguments, no tag: retail pushes two); draft in src/
- 008ae380 (home): one local template changes: `template <class _Tp> class vector : public _Vector_base<_Tp>` becomes `template <class _Tp, class _Alloc = allocator<_Tp> > class vector : public _Vector_base<_Tp>`; self and both callees (007AE0E0 _M_erase, 008AE1E0 erase(iterator)) then carry the allocator and match their homes
- 009ccdf0: type the member FilenameIndices as the tree: add FABLE_RETAIL_STLP_TREE_BOUNDS_OUTOFLINE and FABLE_RETAIL_CCHARSTRING, FABLE_RETAIL_CCHARSTRING_GETASLOWERCASE before the includes, include "stlport/fable_containers.h" and "stlport/fable_map.h" (as landed 009CCEF0); `struct CFilenameMap` goes; member `std::_Rb_tree<CCharString, std::pair<const CCharString, unsigned long>, std::_Select1st<std::pair<const CCharString, unsigned long> >, std::less<CCharString>, std::allocator<std::pair<const CCharString, unsigned long> > > FilenameIndices;`; the two calls become `(CFilenameNode*)FilenameIndices.upper_bound(name)._M_node` and `.lower_bound(name)._M_node`; also replace CCharStringLowerView::ToLower by CCharString::GetAsLowerCase (0099ED10). Leaf code must stay identical; upper bound 009D2B50 gets its right name in the same edit
- 0042d131: replace the local std model by the one of landed 00CD3D2E (draft in src/: that text with the mapped type exchanged): self gets the allocator argument that its five callers already bind, _M_lower_bound becomes the private _Rb_tree member, insert the four-argument map::insert
- 00cd39b1: the same port with the mapped type EScriptActiveStatus (draft in src/)
- 0047536c: local model gets the full STLport argument lists (draft in src/, only template heads change); self and the callees 00475453 and 004753D4 then have their right names too
- 00cd367c: map::insert(iterator, const value_type&) of the same map: take the form of landed 00CD3CAE (draft in src/); it then also binds insert_unique 00CD3282 by its right name
## Header edits
- none
## Settled, do not decide again
- 0042D131 and 00CD39B1 share one wrong self at HEAD (map<CCharString, unsigned long, less>), so both must change in one kit.
- Every new name is already bound by a landed caller, except insert of 00CD367C (formed like landed 00CD3CAE).
- The row 0042CDA6 (map<CCharString, unsigned long>::insert) is A's; 0042D131 binds the four-argument map::insert for it, which is the name A's row must take. Land in any order.
- 00475026 binds 0047536C as ?erase@CStringLongMap: its port belongs to HDR_STRINGEQ (definer there); do not touch it here, tell that sheet's kit.
## Read or inferred, other groups
- Read: bytes, call sites and argument counts, landed spellings, headers. Inferred: that the respelled local models keep their bytes (only template heads and names change).
- 009D2BA0: `_Link_type` return is written out; if VC7.1 rejects the spelling use the text of 006BCEC0 with `::_Link_type`.
- 00475C3B (A's) is the same body for the EGameAction map; its caller 00475BF6 pushes its arguments the same way, so A should name it distance too, not __distance.

STATUS: READY TO TRY (compile 8 rows)
