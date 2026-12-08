# T1B9 held rows (2026-12-08): 0x00D767F0 and 0x00D0FE80 (neither matched)

Agent T1B9 (brief `pending/2026-12-06_alloc_factories/BRIEF_T1B9.md`) drafted both rows; neither reached RELOCATION_MATCH. HELD.tsv has each
row's diagnosis; the drafts are in `d767f0/` and `d0fe80/` (vN.cpp, highest = latest). Its landed batches are `batches/2026-12-08_landing_t1b9_{b1,b2}`.
- **0x00D767F0 CQ_HangingTreeGoodScript::DoConversations:** same size and call sequence as retail. Only the frame-slot order differs: retail puts
  talkingPoint at esp+0x1c and the CCharString temps at 0x28. 16 source shapes tried.
- **0x00D0FE80 CQ_BanditCampBossBattleScript::ProcessHostageCutscenes:** best 2870 v 2921. Retail expands the movie ctor and dtor in its
  cut-scene blocks. MOVIEBASE_FORCEINLINE_CTOR leaves the dtor a call at three exits; MOVIEBASE_FORCEINLINE adds a vtable reset (2950).
  Next to try: the generated FOR form (GOTCHAS, T1B8) round the cut-scene blocks. SCRIPTEDTHINGBASE_FORCEINLINE_ASSIGN +
  CCOUNTEDPOINTER_ASSIGN_DECL_ONLY reproduce retail's assignment expansion here (AGENT_NOTES.md in the b1 record).
