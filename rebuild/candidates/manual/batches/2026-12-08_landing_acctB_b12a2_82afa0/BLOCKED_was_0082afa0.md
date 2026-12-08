# 0082afa0 CMiniMapDisplay::InitialiseRegionExitMarkers -- BLOCKED (identity / naming ruling), B12A 2026-12-08, 1 grade
Regrade today: park50 research/0082afa0/continuation/0082afa0.cpp, stock headers, /Gr: RELOCATION_MATCH 1393. vt.py PASS
(0082afa0_test.cpp, park50's 128-case fixture). pk_all: 36 EQ, 10 EQ_AMBIG, 121 NOADDR, no NEQ; pickany_vs_retail: all EQ.
payload.json + oracle.tsv written; strict vland: PASS with one
  WARN RELOC_CONFLICT: ??$find@J@?$_Rb_tree@JJU?$_Identity@J@std@@U?$less@J@2@V?$allocator@J@2@@std@@QBE?AU?$_Rb_tree_iterator@JU?$_Const_traits@J@std@@@1@ABJ@Z
  -> 00616580 here, 00b2eb20 in landed 00b2d9f0 (UpdateDiskCache).
The two retail targets are byte-identical 71-byte functions (park50 PHYSICAL_FINDS.tsv); two physical copies mean two link names,
and the repo's STLport set<long> has one find spelling. Retail callers: 00616580 <- minimap (3), CTCWife::CheckAppearanceChanges (3),
CTCCameraPointScriptedSpline::IsCombatSplineValidForAnimAndThing (1); 00b2eb20 <- UpdateDiskCache (1).
New evidence (FableWin, VC10 + MS STL, calls resolved through the ILT thunks; tool $S/w22/b1208/00d2d1a0/tools/fwcalls.py):
  minimap 027d1e20 -> non-const _Tree<_Tset_traits<long>>::find (QAE, 01ca3ff0) x4; CTCWife 02488fe0 -> QAE x3;
  UpdateDiskCache 02d8bfa0 -> const find (QBE, 02223a70); spline 025cb000 -> QBE (method is const in Ego_r and FableWin: QBE).
  => receiver constness separates minimap + wife (non-const) from UpdateDiskCache (const), but the spline (const, calls 00616580 in
  retail) does not fit, and STLport 4.6 set appears to have only `iterator find(const key_type&) const` (repo FABLE_RETAIL_STLP_SET_FIND),
  so no non-const set<long> path is evidenced. The landed self row at 00616580 is a stand-in (?find@CRetailTree_longkey@@QAE...),
  and 0075d8b0 binds a ?find@CAnimSet@@ stand-in there.
Needed: a naming ruling for 00616580 (NF55 / R498-5 did not cover "one spelling, two physical homes"). Options: (a) land with the
conflict explained (both targets EQ, identical bodies); (b) prove the second spelling (non-const _Nonconst_traits tree find, or another
tree instance keyed by long at +0x10) from the STLport 4.6 source tree, which is not on the lane.
