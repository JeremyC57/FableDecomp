# Agent T1B12 notes (2026-12-08)

## Count
6 rows graded: 3 matched (b1, b2, b3), 3 held retries (0x00D27D20, 0x00D767F0, 0x00E8D2D0: frame-slot residue unchanged);
0x00D109F0 / 0x00D0FE80 not attempted (context). HELD.tsv.
- b1: 0x00F1CCE0 NScript::CQ_ArenaScript::CrowdChecker (new, 8068 B). RELOCATION_MATCH + test PASS, strict headers + strict leaf.
- b2: 0x00CE1C90 NScript::CHeroBoastsScript::ControlNewBoast (new, 8414 B). RELOCATION_MATCH + test PASS; one TABLE_CHANGES add (vftable).
- b3: 0x00D45DD0 NScript::CQ_GuildTrainingScript::RunTutorials (new, 14610 B). RELOCATION_MATCH + test PASS; header opt-in
  FABLE_RETAIL_CQ_GUILDTRAININGSCRIPT_RUNTUTORIALS (add-only); one booked pick-any debt (ReleaseData 0x007E70E0).

## Recipes / probes (0x00F1CCE0)
- Draft sources: $A/src/f1cce0/ (head.inc + body.inc template; vv_*.cpp variants). Tools: $A/t2 = T1B11's t2 retargeted, plus
  rsum.py / cmap.py / tesite.py (per terminate-check return-path token chains, ours v retail: V vector dtor call, v inline element dtor,
  f free, T ~CTimer call, D inline DeregisterTimer, S ~CScriptThing call; shows the per-site inline split at a glance).
- Logged shapes: endless loop as plain `for (;; NewScriptFrame())` 7636 (jump pair at the loop head); generated FOR guard on it 7704 (the
  shout delay as `rand() % R + D`: 7688 -> `D + rand() % R` gives retail's two pDSTGame loads round rand); + threshold-loop guard 7684;
  + threshold and audience guards EQ; all four guards EQ (the row). A plain inline CTimer::operator= calls the COMDAT (8052 on the final
  text): FABLE_FORCEINLINE as the landed 0x00E83D50.
- Retail's switch case bodies follow source order through the jump table (the title chant cases are alphabetical NAME_01..NAME_20).

## New header macros
- engine/CQ_GuildTrainingScript.h: FABLE_RETAIL_CQ_GUILDTRAININGSCRIPT_RUNTUTORIALS (b3; declarations of RunSaveXPCutscene / RunSaveXPCutscene2 /
  RunCeremonyCutscene, both PDB sets).

## Recipes (0x00CE1C90)
- Spawn-with-argument: `AddSpawnedFunction(new CSpawnedFunc1<T, P1>("Name", 0, this, &T::Name, arg), CCharString(""))`. The explicit
  CCharString("") temporary is built after the new-expression (retail order); the implicit "" conversion builds it first (7529 v 8414).
- FABLE_RETAIL_CSPAWNEDFUNCBASE_DTOR_DECL_ONLY removes the NEQ ~CSpawnedFuncBase copy a TU emitting a CSpawnedFunc vtable gets.

## Recipes (0x00D45DD0)
- t2/pseudo.py g.txt: condensed statement stream (strings, vcalls, branches, labels; CCharString ctor/dtor dropped) -- 4248 lines -> 913.
- CScriptThing slot names matter: G6 / G10 / G70 / G75 on a returned thing are GetPos / GetAngleXY / SetToKillOnLevelUnload / IsAlive (the
  annotator labels them with the interface's slot names).
- Frame order followed use: OpenDoor on the right thing (bookcase) also fixed the bookcase / exit slot swap.
- Quest waits: `IsQuestActive(...) != false` gives retail's `test al,al; setne bl`.

## Frame-slot residue probes (retries)
- TRetVoid _Fail_Val + `return _Fail_Val.Return()` changes neither bytes nor the frame in 0x00D27D20, 0x00D767F0 or 0x00E8D2D0.
- Local names do not move VC7.1 frame slots (0x00D27D20 renames). Use weights do (b3: the right OpenDoor argument fixed a slot swap).
- `x.IsDead()` (inline `!IsAlive()`) reproduces the virtual IsAlive call the T1B11 draft got with reinterpret_cast (same bytes).
