# SET_CCHARSTRING_FIND: 004B9370 set<CCharString>::_M_find: one caller with its own model
Nothing was compiled for this sheet. "Read" = seen in retail bytes, a source or a table; "inferred" is marked.
## Names
- 004b9370 ??$_M_find@VCCharString@@@?$_Rb_tree@VCCharString@@V1@U?$_Identity@VCCharString@@@std@@U?$less@VCCharString@@@3@V?$allocator@VCCharString@@@3@@std@@ABEPAU?$_Rb_tree_node@VCCharString@@@1@ABVCCharStrin. Self right (ruling D1); ten of eleven binders use it (read).
## Rows to edit (1; symbols, drafts and opt-ins: rows.tsv)
- 004fe630: its set::find becomes the five-argument std::_Rb_tree member template _M_find with the same body, called through a forced-inline helper (draft in src/, tree part only)
## Header edits
- none
## Settled, do not decide again
- 004fe630 is edited in HDR_STRINGEQ for 004115A0 and 00516180: join this edit to that one. The row is on the list of lane B7.
- A port of the whole row to shared headers was tried by SR12 (453 v 440 bytes, ten spellings): do not repeat it.
## Read or inferred, other groups
- The copy of _M_find in the row must be equal to the home; it has the row's own inline Less. If it differs, leave the body out (declaration only).
- PDB self of the row, for later: ?GetNavigationSectionOffsetInFile@CWorldMap@@IBE?AU?$pair@VCCharString@@J@std@@AAVCAFile@@ABV?$set@VCCharString@@U?$less@VCCharString@@@std@@V?$allocator@VCCharString@@@3@@3@@Z.

STATUS: READY TO TRY (compile 1 row, together with HDR_STRINGEQ)
