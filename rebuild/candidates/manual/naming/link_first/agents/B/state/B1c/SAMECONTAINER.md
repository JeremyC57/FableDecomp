# Same-tree-container check for the elimination-placed tree destructors (B1c, A batch-3 ruling (2); origin/FullDecomp 113115990b / 8943a6176a)

## Which landed RTREEDTOR kits were placed by elimination
Retail function order (int3-padded 16-byte starts united with the census rows; unrowed bodies count as neighbours), statuses from naming_status.
A twin is witnessed if it directly follows its tree's constructor (classic) or a directly adjacent neighbour is a non-stand-in, non-descriptive,
non-split_unknown member of the same _Rb_tree instantiation (member run). Otherwise it was placed by elimination.

| Kit | ~_Rb_tree twin | Container dtor (after its ctor) | Twin's retail neighbours | Placement |
|---|---|---|---|---|
| 1 | 0x00B44290 | 0x00B44320 map (ctor 0x00B442E0) | 0x00B44250 this tree's clear (one-source descriptive) / 0x00B442E0 map ctor | elimination |
| 3 | 0x009EF430 | 0x009EF8B0 map (0x009EF870) | 0x009EF400 unrowed / 0x009EF480 unrowed | elimination |
| 4 | 0x00AD2F60 | 0x00AD39A0 map (0x00AD3960) | follows ??0?$_Rb_tree 0x00AD2F20 (agree_std) | classic witness |
| 5 | 0x009EFF10 | 0x009EFFA0 map (0x009EFF60) | 0x009EFEC0 unrowed / 0x009EFF60 map ctor | elimination |
| 6 | 0x00A2CC20 | 0x00A2D290 map (0x00A2D250) | 0x00A2CBD0 vector erase (other) / 0x00A2CC70 unrowed | elimination |
| 7 | 0x00BCE550 | 0x00BCE5E0 map (0x00BCE5A0) | 0x00BCE510 this tree's clear (one-source descriptive) / 0x00BCE5A0 map ctor | elimination |
| 8 | 0x009F1130 | 0x009F1400 map (0x009F13C0) | 0x009F1100 unrowed / 0x009F1180 insert_unique, split_unknown | elimination |
| 9 | 0x009C2630 | 0x009C2B40 set (0x009C2B00) | follows ??0?$_Rb_tree 0x009C25F0 (agree_std) | classic witness |
| 10 | 0x00B2F1F0 | 0x00B2F520 map (0x00B2F4E0) | 0x00B2F1E0 unrowed / 0x00B2F240 insert_unique, split_unknown | elimination |
| 11 | 0x00B96B60 | 0x00B97170 map (0x00B97130) | follows ??0?$_Rb_tree 0x00B96B20 (agree_std) | classic witness |
| 12 | 0x00AD6810 | 0x00AD7300 map (0x00AD72C0) | 0x00AD67E0 unrowed / 0x00AD6860 vector resize (other) | elimination |
| 13 | 0x00AD4F30 | 0x00AD5E00 map (0x00AD5DC0) | 0x00AD4E20 vector, split_unknown (other) / 0x00AD4F80 stand-in | elimination |
| 14 | 0x00A54950 | 0x00A54E50 "map" (0x00A54E10) | 0x00A54940 unrowed / 0x00A549A0 unrowed | elimination (and see hit below) |
| 15 | 0x00AD5F00 | 0x00AD6650 multimap (0x00AD6610) | 0x00AD5ED0 DeleteData (other type) / 0x00AD5F50 unrowed | elimination |

Elimination set: 1, 3, 5, 6, 7, 8, 10, 12, 13, 14, 15. Main's guess omitted 7: its twin follows the tree's clear 0x00BCE510, which is a
one-source descriptive name (only out-of-line clear body), exactly like kit 1's 0x00B44250, so neither is a witness. (16 is classic; 17/18/20
withdrawn; 19's twin fails too, see RULINGS R-B1c-3 / B_RTREEDTOR_19/WITHDRAWN.md.)

## Other containers over the same tree (method)
grep -F of `?$map@ / ?$multimap@ / ?$set@ / ?$multiset@` + the container's template-argument mangling (taken from its landed ~container
spelling) in egor_pdb_names, fablewin_pdb_names, egod_pdb_names, egod_carved_names, egod_pdb_func_names, self_symbols.tsv, reloc_bindings.tsv,
descriptive_names.tsv (samec.py); Ego_r struct layouts for members of a map / multimap / set type over the same key and value, and for a
sole-member wrapper class. Results:

| Kit | Container | Hits (other container kinds) | Verdict |
|---|---|---|---|
| 1 | map<long, CFileBlock> | map only (fablewin 2, census); layout: CEngineStaticMapFileBlockManager::Blocks (2 members) | clean |
| 3 | map<char, CCharString> | map only (egor 1, fablewin 3); CConsole::KeyBindingMap | clean |
| 5 | map<CCharString, CCountedPointer<CConsoleInputBase> > | map only; CConsole::RegisteredConsoleInputs | clean |
| 6 | map<unsigned long, CCountedPointer<C3DAnimation2> > | map only; CAnimationData::Animations | clean |
| 7 | map<unsigned long, CCountedPointer<CVertexBufferWin32> > | map only; CEnginePrimitiveManagerFlareSprites::FlareVertexBuffers | clean |
| 8 | map<unsigned long, CCodeSectionManager::CSectionDesc> | map only; CCodeSectionManager::SectionDesc | clean |
| 10 | map<pair<long,long>, CEngineTextureMorph> | map only; CEngineSurfaceCompositionManager::GeneratedMorphs | clean |
| 12 | map<unsigned long, CContractionReference> | map only; COptimisedVertex::PairContractions | clean |
| 13 | map<pair<long,long>, CCountedPointer<CVertexPairContraction> > | map only (fablewin 3; a local of COptimisedPrimitive::Initialise) | clean |
| 15 | multimap<float, CCountedPointer<CVertexPairContraction> > | multimap only; COptimisedPrimitive::VertexPairContractions (no map<float, ...> over it) | clean |
| 14 | landed as map<CCharString, float> | **HIT: multimap<CCharString, float>** in fablewin (??0, ??1, ??4, insert) and Ego_r (C3DAnimationStats::TimingEvents); NO map<CCharString, float> in any PDB set or layout | **unsound: fix kit B_RTREEDTOR_14_FIX** |

## The hit: RTREEDTOR_14 (tree _Rb_tree<CCharString, pair<const CCharString, float>, ...>, callee 0x00A54240)
- The kit took the container to be map<CCharString, float> because 0x00A54E10 carries `??0?$map@VCCharString@@M...` (agree_std). That name is an
  auto-RE label (rebuild/oracles/auto-re-candidates.tsv, row comment "Types: map<CCharString, float> proven: 00a54240 seed/bind"), not a PDB
  name; a map and a multimap default constructor (and destructor) are byte-identical, and 0x00A54E10 / 0x00A54950 / 0x00A54E50 are all
  unreferenced (no E8/E9, no dword).
- Every PDB source names a multimap over this tree and no map: fablewin_pdb_names has ??0 / ??1 / ??4 ?$multimap@VCCharString@@M... and
  multimap::insert; the Ego_r layout types C3DAnimationStats::TimingEvents (the only member of this type) as
  multimap<CCharString,float,less<CCharString>,...>; 0x00A54E50's landed ~map spelling is in NO PDB set (every other landed ~container in
  kits 1-15 is spelt in fablewin).
- The tree's own members fit a multimap: insert_equal 0x00A54B50 (stand-in "CTimingEventMap", the multimap insert), _M_insert 0x00A546D0,
  _M_copy 0x00A547C0, ??4 0x00A54A90 (bound by 0x00A50C20); there is no insert_unique / map::operator[] over this tree anywhere in the census.
- Fix (B_RTREEDTOR_14_FIX): 0x00A54E10 ??0?$map -> ??0?$multimap (FableWin), 0x00A54E50 ??1?$map -> ??1?$multimap (FableWin; its descriptive
  line deleted, one-PDB per A log 2643), 0x00A54950 stays ~_Rb_tree (the only other container is the multimap whose dtor is 0x00A54E50), its
  row comment and descriptive basis reworded (elimination; container multimap). No caller binds either old spelling except the rows themselves.

## Status (pause, 2026-12-20 ~22:50Z)
- Step C done (one hit: kit 14). Fix kit B_RTREEDTOR_14_FIX is PREPARED, NOT BUILT: $S/p9_b1c/kits/B_RTREEDTOR_14_FIX (KIT.tsv, src/ 3 rows,
  HAND_ADD identity for 00a54950, DESCRIPTIVE.tsv replace 00a54950 + delete 00a54e50, META.json). Resume: `tools/run_kits.sh B_RTREEDTOR_14_FIX`.
  Untested risks: 0x00A54E10 moves off its row-local STLport copy onto stlport/fable_map.h (if it fails to prove, fall back to the existing
  local model with only the instantiation line changed to `template multimap<CCharString, float >::multimap();`); gate 3b residual greps
  `map::~map` / `map::map` across landed rows, so stale census-cache entries may need `CENSUS_TAG=b1c python3 $S/census/drv.py 0 1 <rows>`
  (as done for CLEAR_8_2).
