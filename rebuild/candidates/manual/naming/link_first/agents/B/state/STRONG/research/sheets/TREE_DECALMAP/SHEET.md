# TREE_DECALMAP: 0070AFE0 insert_unique of map<long, CEngineTextureDecal>
Nothing was compiled for this sheet. "Read" = seen in retail bytes, a source or a table; "inferred" is marked.
## Names
- 0070afe0 ?insert_unique@?$_Rb_tree@JU?$pair@$$CBJVCEngineTextureDecal@@@std@@U?$_Select1st@U?$pair@$$CBJVCEngineTextureDecal@@@std@@@2@U?$less@J@2@V?$allocator@U?$pair@$$CBJVCEngineTextureDecal@@@std@@@2@@std@. Self right (STLport form; CEngineTextureDecal is in both PDBs).
## Rows to edit (1; symbols, drafts and opt-ins: rows.tsv)
- 0070a570: map::insert must be an inline forwarder to _Rb_tree::insert_unique: replace the local map (which is the tree itself) by the shared stlport/fable_map.h map, or add a local five-argument _Rb_tree with public insert_unique / find and private _M_erase and let map hold it. The stand-in body of insert must go: under the right name it would be a fake copy
## Header edits
- none
## Settled, do not decide again
- Names after the edit: insert_unique 0070AFE0 (public), _M_erase 0070ADB0 (private), find 0070A860 as `??$find@J@?$_Rb_tree@..` (ruling D1).
## Read or inferred, other groups
- HDR_BLENDDESC also edits 0070a570 (vector<CCompositeBlendDesc> copy constructor), TEXTUREDECAL reads it; the row is claimed by B4. One kit for all three edits.
- No draft: the row holds a complete local container model (list, vector, map) and the stand-in insert was tuned for the bytes; a compile loop is needed.

STATUS: READY TO TRY (compile 1 row; more than one round is likely)
