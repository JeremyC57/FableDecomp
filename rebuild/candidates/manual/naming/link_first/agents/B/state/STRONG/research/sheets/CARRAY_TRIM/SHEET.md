# CARRAY_TRIM: CArray<T>::DeallocateUnusedMemory for CInstantiatedDefInfo* and pair<unsigned long,long>, with their vector helpers
Nothing was compiled for this sheet. "Read" = seen in retail bytes, a source or a table; "inferred" is marked.
## Names (full symbols in rows.tsv)
- 009B6EB0 -> element `CDefinitionManager::CInstantiatedDefInfo*`: exact symbol in Ego_r.pdb and FableWin.pdb (read). 009B4B80 and 009B4F30 already carry the scope: right.
- 009B4430 -> `_M_range_insert<T*>` on the same element. Iterator (inferred): both CArray instances compile one template, and its call passes begin(), end() of a non-const array. For the pair instance 00A39610 that is proven by its __uninitialized_copy callee (row comment, read); for a pointer element the bytes cannot tell.
- 00A39610 is right; only its caller 00A39A00 spells the iterator const.
## Rows to edit (4; rows.tsv)
1. 009B4430: element scope and iterator, text unchanged. Self and Leaf line change, the binding line too.
2. 009B6EB0: element scope; insert and _M_range_insert as member templates over the iterator.
3. 009AE5F0: `struct CInstantiatedDefInfo` moves into its CDefinitionManager as a class.
4. 00A39A00: `template<class Iter> void insert(T*,Iter,Iter)`.
## Second copies: this is the point to watch
- 009B6EB0 needs visible noinline bodies of reserve, DeallocateMemory and _M_range_insert (a declaration loses the register allocation, row comment). Today they are short stand-ins under the old element name: measured DIFFERENT, 36 v 73 and 124 v 179 bytes (read). With the right element they take the names of the homes 009B4B80, 009B4F30, 009B4430, so in this kit each stand-in is replaced by the home's text.
- 00A39A00 has the same three stand-ins, two of them already under the names of 00A39590 and 00A39950. Same treatment.
- If the caller's bytes break with the real bodies: keep the body that breaks as a declaration only, one at a time. If neither works, stop and leave the row's old name; do not land a differing copy under a right name.
## Decisions
- 009B7B10 (pair<unsigned long,unsigned long>) is the third twin with the const spelling, bound to 009B54E0. It is not in this kit; see SIDE_FINDINGS.tsv. Do it only if 00A39A00 works, with the same change.
- 009AE5F0 also spells CArray<SSubDefEntry> for 009B79B0: a stand-in element. Change it in the same edit if the self of 009B79B0 is a pair (rows.tsv does not count it).

STATUS: READY TO TRY (compile 009B4430, 009B6EB0, 009AE5F0, 00A39A00; compare the three helper copies of 009B6EB0 and of 00A39A00)
