# Agent T1B9 notes (2026-12-08)

## Count
5 rows graded: 3 matched (strict headers + strict leaf, RELOCATION_MATCH + test PASS), 2 held (0x00D767F0, 0x00D0FE80; HELD.tsv).
- b1: 0x00DD03D0 NScript::CQ_OrchardFarmRaidScript::ProcessGameRulesEvil (new, 2777 B). Independent. No header change, no inline device,
  no flags. One pick-any debt copy (~MovieBase 0x006E7B80, leaf-referenced, EXTRA_RULES 2026-11-24, T3_PROPOSED).
- b2: 0x00DD0F60 CQ_OrchardFarmRaidScript::ProcessGameRulesGood (new, 2905 B; b1's twin, EQ on the first draft, no NEQ copy: it drops
  b1's declared-only ~CCountedPointer<MovieBase>) + 0x00DFCC10 CQ_TraderConflictGoodScript::WatchForTradersFreed (new, 2541 B, EQ on the
  first draft). Independent. No header change, no device, no flags.
- held: 0x00D767F0 CQ_HangingTreeGoodScript::DoConversations (2884 B): size + call sequence EQ, c2 frame-slot order differs (HELD.tsv).
- held: 0x00D0FE80 CQ_BanditCampBossBattleScript::ProcessHostageCutscenes (2921 B): 2870, call sequence EQ but for the implicit movie dtor
  retail expands at the three cut-scene normal exits (HELD.tsv; no header gap found among the existing opt-ins).

## Recipes
- Tools: $A/t2 (T1B8's t2 retargeted) + try.sh (compile a variant, size + normalized call-sequence diff; cseq.py now maps the retail
  annotation names onto ours), clang precheck tolerates clang's false "does not specialize an instantiated member" on
  `template<> std::map<...>::~map();` (cl accepts; landed 0x00DCFA60 has the same line).
- Cut-scene script rows (this family): start from `for (;; Game->NewScriptFrame()) { if (IsActiveThreadTerminating()) return; ... }` (one
  check before the loop + one after NewScriptFrame in retail), the map ctor declared only (`template<> map<CCharString,STB>::map();`),
  FABLE_RETAIL_STLP_MAP_DTOR_DECL_ONLY + FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY when the leaf calls ~map 0x00CDBFB0 everywhere (no NEQ
  clear copy), FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA + FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY, CWideScreenMagicPauseEntities with
  FORCEINLINE_CTOR (its dtor is the PauseAll(false) on terminate exits inside a cut-scene). Then the generated FOR guard
  `if (false) {} else for (...)` on the loop whose sites retail keeps out of line, before any inline_depth device.
- The per-site ctor / dtor split followed the loop form: the natural `for (;;)` with checks before / at the foot left the outro's ctors
  called (2729); the generated head-check form expanded them as retail (2793); the FOR guard then made the whisper normal-exit
  ~MovieBase a call (2777 EQ).

- Twin rows: check whether the twin needs the same declared-only helpers; the larger Good body keeps the outro ctors out of line itself,
  and dropping the declared-only ~CCountedPointer<MovieBase> there made the ~MovieBase copy EQ (pkproof each variant that stays leaf-EQ).
- Survey without waiting on the landing marker: t2/view_nw.sh (objdump only); compiles and grades still wait (t2/env.sh).

- BanditCampBoss cut-scene blocks (0x00D0FE80 survey): retail expands ScriptedThingBase::operator= (CBaseObject::operator= + the
  CCountedPointer<STB>::operator= COMDAT 0x008AB1E0): FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_FORCEINLINE_ASSIGN +
  FABLE_RETAIL_CCOUNTEDPOINTER_ASSIGN_DECL_ONLY; the movie ctor through MOVIEBASE_FORCEINLINE_CTOR (as CBanditKing::Main 0x00D0A830).

## New header macros
None.

## Landing order
b1, b2 independent. reloc_bindings: 0 lines added / deleted / respelt.

## Not attempted (context)
In brief order: 0x00E83D50 (surveyed: CTimer inline pair, out-of-line CScriptThing ctor 0x006E7B40 / operator= 0x008AB980, GetPos null
default 0x0143E8E0; start from the landed same-TU CFisticuffsClubRing::Main 0x00E82950 / CFisticuffsMember::Main 0x00E84B80),
0x00E8D2D0, 0x00E4E800, 0x00D109F0, 0x00E06440, 0x00D27D20; 0x00F1CCE0 (8068 B), 0x00CE1C90 (8414 B), 0x00D45DD0 (14610 B) not started
(size). 0x00DFCC10 was taken out of brief order (after 0x00DD0F60, while a landing ran) and matched in b2.
The seven T1B3-held rows stay held (records in pending/2026-12-08_t1b3_held); not touched.
