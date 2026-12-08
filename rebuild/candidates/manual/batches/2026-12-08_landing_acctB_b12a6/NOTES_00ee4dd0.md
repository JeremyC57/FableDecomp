# 00ee4dd0 CTourGuideFollower::Main -- B12A run 6 (2026-12-08): MATCHED

What made it match: the per-exit ~CTimer pad split. With `for (;;) { ...; Game->NewScriptFrame(); }` (f0, DIFFER 1925v1946, 7 hunks)
VC7.1 shares one ~CTimer unwind pad between the exits. The sibling loop form `for (; true; Game->NewScriptFrame())` (as in sibling
Main 0x00EE57B0) changes the static block-frequency model, so each exit gets its own pad as retail has -> RELOCATION_MATCH (f1).

- Source: 00ee4dd0.cpp (f1 + comment only; graded RELOCATION_MATCH). Grades: 3 (count_grades.py).
- Header opt-in: hdr/engine/CV_TourGuideScript.h, add-only `FABLE_RETAIL_CV_TOURGUIDESCRIPT_FOLLOWER` (class CTourGuideFollower :
  CEntityScriptBase, size 0x20; members ParentClass +0x14, PMasterData +0x18, FollowerSpokenToHeroThisWaypoint +0x1c), rebuilt today
  from the CURRENT repo header (the first f0-f2 grades were SRC_FAIL because the repo header lacks this opt-in). pin_asserts: 3 pinned;
  the new FABLE_STATIC_ASSERT(sizeof == 0x20) is not pinned by the tool -- coordinator to note.
- Test: 00ee4dd0_test.cpp (hand841 model test), vt.py PASS.
- addmatch.py: payload.json + oracle.tsv written. vland strict self-check: `00ee4dd0 RELOCATION_MATCH PASS Main`, WINS 1, no WARN/RELOC_.
- Pick-any: pickany_vs_retail.py 8 EQ, 0 NEQ (CTimer ctor/dtor, CScriptGameResourceObjectBase ctor, CScriptThing ctor/dtor/GetPos,
  CScriptGameResourceObjectScriptedThingBase ctor/dtor). pk.py: nothing (its table belongs to another row).
- Inferred / Bracket / Pick-any / Revisit: none. NAME_FIXES: none. LOCAL_OK: none.
