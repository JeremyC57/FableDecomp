# GLOBALDEF_DTORS: the member destructors of CGlobalDef, and the pair<const long, CCharString> deleting destructor

## Names
- 0045322c ??1?$vector@VCDialogueLayerDef@NSpeechGainManager@@V?$allocator@VCDialogueLayerDef@NSpeechGainManager@@@std@@@std@@QAE@XZ. Sources: Ego_r.pdb member type of CGlobalDef at the called offset; the PDB symbol of ~vector.
- 004543af ??1?$_Rb_tree@JU?$pair@$$CBJVCCharString@@@std@@U?$_Select1st@U?$pair@$$CBJVCCharString@@@std@@@2@U?$less@J@2@V?$allocator@U?$pair@$$CBJVCCharString@@@std@@@2@@std@@QAE@XZ. Sources: Ego_r.pdb CGlobalDef::ConversationCameras; TREE_ERASE_3 (SR21) settles the same tree for _M_erase 00451b4b and clear 00453607.
- 004509d9 ??_G?$pair@$$CBJVCCharString@@@std@@QAEPAXI@Z. Sources: the call in 00451b4b (TREE_ERASE_3); the landed 00cd29f0 binds the same helper spelling for its own tree.

## Rows to edit (4; symbols and opt-ins: rows.tsv)
- 0045322c (draft, NOT compiled: /opt/fable_lane/sr/sheets/GLOBALDEF_DTORS/src/0045322c.cpp): ~vector<NSpeechGainManager::CDialogueLayerDef>: explicit instantiation, the landed form of 0x004533E3; strong becomes pick-any.
- 004543af (draft, NOT compiled: /opt/fable_lane/sr/sheets/GLOBALDEF_DTORS/src/004543af.cpp): ~_Rb_tree of map<long, CCharString>: explicit instantiation, the landed form of 0x004518E1; strong becomes pick-any.
- 004509d9 (draft, NOT compiled: /opt/fable_lane/sr/sheets/GLOBALDEF_DTORS/src/004509d9.cpp): ??_G of pair<const long, CCharString>, called with 0 by _M_erase 0x00451B4B: the harness of the landed 0x004DBE39.
- 00458a4f (draft, NOT compiled: /opt/fable_lane/sr/sheets/GLOBALDEF_DTORS/src/00458a4f.cpp): the seven member calls through the real types (vector, vector, tree, four strings) in place of four extern "C" helpers. Its own name stays @CGlobalDef_dtor@4 here (see Settled).

## Settled: do not decide again
- Order: A respells 00CD29F0 00CD3211 00CD22C0 to the key int, then TREE_ERASE_3, then this sheet (or all in one kit). Today those three rows hold the <long> names that 004543af and 004509d9 need; two addresses would get one name.
- 0045322c does not depend on that order. If a kit wants it earlier: take 0045322c with only the +0x10C and +0x100 calls of 00458a4f and leave the rest of the row for this sheet.
- 00450a14 (__destroy_aux) is SR19's home; this sheet binds it under the spelling that 00472bdd already uses.
- The own name of 00458a4f is ??1CGlobalDef@@UAE@XZ and of its caller 00458a33 ??_GCGlobalDef@@UAEPAXI@Z (both PDBs). engine/CGlobalDef.h declares the destructor but models the members as bytes; a full port is a separate kit.

## Read or inferred
- Read: all rows, retail bytes of 004509d9, 00451b4b, 00453607 and the start of 00458a4f, member types.
- Inferred: explicit destructor calls through the typedefs keep the seven `lea ecx ; call` pairs; if the vector macro also declares the string-vector destructor only (wanted), both vectors bind by name.

STATUS: WAITS (for TREE_ERASE_3 of SR21, which waits for A's rows 00cd29f0 00cd3211 00cd22c0; 0045322c alone is READY TO TRY)
