# Agent T1B5 notes (2026-12-08)

## Count
3 rows worked: 2 matched (RELOCATION_MATCH + test PASS, strict headers + strict leaf), 1 held.
- b1: 0x00D32630 CQ_EndGameBossBattleScript::JackOfBladesPhaseWatcher (T1B4's b3, now with all four 2026-11-24 conditions shown; supersedes
  pending/2026-12-08_t1b4_b3_held). Independent.
- b2: 0x00EC29F0 CV_RandomPopulationSimScript::HighDetailPopulationSim (1849 B). Independent.
- held: 0x0062A180 CWorld::EAControlledCreaturePlayerInteraction (HELD.tsv; HEADER_REQUESTS.tsv, NAME_FIXES.tsv, RULINGS_NEEDED R-T1B5-1).
- Not attempted (context): 18 of the 20 larger rows (three of them surveyed only): 0x00EBF390 WatchForAngryTraders (needs CScriptThing inline
  forwarding wrappers MsgIsHitBy 21 / MsgIsHitBySpecialAbilityFrom 41 / MsgIsHitByAnySpecialAbilityFrom 42 null-checked through the
  impl pointer, a found-flag chain with conditional CCharString temporaries (ebx bit flags), CTimer dtor expanded at some exits and called
  at others, ~CScriptThing expanded at the normal end); 0x00DC0FF0 and 0x00ED2BB0 (cut-scene maps and movie objects).

## New header macros (add-only, hdrcheck2 =same for every existing macro)
- engine/NScript_CV_RandomPopulationSimScript.h: FABLE_RETAIL_RANDOMPOPULATIONSIMSCRIPT_HIGHDETAIL (b2): HighDetailPopulationSim,
  ChooseRandomVillagerFromDefs, ChooseRandomGuardFromDefs declarations.
- b1 touches no header.

## Recipes / findings
- Tools: $A/t2 (T1B4's cmp.sh / grade.sh / relsym.py, retargeted to T1B5 and $S/t1b5_rows.tsv); $A/tools/ann.py (annotated retail disasm:
  strings, callee names, vcall slots), survey.sh, nd.sh (normalised diff, relocated immediates masked), sym.py (address -> self /
  reloc_bindings / catalog), comdatsel.py (COMDAT selection + length per symbol).
- Pick-any copies emitted through an EQ out-of-line template copy: take the owner row's per-TU opt-in (0x00D32630: ReleaseData<STB> via
  FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA, as owner 0x007E70E0). A cast-map row that calls _M_erase 0x00CD344A out of line takes
  FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY (no _M_erase / ~pair copies).
- CTimer in a script loop: a visible `__declspec(noinline) inline` ~CTimer lets VC7.1 keep TimerIndex in a register and home the timer
  where retail does, while still calling 0x00CD4470 (COMDAT EQ). Declared-only scrambles the frame (GOTCHAS 2026-11-24).
- Script rows that use vector<CScriptThing> and call ~vector at every exit: FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE.
- 0x0062A180's six action classes are global (PDB ??0CCreatureAction_PlayerInteractionGreet@@QAE@AAVCThingCreatureBase@@PAVCThing@@@Z etc.);
  dtor mapping comes from the ctor/dtor pairing in the leaf, not from the ??_G slots (those expand the dtor).

## Table changes
- b1: none. b2: 4 adds (GetCurrentPopulationLevel 0x00EC3270, ChooseRandomVillagerFromDefs 0x00EC3130, ChooseRandomGuardFromDefs 0x00EC3230,
  ChooseRandomBanditFromDefs 0x00EC32F0; witness 0x00EC29F0). Nothing deleted or respelt.
