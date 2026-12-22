# TREE_SETULONG: set<unsigned long>::_M_erase 004CF810: four binders with own models
Nothing was compiled for this sheet. "Read" = seen in retail bytes, a source or a table; "inferred" is marked.
## Names
- 004cf810 private: void __thiscall std::_Rb_tree<unsigned long, unsigned long, struct std::_Identity<unsigned long>, struct std::less<unsigned long>, class std::allocator<unsigned long>>::_M_erase(struct std::_Rb_tree_node<unsigned long> *). Self right; bound by 21 landed rows (read).
## Rows to edit (4; symbols, drafts and opt-ins: rows.tsv)
- 00ad7400: replace CRbTreeNode / CRbTree / CPair by the STLport-shaped local tree (draft in src/); 004CF810, 00AD14E0 and 00AD5240 get their right names
- 00ae7150: keep the self (unreferenced in retail; ~_Rb_tree<unsigned long> is 004D0740 and ~set<unsigned long> is 004D0E20, so neither name is free). Only the callee changes: run the shared tree destructor in line (draft in src/)
- 00ad71b0: local model only: `less` and `pair` are structs in STLport (class -> struct, draft in src/); also corrects the binding of 00AD5240
- 008a0cb0: the parameter is set<unsigned long> and the function is virtual (Ego_r and FableWin agree): draft in src/. The same text gives 009C8990 its right name (NGameText::CDataBank, const, unsigned long) and 004FAEE0 its landed one (CTCTalk::GetDialogueVoice)
## Header edits
- none
## Settled, do not decide again
- 004D0740 and 004D0E20 are already ports on the shared header at HEAD; no edit.
- The self change of 008A0CB0 ships with no binder: retail reaches it only through the vtable slot at 0126185C.
## Read or inferred, other groups
- Row 008A0CB0 also stands as a binder in HDR_STRINGEQ (its name for 004115A0 is right there, no edit): one edit, here.
- Inferred: that the respelled local models keep their bytes.

STATUS: READY TO TRY (compile 4 rows)
