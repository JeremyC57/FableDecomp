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
