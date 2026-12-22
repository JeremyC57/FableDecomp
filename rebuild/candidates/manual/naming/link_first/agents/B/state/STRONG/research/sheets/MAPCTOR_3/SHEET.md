# MAPCTOR_3: three std::map default constructors that carried the name of CDisplayManager::CopyBackBufferToTexture

Settles 009bf5e0 (7 blocks, no edit of its own), 00453554 (2), 004df84e (1), 004df956 (1). 9 rows to edit, no header edit.

## Names
- 009bf5e0 keeps ?CopyBackBufferToTexture@CDisplayManager@@QAEAAVCTexture@@XZ (both PDBs, landed body and callers).
- 004df84e map<long,CDefString>::map(), 004df956 map<long,float>::map(), 00453554 map<EDamageAttribute,float>::map(). Types: the members that the landed constructors of CHeroExperienceDef, CExperienceDef, CArmourDef and CHitParameters
  build with them, as Ego_r.pdb gives them. Second source: 004e0860 and 00458573 bind two of the names already.
- Each calls its own tree constructor (004dd1f2, 004dd405, 00451a9c), and that its own base constructor (004db8b3, 004dbafc, 004512b6). Every one of the six has exactly one caller, so its type follows.

## Rows to edit (all in src/, NOT compiled)
- 004df84e 004df956 00453554: explicit instantiation, the text of the landed twin 004dfa89 with other types.
- 004dd1f2 004dd405 00451a9c: the text of the landed twin 004dd501. 004db8b3 004dbafc 004512b6: the text of the landed twin 004dbc16.
- Why the six callees: after the respell 00453554 asks for the true name of its tree constructor. Five landed objects define that name with speed-size copies, so the retail row 00451a9c must own it; the same holds for 004512b6.
- Tests stay as they are (none includes its row).

## Read or inferred
- Read: all callers and callees in retail, Ego_r.pdb layouts, the landed twins. The bytes of each row equal its twin except for the call targets.
- Inferred: that sizeof(CDefString) is 4 in engine/CDefString.h as in the 18h-byte node (retail's own `push 18h` says so).

STATUS: READY TO TRY (nine respells on landed twins; compile 004df84e with engine/CDefString.h first)
