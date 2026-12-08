# B12A run-13 landing, 2026-12-08 (Account B): 0x00D24A40 CBowerstoneIntroGuardToPosh::Main

NScript::CQ_BowerstoneTownLifeIntroScript::CBowerstoneIntroGuardToPosh::Main is RELOCATION_MATCH + test PASS under strict headers, no WARN, 9 grades.
The mutant test fails. Both landed includers of the changed header (0x00D23DC0, 0x00D253B0) regrade RELOCATION_MATCH PASS.

- The row was rewritten from FableWin's locals (sehMe / faceMe and the three S_BLOCK32 scopes), with a plain `for`, on shared headers.
- `/d2inlS15` reproduces the always-inline split of the movie destructor (sites 0x00D24EF9 / 0x00D250E9 / 0x00D25359 / 0x00D252DD). A trace shows
  S12-S14 fail, so S15 is the smallest working value; landed 0x00D18DF0 uses the same value. Per-row flag, preference 1 of the owner's
  2026-11-08 inline controls; the source has an `// Inline-budget:` line.
- The tree-clear and IsAlive pick-any copies were fixed with STLP_MAP_DTOR_DECL_ONLY / STLP_TREE_DTOR_DECL_ONLY and the header's IsAlive
  spelling.

Header (touches A-area script header, add-only): engine/CQ_BowerstoneTownLifeIntroScript.h FABLE_RETAIL_CQ_BOWERSTONETOWNLIFEINTROSCRIPT_GUARDTOPOSH.
- It is the nested class CBowerstoneIntroGuardToPosh : CEntityScriptBase (FableWin LF_CLASS 0x11E5D):
  - Alloc 0x00D24330, GetParentScript 0x00D243D0, Init 0x00D243E0, Main 0x00D24A40;
  - ParentClass& at +0x14 and PMasterData at +0x18; size 0x1C.
- The landed GuardToPosh Alloc / Init / GetParentScript rows still use local models. They could move onto this opt-in later.

Pick-any: 7 EQ / 2 NEQ. Neither NEQ copy is leaf-referenced (only .debug$F refers), and the lander compared both at object level (bytes,
relocations, selection 2):
- ??4CScriptGameResourceObjectScriptedThingBase is equal to landed 0x00D29880's copy;
- ??1CScriptGameResourceObjectMovieBase is equal to landed 0x00D62480's copy.
Both are booked on their T3 lines (nf340 0x008ABD10 / 0x006E7B80) and carry a `// Pick-any:` line in the source. No NAME_FIXES.
