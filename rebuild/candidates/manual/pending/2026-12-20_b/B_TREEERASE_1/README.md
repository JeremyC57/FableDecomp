# B_TREEERASE_1: map<unsigned long, CThreadedFileManager::CFileObject*>'s _Rb_tree::erase(iterator) moves onto stlport/fable_map.h with its caller's spelling, through a per-TU header opt-in that re-exposes the private nested CFileObject name

Account B link-first kit (B2, group 2: wrong binding, split_unknown). Built with `respell_batch.py prep / build --headers` (hand row
edits; `logs/B_TREEERASE_1.tsv`, `logs/HAND.tsv`, `logs/edits.patch`). Built at 0da6dfa284. Gated at 0da6dfa284: `KIT_B_TREEERASE_1_GATES_PASS` (`logs/land_check.log`).

**Problem.** 0x00990430 was a row-local model (`CRemovalTable_00990430::Remove_00990430`, a plain struct over a `Helper_0042a34e`
stand-in), while its only caller CThreadedFileManager::RemoveObject 0x0098EB20 spells the STLport instance
`?erase@?$_Rb_tree@KU?$pair@$$CBKPAVCFileObject@CThreadedFileManager@@@std@@...@QAEXU?$_Rb_tree_iterator@...@@Z` (declared only in its
TU, FABLE_RETAIL_STLP_TREE_ERASE): the caller's reference had no definer (group 2 split_unknown), and the row was dead.

**Row (1).** 0x00990430 explicitly instantiates the shared stlport/fable_map.h erase(iterator) body (FABLE_RETAIL_STLP_TREE_ERASE +
FABLE_RETAIL_STLP_TREE_ERASE_BODY, as the erase(first, last) rows 0x00638EE0 .. use) under the caller's opt-ins (its 12 #defines copied,
needed for engine/CThreadedFileManager.h). RELOCATION_MATCH. No row-local class model; no helper; no compiler flag added. The caller emits
no copy (declaration only), so this row is the only definer (6b below).

**Callee pair (HAND.tsv, LEAFEQ).** HEAD's model called the stand-in `?Helper_0042a34e@@YAPAXPAXPAPAX11@Z`; the header body calls
`?_Rebalance_for_erase@?$_Rb_global@_N@std@@SAPAU_Rb_tree_node_base@2@PAU32@AAPAU32@11@Z`, the spelling 0x0042A34E's own self carries
(both bind 0x0042A34E). The stand-in keeps its many other binders (no table line).

**Header opt-in (R-B2-3, main's answer).** engine/CThreadedFileManager.h gains `FABLE_RETAIL_CTHREADEDFILEMANAGER_CFILEOBJECT_PUBLIC`
(guarded, default off, add-only): `public:` just before `class CFileObject {` and `private:` right after its closing `};`, so only the
nested CFileObject name is re-exposed in the row's TU; no member, layout or other access changes. Step 1 of the answer, the minimal-TU
test on the lane compiler (RTM 13.10.3077, default row flags) without the opt-in: `error C2248: 'CThreadedFileManager::CFileObject' :
cannot access private class declared in class 'CThreadedFileManager'` (three times, one per name in the explicit instantiation), so
VC7.1 does apply access checking there. Access is not part of the mangled name or the bytes; the row's LEAFEQ proves it, and gate 4b
compiles the header's includers unchanged. Modelled on FABLE_RETAIL_CDEFINITIONMANAGER_CINSTANTIATEDEFINFO_DECL (engine/CDefinitionManager.h).
The pair element types are the binder's bound spelling (`pair<const unsigned long, CThreadedFileManager::CFileObject*>`, less<unsigned long>).

**Name.** The spelling is in no PDB name set (egor / fablewin / egod_carved, grep -F on the full mangled name: 0). DESCRIPTIVE.tsv adds
it with basis `one-source:caller-binding` (the binder 0x0098EB20 binds it; STLport 4.6 _tree.h names the member). The catalog name is
already the std one (no ORACLE_EDITS). Old self spelling `?Remove_00990430@CRemovalTable_00990430@@QAEXPAX@Z`: no binder, no other
definer (A rule 2657).

**Link items cleared (group 2 wrong binding).** 0x00990430.

**Home changes.** The row becomes the only definer of the erase instance the caller already references. No copy retired, no caller edited.

**Rows touched that are in band, not on B_LIST / out of band.** None (caller read, not edited; header edit is opt-in only).

**Moves.** EXPECTED_MOVES.tsv: 0x00990430 split_unknown to agree_descriptive.

**Left.** 0 lines. Not in this kit: 0x00BE0BF0 (the R-B2-3 twin): its caller 0x00BE06B0's own insert_unique copy is 194 bytes v retail
180 (NEQ at HEAD), so a header home that matches retail would differ from that copy; held for a caller-side recipe.

## Landing
- Queue subject: `land: _Rb_tree<unsigned long, pair<const unsigned long, CThreadedFileManager::CFileObject*>>::erase(iterator) 0x00990430 moves onto stlport/fable_map.h with its caller's spelling, through a default-off CThreadedFileManager.h opt-in exposing the nested CFileObject name, 1 row, 1 tracker move`
- Body: `Link-first group 2 (account B, B2): the row was a row-local stand-in while CThreadedFileManager::RemoveObject referenced the STLport erase(iterator) instance with no definer. The row now explicitly instantiates the shared fable_map.h body (RELOCATION_MATCH); VC7.1 checks access in explicit instantiations (C2248), so engine/CThreadedFileManager.h gains a per-TU opt-in that re-exposes only the private nested CFileObject name (R-B2-3); descriptive one-source:caller-binding name. Built at 0da6dfa284.`

Coordinator note (A, 2026-12-20): home 0x00990430 (the row; its explicit instantiation is the only definer, as the Home changes line says; COMDAT selection not re-read by the coordinator).
