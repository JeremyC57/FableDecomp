# Ruling for account B (0x0082AFA0 BLOCKED.md): which tree instance owns 0x00616580 and 0x00B2EB20 (agent DEF59, 2026-12-08)

No rows. B's 0x0082AFA0 is not touched. Evidence: address + mnemonic only.

## Answer
**B's binding `??$find@J@?$_Rb_tree@JJU?$_Identity@J@std@@...@QBE?AU?$_Rb_tree_iterator@JU?$_Const_traits@J@std@@@1@ABJ@Z -> 0x00616580` stands.**
- The conflict is account A's: 0x00B2D9F0's binding line and 0x00B2EB20's self carry the same spelling for the second physical copy.
- Until that second copy has a proven spelling, B's row can land with the RELOC_CONFLICT explained (B's option (a)): both targets are EQ
  and byte-identical, and the find<long> callers sit at 0x00616580. This is ruling Q59-2 (RULINGS_NEEDED.tsv) for the coordinator.

## Proven (two sources each)
1. **Every receiver at both homes is `set<long>`, never a map.** The "second tree keyed by long at +0x10" (map<long,T>) hypothesis is refuted
   for every known caller.
   | retail caller | home | receiver | Ego_r.pdb | FableWin.pdb |
   |---|---|---|---|---|
   | 0x00637E40 NThingMap::CThingMapManager::IsGameMapActive(long) const (no manifest row; `lea esi,[ecx+20h] ; call ; setne`) | 0x00616580 | ActiveGameMaps (+0x20, landed 0x006381A0 / 0x006380C0 layout) | set<long> (field type 0x15AE7), ?IsGameMapActive@...@@QBE_NJ@Z (thing_map_manager.obj) | same spelling, QBE (thing_map_manager.obj defines the const set<long> find 0x02223A70) |
   | 0x006D134D / 0x006D1467 / 0x006D1734 CTCWife::CheckAppearanceChanges | 0x00616580 | ThingsSeenThePlayerWear | set<long> (+156) | set<long> non-const find 0x01CA3FF0 (B) |
   | 0x0075D8CF CTCCameraPointScriptedSpline::IsCombatSplineValidForAnimAndThing(long, const CThing&) const | 0x00616580 | ValidAnimList | set<long> (+204) | QBE (B) |
   | 0x0082B1D7 / 0x0082B1FB / 0x0082B378 minimap, 0x005FEB1E / 0x005FEB5B / 0x005FEECA inventory map (both B's rows) | 0x00616580 | (B) | - | set<long> (B: _Tset_traits<long>) |
   | 0x00B2DB6E CEngineSurfaceCompositionManager::UpdateDiskCache | 0x00B2EB20 | the `const set<long>*` parameter (`mov ecx,[esp+0B4h]`) | S_BPREL32 limit_to_textures `const std::set<long>*` | same |
2. **Constness does not separate them.** IsGameMapActive (QBE in both PDBs, on its own member) and the spline (QBE) call 0x00616580, and
   UpdateDiskCache (a const set pointer) calls 0x00B2EB20. B's option (b) "non-const _Nonconst_traits find" does not fit.
3. **There is no library-wide mangling split.** 0x00B2EB20 sits with wwengine3d_r.lib's objects and 0x00616580 with wishworld_r.lib's
   (Ego_r.modules.txt). But engine code calls game-region STL instances directly (from 0x00B20000..0x00B40000: vector<long>::resize
   0x004428F0, the set<unsigned long> tree 0x00514C10 / 0x004CF810, _Rb_global<bool>::_Rebalance 0x0042971D), and bbblib1 (0x00AD918E,
   0x00ACBD2C) calls set<long>::insert_unique 0x00512DA0. So the libraries share STLport spellings, and the two physical copies need two
   different link names.
4. **Each home has its own uncalled set-level wrapper.** 0x00616B70 calls 0x00616580 and 0x00B2EBF0 calls 0x00B2EB20, with the same bytes
   (`mov eax,[esp+8] ; push esi ; mov esi,[esp+8] ; push eax ; push esi ; call ; mov eax,esi ; pop esi ; ret 8`). Neither has a caller or
   an absolute reference: retail kept unreferenced COMDATs (no /OPT:REF) and did not fold identical ones (no /OPT:ICF). So two set-level
   names exist too.

## Not proven (why no second spelling is handed as a NAME_FIX)
- **Candidate:** STLport 4.6.1's member-template find (`template <class _KT> const_iterator find(const _KT&) const`, fable_map.h's
  cited `_tree.h` 457-467) instantiated on two key types.
  - VC7.1 compiles `_Rb_tree<long,...>::find<KT>` to the same 71 bytes for KT = long, unsigned long and int (evidence/KT_find_instances.cpp,
    ldiff v both homes: only label text differs).
  - IsGameMapActive and the spline pass `long`.
  - FableWin's UpdateDiskCache key local `graphic_index` is `unsigned long` (S_BPREL32; Ego_r has no block locals). The landed 0x00B2D9F0
    needed a `const long filter_key = static_cast<long>(graphic_index)` device.
  - So 0x00B2EB20 = `??$find@K@...ABK@Z` (find<unsigned long>) is the best-evidence second spelling. But it needs set::find itself to
    forward _KT, which needs the STLport 4.6.1 `_set.h` text (not on the lane).
- **Binder variants tried: no match.** Two honest 0x00B2D9F0 variants with a templated set::find overlay (x/q1/u1.cpp, u2.cpp) did
  not reproduce retail (220 / 219 v 216 lines). VC7.1 kept `??$find@K@?$set@...` out of line, where retail calls the tree find directly.
- **Resulting state:** the candidate is a hypothesis for the coordinator (Q59-2), not a respell.

## Name fixes (dependent: they cannot land while 0x00B2EB20 carries the same self)
- 0x00616580 self `?find@CRetailTree_longkey@@...` -> the `??$find@J@` spelling above (the landed 0x00B2EB20 model: explicit
  instantiation on stlport/fable_map.h with FABLE_RETAIL_STLP_TREE_CONSTFIND_TEMPLATE_BODY).
- 0x0075D8B0's binding `?find@CAnimSet@@QAE?AUCAnimSetIterator@@ABJ@Z 00616580` -> the same spelling (a port of 0x0075D8B0 onto set<long>).
- Both are in NAME_FIXES.tsv, marked "after Q59-2".
