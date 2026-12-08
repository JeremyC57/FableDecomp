# RUN 4 (B12B, 2026-12-08) -- open, best DIFFER(1372v1438) hunks=64 (v/r5.cpp), 3 grades (count_grades)

- Rebase: the run-3 draft no longer compiled. v/r3.cpp rewrites the prelude onto today's shared headers and existing opt-ins
  (CDEFINITIONMANAGER_GETDEF_GLOBAL_INLINE, CWORLD_PEEKDEFINITIONMANAGER, CVECTORMAP_INSERT*, STLP_MAP, STLP_DISTANCE_INPUT_NOINLINE, ...)
  plus 4 add-only overlays (hdr/README.md). The body is the run-3 FableWin form (SUCCESS_ASSERT GetDef statements, ASSERT Find!=end dead arm).
- Grades (ATTEMPTS.log): r3 DIFFER(1162v1438) h95, CCharString::GetCRC called out of line; r4 DIFFER(1399v1438) h88 = + CCHARSTRING_GETCRC_INLINE + CCRC_CALC_BODY;
  r5 DIFFER(1372v1438) h64 = + CCHARSTRING_GETCRC_INLINE + CCRC_BANK_STATEMENTS_PASS27 -> best).
- Residue (r5 v retail):
  1. Frame 0x38 v 0x3c (retail has one more 4-byte slot).
  2. Call order matches retail except the ENEMY loop's set erase: retail = _M_upper_bound 0x004B9D50 | CBasicString<char>::operator<
     0x00429950 (out of line) | erase 0x004B9C10; ours = _M_upper_bound | _M_lower_bound | erase. The ALLIED loop matches
     (upper, lower, erase, insert_unique). So retail's equal_range in the enemy loop has its lower-bound walk expanded with an out-of-line
     operator<, while the allied copy calls _M_lower_bound. That points at the inline budget (second inline of SetAs...), not the header form.
  3. The remaining hunks were not analysed.
- Next levers (advisor order): (a) the fw.txt for-scope pattern (`xor; je; jmp` -> `if (false) {} else for`); (b) the size of the assert dead arms
  (they count against the inline budget); (c) a visible lower_bound body only for the enemy-loop instance (check whether stlport/fable_map.h
  has a visible _M_lower_bound opt-in that leaves _M_upper_bound out of line); /d2inl only after plain C++.
- NAME_FIXES: 0x006B9D90 is bound as the CGameDefinitionManager/reference spelling, but FableWin gives
  ??$GetDef@VCFactionDef@@@CDefinitionManager@@QBE_NJPAV?$CDefPointer@$$CBVCFactionDef@@@@@Z (line added).

# 0x006B97E0 CFactionManager::CFactionManager(const CWorld&) -- open (B12B run 3), 0 grades this run (draft SRC_FAILs on today's headers)

Name: ??0CFactionManager@@QAE@ABVCWorld@@@Z -- FableWin.pdb (0x02442B40) and the recorded draft's Leaf; the catalog / manifest label
`CWorld_InitFactions` (forge-autoname) is a made-up name. One PDB set (FableWin) -> used as proven; NAME_FIXES.tsv line written.

## FableWin map (new; FableWin 0x02442B40..0x02443972, fw.txt; strings decoded)
- Each GetDef is wrapped in a SUCCESS_ASSERT: debug text "Failed success assert on " + "definition_manager.GetDef(global_index,
  &pfaction_def)" (both loops). In release the call stays (statement form, as the draft has it).
- Second loop: ASSERT(Factions.Find(name.GetCRC())!=Factions.end()) (FableWin 0x024431E7..0x02443342) before the faction lookup;
  release form = the FABLE_RETAIL_ASSERT dead arm (fable_assert.h) -> v/a1.cpp. Dead-arm IL counts against the caller-size inline
  budget (fable_assert.h notes), which is exactly the residue family here (retail: first-loop GetDef out of line, Insert expanded).
- Allied / enemy loops: `else` arms with debug error messages "There is no faction called \"" + name + "\", and the \"" + ... +
  "\" faction claims it's allied with it." / "... an enemy of it." -> release: dead arms after the `if (it != end)` tests.
## State
- v/b0.cpp (recorded draft) and v/a1.cpp no longer compile: CGameDefinitionManager.h static assert (line 115) under the draft's
  defines, CBasicString<char>::operator< / Compare specialisations and CDefinitionManager::GetDef template re-definitions clash with
  today's fable_string.h / CDefinitionManager.h. Needs a header-faithful rewrite (shared headers, existing opt-ins) before any grade.
