# Landing t1b6 (2026-12-08): run p62a180 (the CCreatureAction_* dtor unit) and batch b2 (0x00EBF390)

Agent T1B6 (brief `pending/2026-12-06_alloc_factories/BRIEF_T1B6.md`), coordinator account A. 9 rows matched; 7 landed here, 2 held
(`pending/2026-12-08_t1b6_held`).

- **p62a180 (6 rows):** 0x00628F10..0x00628FB0 respelt to the FableWin dtors `??1CCreatureAction_{PlayerInteractionGreet,Insult,Threaten,
  Bribe,Flirt,TavernGameMasterInteraction}@@UAE@XZ` (one PDB, noted; Ego_r and FableWin both mark them compiler-generated, so only the ctor is
  declared). 0x00628F10 already had a landed row under the made-up `?DestVal_Music_A@@YIXPAUM@@PAX@Z` (AGENT_FLAGS F6-2); it is ported with the
  others. Six add-only opt-ins `FABLE_RETAIL_CCREATUREACTION_<NAME>_CTOR` (ctor + PTarget typed CIntelligentPointer<CThing>, same offset;
  the two static asserts keep their names through FABLE_STATIC_ASSERT_AT). logs/ppid.txt: 21 includers, 0 differ. Tracker exactly the 6
  expected moves (agree_pdb 34,197); pk_all 0 NEQ. Ruling R-T1B5-1 (pending/2026-12-08_t1b5_held) granted these headers to account A.
- **b2:** 0x00EBF390 NScript::CV_ParanoidWhispersScript::WatchForAngryTraders (1902 B), in the generated-script form of sibling 0x00EBFD10;
  RELOCATION_MATCH + test PASS strict; pk_all 9 EQ / 0 NEQ; no header; no tracker move.
