# B_RTREEDTOR_11: The two byte-identical destructors over the map<EEngineRenderLayer, CEngineSceneRenderStats> tree become STLport's ~_Rb_tree and ~map (group-1 collision cleared; order by retail neighbours per R-B1-2)

B1 (account B) link-first hand kit (group 1, collisions). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/B_RTREEDTOR_11.tsv`, `logs/edits.patch`). Built at c6de225b61. Gated at c6de225b61: `KIT_B_RTREEDTOR_11_GATES_PASS` (`logs/land_check.log`).

**Rows (2).** 0x00B96B60 `??1?$_Rb_tree@W4EEngineRenderLayer@@U?$pair@$$CBW4EEngineRenderLayer@@VCEngineSceneRenderStats@@@std@@U?$_Select1st@U?$pair@$$CBW4EEngineRenderLayer@@VCEngineSceneRenderStats@@@std@@@3@U?$less@W4EEngineRenderLayer@@@3@V?$allocator@U?$pair@$$CBW4EEngineRenderLayer@@VCEngineSceneRenderStats@@@std@@@3@@std@@QAE@XZ` (was `?Erase@CRetailTree_erase00b95ee0@@QAEXPAUnode@1@@Z`), 0x00B97170 `??1?$map@W4EEngineRenderLayer@@VCEngineSceneRenderStats@@U?$less@W4EEngineRenderLayer@@@std@@V?$allocator@U?$pair@$$CBW4EEngineRenderLayer@@VCEngineSceneRenderStats@@@std@@@4@@std@@QAE@XZ` (was `?Erase@CRetailTree_erase00b95ee0@@QAEXPAUnode@1@@Z`).

**Headers.** none

**R-B1-2 kit (one tree type).** Callee 0x00B95EE0's spelling is STLport's _M_erase over map<EEngineRenderLayer, CEngineSceneRenderStats>, its type proven in its own row from the Ego_r.pdb member (CEngineScene::RenderStats, Ego_r.pdb) and its landed callers; its tracker status is split_unknown only because extra binders, among them this pair's stand-in ?Erase@CRetailTree_erase00b95ee0, bind it under other spellings. STL instance names are descriptive-by-library (EXTRA_RULES: the PDB name sets hold none).
**Order checks (R-B1-2 step 2).** (a) PDB name sets: no STL instance names. (b) $MAP: OPEN, no name at either address. (c) Retail neighbours, decisive: 0x00B97170 directly follows map::map() 0x00B97130 (agree_pdb), and 0x00B96B60 directly follows the same tree's _Rb_tree constructor 0x00B96B20 (agree_std). VC7.1 emitted each container's constructor and destructor together; the same pattern holds across the family (map<CCharString, CBankFileManager::CBankInfo> 0x009AC1C0 / 0x009AC200; map<long, CEngineStaticMapFileBlockManager::CFileBlock> 0x00B442E0 / 0x00B44320, kit B_RTREEDTOR_1). Result: lower = ~_Rb_tree, higher = ~map, both with descriptive_names.tsv lines (DESCRIPTIVE.tsv `add`).
**Rows.** Both rows defined ??1CRetailTree_erase00b95ee0@@QAE@XZ strongly over a local node model (group-1 collision, LNK2005). 0x00B96B60 is now the explicit instantiation of stlport/fable_map.h's ~_Rb_tree for this tree; 0x00B97170 defines the container's empty destructor body (declared by the existing fable_map.h opt-in) and instantiates it, so the tree destructor inlines into it as in retail. Both grade RELOCATION_MATCH, each object's _M_erase pick-any copy is EQ to 0x00B95EE0, and the proof is leafeq with the callee pair (HAND line: ?Erase@CRetailTree_erase00b95ee0 -> 0x00B95EE0's own _M_erase spelling).
**Reserved check.** reserved.py (main copy) lists both addresses as plan5/assign/parked (D6_shared_other); parked rows are released to link_first (main 2026-12-19, LF1's reserved copy) and both are on B_LIST group 1.
**Home changes:** none. **Out of band:** none. **Header changes:** none.
**Ownership.** Account B link-first (B_LIST group 1), producer B1.

**Link items cleared (2).** group 1 collision cleared: ??1CRetailTree_erase00b95ee0@@QAE@XZ loses both selves (0x00B96B60, 0x00B97170); the stand-in binding ?Erase@CRetailTree_erase00b95ee0@@QAEXPAUnode@1@@Z loses these two binders, which now bind 0x00B95EE0's own spelling.

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (2).** 00b96b60 standin -> agree_descriptive; 00b97170 standin -> agree_descriptive.

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: The two byte-identical destructors over the map<EEngineRenderLayer, CEngineSceneRenderStats> tree become STLport's ~_Rb_tree and ~map (group-1 collision cleared; order by retail neighbours per R-B1-2), 2 rows, 2 tracker moves (B1 kit B_RTREEDTOR_11)`
- Body: `The two byte-identical destructors over the map<EEngineRenderLayer, CEngineSceneRenderStats> tree become STLport's ~_Rb_tree and ~map instead of one stand-in destructor defined at both addresses; which is which follows retail's neighbours (the container destructor directly after the container constructor), with descriptive_names.tsv lines. Built at c6de225b61: 2 tracker moves expected (EXPECTED_MOVES.tsv).`
