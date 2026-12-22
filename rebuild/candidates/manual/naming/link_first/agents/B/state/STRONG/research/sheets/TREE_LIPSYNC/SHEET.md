# TREE_LIPSYNC: map<CCharString, CArray<CMeshDataBank::CLipSyncEntry> >
Nothing was compiled for this sheet. "Read" = seen in retail bytes, a source or a table; "inferred" is marked.
## Names (full symbols in rows.tsv)
- 00A290E0 ++: bound by landed 00A2DEF0 (read). 00A2B970 (vector copy constructor): right, no edit.
- 00A2E290: vector model -> operator[] with CArray as value; landed 00A276D0 binds it so, and Ego_r.pdb types LipSyncAnimations with CArray (read).
- 00A2DC90 _M_insert: the iterator gains `_Nonconst_traits`, and the member is private (AAE); base name bound by 00A2DEF0 (read).
- 00A2DAF0 (Cons_val stand-in, no landed caller) -> std::_Construct of the pair (inferred from the bytes: null test, string copy at +0, 00A2B970 at +4, __fastcall; twin of landed 009D3CA0).
## Recipe
Define set of landed 00A2A550 plus the opt-ins in rows.tsv, engine/CMeshDataBank.h.
1. 00A290E0: form of 00AD0A30. 00A2DEF0: form of 00756790. 00A2E290: form of 005698A0 with the vector copy declared only.
2. 00A2DAF0: the form of 009D3CA0 with the element changed.
3. 00A2DC90: second template argument on the row's own iterator, `private:` before the member.
## Order
- AFTER TREEITER_1: that kit redoes 00A2DD90 (same tree) and lists 00A2DEF0 as "nothing to do"; the _M_insert name must be the same in both, private with the traits argument.
## Compare
00A2DEF0 (++) and 00A2E290 (vector copy) are redone here; no other definer.

STATUS: READY TO TRY (after TREEITER_1; compile 00A290E0, 00A2DEF0, 00A2E290, 00A2DC90, 00A2DAF0)
