# SCREENEFFECT_SET: set<CStackEntry*>::find of CScreenEffectPriorityStack and its seven local-model callers
Nothing was compiled for this sheet. "Read" = seen in retail bytes, a source or a table; "inferred" is marked.
## Names
- 008839e0 ??$find@PAUCStackEntry@CScreenEffectPriorityStack@NScreenEffect@@@?$_Rb_tree@PAUCStackEntry@CScreenEffectPriorityStack@NScreenEffect@@PAU123@U?$_Identity@PAUCStackEntry@CScreenEffectPriorityStack@NScr. Landed ScreenFilterSetFlags 00881A40 (shared headers) binds this name; ruling D1: tree find is a member template.
## Rows to edit (8; symbols, drafts and opt-ins: rows.tsv)
- 008839e0 (home): explicit instantiation of the shared const member-template find (draft in src/, form of landed 00B2EB20); replaces the stand-in CRetailTree_ulongkey
- 00880f60: exchange the local SKeyNode / CKeySet for the STLport-shaped tree typedef, call find<CStackEntry*> (draft in src/; the same block in all seven rows)
- 00881010: exchange the local SKeyNode / CKeySet for the STLport-shaped tree typedef, call find<CStackEntry*> (draft in src/; the same block in all seven rows)
- 008810c0: exchange the local SKeyNode / CKeySet for the STLport-shaped tree typedef, call find<CStackEntry*> (draft in src/; the same block in all seven rows)
- 00881150: exchange the local SKeyNode / CKeySet for the STLport-shaped tree typedef, call find<CStackEntry*> (draft in src/; the same block in all seven rows)
- 008811d0: exchange the local SKeyNode / CKeySet for the STLport-shaped tree typedef, call find<CStackEntry*> (draft in src/; the same block in all seven rows)
- 00881820: same block; this row calls only erase(key) 00884710, whose name then is right
- 00881860: same block; this row calls only erase(key) 00884710, whose name then is right
## Header edits
- none (a port to engine/NScreenEffect_CScreenEffectPriorityStack.h is possible but not needed for the names)
## Settled, do not decide again
- CStackEntry is a struct nested in class CScreenEffectPriorityStack (landed spelling PAUCStackEntry).
- find is called with the key type written out, because the argument is a derived pointer and must convert before the call (retail stores the converted pointer in the argument slot).
## Read or inferred, other groups
- Read: bytes, callers, landed names. Inferred: that the respelled models keep their bytes.

STATUS: READY TO TRY (compile 8 rows)
