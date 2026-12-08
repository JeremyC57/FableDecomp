# B12A run-6 landing, 2026-12-08 (Account B): 0x00EE4DD0 NScript::CV_TourGuideScript::CTourGuideFollower::Main

RELOCATION_MATCH + test PASS (strict headers, no WARN / RELOC lines), 3 grades; pick-any 8 EQ / 0 NEQ.
Header: engine/CV_TourGuideScript.h (A-area script header, add-only) gains `FABLE_RETAIL_CV_TOURGUIDESCRIPT_FOLLOWER`: the follower entity
script class from Ego_r.pdb (32 bytes; ParentClass +0x14, PMasterData +0x18, FollowerSpokenToHeroThisWaypoint +0x1c; Alloc 0x00EE4CF0,
GetParentScript 0x00EE4D90, private Init 0x00EE4DA0 / Main 0x00EE4DD0) with a size assert, and an opt-in include of
engine/CEntityScriptBase.h. pin_asserts pinned the three existing asserts (FABLE_STATIC_ASSERT_AT), so the other includers' objects are
unchanged: 0x00EE42A0 Init and 0x00EE57B0 CTourGuideGuide::Main regraded RELOCATION_MATCH PASS strict after the change.
What matched: the loop spelled `for (; true; Game->NewScriptFrame())`, the form of sibling 0x00EE57B0, gives each exit its own ~CTimer
cleanup path as retail has; a plain `for(;;) { ...; NewScriptFrame(); }` shares one (DIFFER(1925v1946)).
