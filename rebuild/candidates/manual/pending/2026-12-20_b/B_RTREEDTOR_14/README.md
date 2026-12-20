# B_RTREEDTOR_14: The two byte-identical destructors over the map<CCharString, float> tree become STLport's ~_Rb_tree and ~map (group-1 collision cleared; order by retail neighbours per R-B1-2)

B1 (account B) link-first hand kit (group 1, collisions). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/B_RTREEDTOR_14.tsv`, `logs/edits.patch`). Built at 74d58d774a. Gated at 74d58d774a: `KIT_B_RTREEDTOR_14_GATES_PASS` (`logs/land_check.log`).

**Rows (2).** 0x00A54950 `??1?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@M@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@M@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@M@std@@@3@@std@@QAE@XZ` (was `?Erase@CRetailTree_erase00a54240@@QAEXPAUnode@1@@Z`), 0x00A54E50 `??1?$map@VCCharString@@MU?$less@VCCharString@@@std@@V?$allocator@U?$pair@$$CBVCCharString@@M@std@@@3@@std@@QAE@XZ` (was `?Erase@CRetailTree_erase00a54240@@QAEXPAUnode@1@@Z`).

**Headers.** none

**R-B1-2 kit (one tree type).** Callee 0x00A54240's spelling is STLport's _M_erase over map<CCharString, float>, its type proven in its own row from the Ego_r.pdb member (the _Rb_tree<CCharString, pair<const CCharString, float> > that multimap<CCharString, float> C3DAnimationStats::TimingEvents (Ego_r.pdb) shares; the map container is the one whose constructor 0x00A54E10 (agree_std) precedes 0x00A54E50) and its landed callers; its tracker status is split_unknown only because extra binders, among them this pair's stand-in ?Erase@CRetailTree_erase00a54240, bind it under other spellings. STL instance names are descriptive-by-library (EXTRA_RULES: the PDB name sets hold none).
**Order checks (R-B1-2 step 2).** (a) PDB name sets: no STL instance names. (b) $MAP: OPEN, no name at either address. (c) Retail neighbours, decisive: 0x00A54E50 directly follows map::map() 0x00A54E10 (agree_std), and 0x00A54950 sits among this tree's members (_M_insert 0x00A546D0, then a tree _M_copy 0x00A547C0). VC7.1 emitted each container's constructor and destructor together; the same pattern holds across the family (map<CCharString, CBankFileManager::CBankInfo> 0x009AC1C0 / 0x009AC200; map<long, CEngineStaticMapFileBlockManager::CFileBlock> 0x00B442E0 / 0x00B44320, kit B_RTREEDTOR_1). Result: lower = ~_Rb_tree, higher = ~map, both with descriptive_names.tsv lines (DESCRIPTIVE.tsv `add`).
**Rows.** Both rows defined ??1CRetailTree_erase00a54240@@QAE@XZ strongly over a local node model (group-1 collision, LNK2005). 0x00A54950 is now the explicit instantiation of stlport/fable_map.h's ~_Rb_tree for this tree; 0x00A54E50 defines the container's empty destructor body (declared by the existing fable_map.h opt-in) and instantiates it, so the tree destructor inlines into it as in retail. Both grade RELOCATION_MATCH, each object's _M_erase pick-any copy is EQ to 0x00A54240, and the proof is leafeq with the callee pair (HAND line: ?Erase@CRetailTree_erase00a54240 -> 0x00A54240's own _M_erase spelling).
**Reserved check.** reserved.py (main copy) lists both addresses as plan5/assign/parked (D6_shared_other); parked rows are released to link_first (main 2026-12-19, LF1's reserved copy) and both are on B_LIST group 1.
**Home changes:** none. **Out of band:** none. **Header changes:** none.
**Ownership.** Account B link-first (B_LIST group 1), producer B1.

**Link items cleared (2).** group 1 collision cleared: ??1CRetailTree_erase00a54240@@QAE@XZ loses both selves (0x00A54950, 0x00A54E50); the stand-in binding ?Erase@CRetailTree_erase00a54240@@QAEXPAUnode@1@@Z loses these two binders, which now bind 0x00A54240's own spelling.

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (2).** 00a54950 standin -> agree_descriptive; 00a54e50 standin -> agree_descriptive.

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: The two byte-identical destructors over the map<CCharString, float> tree become STLport's ~_Rb_tree and ~map (group-1 collision cleared; order by retail neighbours per R-B1-2), 2 rows, 2 tracker moves (B1 kit B_RTREEDTOR_14)`
- Body: `The two byte-identical destructors over the map<CCharString, float> tree become STLport's ~_Rb_tree and ~map instead of one stand-in destructor defined at both addresses; which is which follows retail's neighbours (the container destructor directly after the container constructor), with descriptive_names.tsv lines. Built at 74d58d774a: 2 tracker moves expected (EXPECTED_MOVES.tsv).`
