# 00bd2360 CEnginePrimitiveManagerAnimatedMeshesBase::PreloadPrimitive -- B12A run 2 (2026-12-08): MATCHED, land-ready as debt (6 grades)
## What made it land-ready
- Primary: park50 continuation source unchanged (v/c0.cpp), `// Flags: /Gr /d2inlT400` (the landed sibling
  CEnginePrimitiveManagerStaticMeshesBase::PreloadPrimitive 0x00BA4C10 carries the same flags), stock headers: RELOCATION_MATCH 1159.
  00bd2360.cpp = c0 + a `// Pick-any:` note (comment only), regraded RELOCATION_MATCH.
- Held copy ?GetMagnitude@C3DVector@@QBEMXZ (33 B, retail 0x00C25970, emitted, not called by the leaf; FABLE_RETAIL_C3DVECTOR_MAGNITUDE_X_THEN_YZ
  body) qualifies for the 2026-11-24 debt route:
  1. same copy landed: cmpcopy SAME (bytes, relocs, selection) with the copies of landed 0x008E5D40, 0x00986210, 0x0082FD90 (rebuilt today, wit/);
  2. no fix: every copy-EQ body (default, SQUARED_LOCAL, NAMED_SQUARED, SQRTF; probe t/comp.tsv) grades DIFFER(1161v1159) (4 grades today;
     XY_THEN_Z is copy-NEQ); park50 RESULTS row 26 records the same;
  3. nothing else: pickany_vs_retail on the lander's object: 3 EQ + this NEQ; no ??_G / vtables emitted;
  4. booked: `// Pick-any:` lines in the row; the copy's T3 emitter line is the coordinator's.
- Test 00bd2360_test.cpp = park50 continuation fixture: vt PASS with the row object, LINK_FAIL without; mutant (get_flags 0x10) FAIL.
  Weakness: a doubled distance still PASSes (the fixture does not pin the distance-driven LOD choice).
- addmatch + strict vland: RELOCATION_MATCH PASS, no WARN / RELOC_. No header overlay.
## Follow-up checks (2026-12-08)
- /d2inlT bracket: T200 and T300 DIFFER(842v1159), T399 RELOCATION_MATCH. Kept T400: the landed sibling
  CEnginePrimitiveManagerStaticMeshesBase::PreloadPrimitive 0x00BA4C10 (same object family) lands with `/Gr /d2inlT400`, and the
  object rules ask for one flag set per object; the critical score lies in 301..399 (not bisected further).
- The GetMagnitude copy is NOT leaf-called (pk_all: leaf=n reach=n): the 2026-11-21 line "not leaf-bound and bound at HEAD: debt, queued"
  applies alongside the 2026-11-24 conditions above.
- pk_all.py (repo lane_tools/pk_all) on the lander's object: 5 EQ, 1 NEQ (this GetMagnitude), 42 NOADDR.
