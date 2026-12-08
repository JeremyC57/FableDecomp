# 00ee8390 NScript::CCS_OakValeRevisitedScript::OakVale -- MATCHED (B12A run 4)

## What made it match (symptom -> source form)
- Symptom (DIFFER 1224v1240, 12 difflines): retail expands vector<CScriptThing>::resize(size_type) -- `CScriptThing()` 0x006E7B40,
  `resize(n, const T&)` 0x00D34AC0 and `~CScriptThing` 0x004AA840 all CALLED inside the expanded wrapper -- while the
  GetThingWithScriptName temporary's ~CScriptThing is expanded. Plain `inline` resize(n) was declined (call), __forceinline expanded both levels.
- Form: the existing shared opt-in `FABLE_RETAIL_UISTATE_VECTOR_TRANSFER_PASS31` (stlport/fable_containers.h: FABLE_FORCEINLINE
  resize(n) with `#pragma inline_depth(1)` around the inner call; same shape as landed 0x00625160). One grade: a1 RELOCATION_MATCH.
  Same lever as the 00cfbdf0 predicate dtor (forceinline outer, inline_depth-limited inner).
- Cleanup grades (all RELOCATION_MATCH): row-local class -> shared engine/CCS_OakValeRevisitedScript.h with
  FABLE_RETAIL_CCS_OAKVALEREVISITEDSCRIPT_OAKVALEFLAG_MAP (+ FABLE_RETAIL_CLEVELSCRIPTBASE); row-local `__forceinline` handle operator=
  -> FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_FORCEINLINE_ASSIGN; row-local inline ~CScriptThing ->
  FABLE_RETAIL_EMPTY_SCRIPT_THING_CLEANUP_PASS31; the movie CCountedPointer dtor specialisation body -> declaration only (as landed 0x00E64FB0).
  The row-local enum EScriptAIPriority stays (385 landed rows do the same).
- No header overlay (hdr/ empty). No /d2 flags.

## Name
?OakVale@CCS_OakValeRevisitedScript@NScript@@QAEXXZ: Ego_r.pdb (egor_pdb_names 0x00F61460) + FableWin.pdb (0x03AD51D0); by elimination
against ctor 0x00EE8100, RegisterMain 0x00EE8210, Main 0x00EE82D0 (only caller), OakValeFire 0x00EE8870 (landed). The manifest
catalog name `DoMission_OakValeRevisited` (_global) is wrong: NAME_FIXES.tsv.

## Checks
- vt.py 00ee8390_test.cpp: PASS (test can fail: exact call log incl. two early-exit paths).
- addmatch -> payload.json / oracle.tsv; strict vland self-check: RELOCATION_MATCH PASS, no WARN / RELOC_ / NOT_GENUINE lines.
- (superseded by the follow-up below) first pick-any: 21 EQ, 11 NEQ, all shared-header STLport / implicit COMDATs with no body in the row:
  map<CCharString,CScriptGameResourceObjectScriptedThingBase> operator[] 0x00CD3D2E (retail 118 B frame-pointer body) and
  _Rb_tree::_M_erase 0x00CD344A are leaf-referenced; the others (insert, clear, pair ctor/dtor, less, ScriptedThingBase ReleaseData,
  __copy<CScriptThing*>, ~CSpawnedFuncBase, ~MovieBase) are not. The same map instance is used by 161 landed rows
  (shared-header copies), so this is existing debt under rulings R1/R10, not new. Not proven with comdat_cmp: vland would not rebuild
  a landed address (0x00E68B20) for the census. pk.py: its table is for another row (all ABSENT).
- COORDINATOR: the PASS31 device also makes VC7.1 emit an unreferenced (only .debug$F) SELECT_ANY COMDAT of
  ?resize@?$vector@VCScriptThing@@V?$allocator@VCScriptThing@@@std@@@std@@QAEXI@Z. It is unbound in reloc_bindings (Ego_r has the function
  at 0x00D472C0), so no pick-any check covers it; see 00d6d080/NOTES.md for the same copy against a landed owner.

## Pick-any follow-up (same run, after the advisor review)
- Added the existing FABLE_RETAIL_STLP_MAP_INDEX_DECL_ONLY (map operator[] 0x00CD3D2E called, no copy) and
  FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY (NF178b cast-map form; _M_erase 0x00CD344A called, no copy): p1 / p2 RELOCATION_MATCH.
  Final source is now v/p2.cpp (payload.json / oracle.tsv rewritten; strict vland PASS, no WARN / RELOC_ / NOT_GENUINE).
- pick-any now: no leaf-referenced NEQ. Left (all unreferenced, shared-header copies): ~CScriptGameResourceObjectMovieBase 0x006E7B80,
  _Rb_tree::clear 0x00CD3699, CCountedPointer<STB>::ReleaseData 0x007E70E0 (+ 00ee8390: __copy<CScriptThing*> 0x008AC2A0,
  ~CSpawnedFuncBase 0x00CDD4C0; 00d6d080: ~vector<STB> 0x00CD319B and the resize(n) 0x00CD3DA4 copy described above).
- R1 census not proven: no landed cast-map object exists on disk (searched $S/lv* and $S/land without a depth limit).
