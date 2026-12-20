# B_RTREEDTOR_18: The two byte-identical destructors over the map<CWideString, CChecksumCacheFile::CEntry> tree become STLport's ~_Rb_tree and ~map (group-1 collision cleared; best-guess order per R-B1-2 step 3)

B1 (account B) link-first hand kit (group 1, collisions). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/B_RTREEDTOR_18.tsv`, `logs/edits.patch`). Built at 1562c422d7. Gated at 1562c422d7: `KIT_B_RTREEDTOR_18_GATES_PASS` (`logs/land_check.log`).

**Rows (2).** 0x00A61460 `??1?$_Rb_tree@VCWideString@@U?$pair@$$CBVCWideString@@UCEntry@CChecksumCacheFile@@@std@@U?$_Select1st@U?$pair@$$CBVCWideString@@UCEntry@CChecksumCacheFile@@@std@@@3@U?$less@VCWideString@@@3@V?$allocator@U?$pair@$$CBVCWideString@@UCEntry@CChecksumCacheFile@@@std@@@3@@std@@QAE@XZ` (was `?Erase@CRetailTree_erase00a60a00@@QAEXPAUnode@1@@Z`), 0x00A61770 `??1?$map@VCWideString@@UCEntry@CChecksumCacheFile@@U?$less@VCWideString@@@std@@V?$allocator@U?$pair@$$CBVCWideString@@UCEntry@CChecksumCacheFile@@@std@@@5@@std@@QAE@XZ` (was `?Erase@CRetailTree_erase00a60a00@@QAEXPAUnode@1@@Z`).

**Headers.** none

**R-B1-2 kit (one tree type), step 3 best guess.** Callee 0x00A60A00's spelling is STLport's _M_erase over map<CWideString, CChecksumCacheFile::CEntry>, its type proven in its own row (CChecksumCacheFile::Entries, Ego_r.pdb; landed callers); its tracker status is split_unknown only because extra binders, among them this kit's stand-ins, bind it under other spellings. The ~map spelling is in FableWin.pdb's name set (one PDB; a Dinkumware build, same mangled name); the ~_Rb_tree spelling is descriptive-by-library; per A's rule (log 2643) only the ~_Rb_tree row carries a descriptive line, naming both addresses.
**A's caveat (log 2643).** None of the three PDB name sets holds a single ??1?$_Rb_tree@ name, while FableWin.pdb has 167 ??1?$map@ names (its Dinkumware ~_Rb_tree equivalent is always inlined there); this does not overturn the order evidence. Per A's rule, a container-side spelling found in a PDB name set takes no descriptive_names line (tracker move agree_pdb); the placement doubt sits on the _Rb_tree twin's line, which names both addresses.
**Order checks (R-B1-2 step 2), none decisive.** (a) PDB name sets: FableWin.pdb holds ??1?$map for this container but no STLport ??1?$_Rb_tree; its addresses do not order retail's. (b) $MAP: OPEN, no name at either address. (c) Retail neighbours: 0x00A61460 sits among this tree's members (between two insert_unique bodies 0x00A61360 / 0x00A614B0), after the tree's paired clear bodies 0x00A61210 / 0x00A61400; 0x00A61770 directly follows a container constructor whose identity is a stand-in (0x00A61730 ??0_Rb_tree_T_node0x34_00a61730, the 0x34-byte node of this tree: map::map or _Rb_tree::_Rb_tree unproven). The family pattern (a container destructor directly after the container's proven constructor, kits B_RTREEDTOR_1..17) is not available here. Result (step 3): lower = ~_Rb_tree, higher = ~map, a descriptive_names.tsv line on the ~_Rb_tree row naming both addresses; ~map, in FableWin.pdb's name set, takes none (A log 2643).
**Why two addresses (ICF, A log 2621; ICF_ADDENDUM.md).** Fable.exe was linked without identical-COMDAT folding (754 separate `xor al,al ; ret` bodies; a /DEBUG link, where VC7.1 link.exe defaults to /OPT:NOREF,NOICF); both bodies are byte-identical including both absolute call targets and neither is referenced.
**Rows.** Both destructor rows defined ??1CRetailTree_erase00a60a00@@QAE@XZ strongly over a local node model (group-1 collision, LNK2005). 0x00A61460 is now the explicit instantiation of stlport/fable_map.h's ~_Rb_tree for this tree; 0x00A61770 defines the container's empty destructor body (declared by the existing fable_map.h opt-in) and instantiates it. All rows are on shared headers (no row-local class model), grade RELOCATION_MATCH, each object's _M_erase pick-any copy is EQ to 0x00A60A00, and the proof is leafeq with the callee pair (HAND lines: the stand-ins -> 0x00A60A00's own _M_erase spelling).
**Reserved check.** reserved.py (main copy) may list these as plan5/assign/parked; parked rows are released to link_first (main 2026-12-19) and all are on B_LIST group 1.
**Home changes:** none. **Out of band:** none. **Header changes:** none.
**Ownership.** Account B link-first (B_LIST group 1), producer B1 (successor B1b).

**Link items cleared (2).** group 1 collision cleared: ??1CRetailTree_erase00a60a00@@QAE@XZ loses both selves (0x00A61460, 0x00A61770); the stand-in bindings lose these binders, which now bind 0x00A60A00's own spelling.

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (2).** 00a61460 standin -> agree_descriptive; 00a61770 standin -> agree_pdb.

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: The two byte-identical destructors over the map<CWideString, CChecksumCacheFile::CEntry> tree become STLport's ~_Rb_tree and ~map (group-1 collision cleared; best-guess order per R-B1-2 step 3), 2 rows, 2 tracker moves (B1 kit B_RTREEDTOR_18)`
- Body: `The two byte-identical destructors over the map<CWideString, CChecksumCacheFile::CEntry> tree become STLport's ~_Rb_tree and ~map instead of stand-ins; no check orders the destructor pair, so the lower address takes ~_Rb_tree (R-B1-2 step 3 best guess), with descriptive_names.tsv lines. Built at 1562c422d7: 2 tracker moves expected (EXPECTED_MOVES.tsv).`
