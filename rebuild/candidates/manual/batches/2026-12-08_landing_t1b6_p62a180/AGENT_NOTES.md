# Agent T1B6 notes (2026-12-08)

## Count
9 rows graded: 9 matched (strict headers + strict leaf, RELOCATION_MATCH + test PASS), 0 held.
- run p62a180 (land_scripted, `runs/p62a180/`): 0x00628F10 / F30 / F50 / F70 / F90 / FB0 respelt to FableWin `??1CCreatureAction_<Name>@@UAE@XZ` on the shared
  headers (compiler-generated destructors in Ego_r + FableWin type records). 0x00628F10 had a landed row after all (separable; FLAGS F6-2).
- batch b1: 0x0062A180 CWorld::EAControlledCreaturePlayerInteraction (new, /GS). LANDS AFTER p62a180.
- batch b2: 0x00EBF390 NScript::CV_ParanoidWhispersScript::WatchForAngryTraders (new, 1902 B). Independent.
- batch b3: 0x00DC0FF0 NScript::CQ_OakValeBanditRaidScript::WatchForLevelChanges (new, 1915 B). Independent; pk_all 5 NEQ = the landed
  cut-scene precedents' own set (FLAGS F6-4, RULINGS_NEEDED R6-1).
- Not attempted (context): the other 16 larger rows, smallest next: 0x00ED2BB0 CV_SingingStonesScript::WatchForCompleteTune (1984; surveyed:
  PlayList / RudePlayList compare loop, a 4-way switch appending "A".."D" to "TEXT_QST_060_NAME_", the CAM_Stones movie block twice with
  conversations 364/365/366, GetAllThingsWithScriptName("M_StonesSpawnEnemy") + CreateCreature("CREATURE_BALVERINE_01") loop,
  KillAllThingsInVector + EffectList erase, DeactivateQuestLater x2), then 0x00CFF110 (2180) and up.

## Landing order
p62a180 -> b1; b2 and b3 independent (any order).

## New header macros (add-only; hdrcheck2 default=same and =same for every existing macro; ppid 21 includers, 0 differ)
- engine/CCreatureAction_PlayerInteractionGreet.h: FABLE_RETAIL_CCREATUREACTION_PLAYERINTERACTIONGREET_CTOR
- engine/CCreatureAction_PlayerInteractionInsult.h: FABLE_RETAIL_CCREATUREACTION_PLAYERINTERACTIONINSULT_CTOR
- engine/CCreatureAction_PlayerInteractionThreaten.h: FABLE_RETAIL_CCREATUREACTION_PLAYERINTERACTIONTHREATEN_CTOR
- engine/CCreatureAction_PlayerInteractionBribe.h: FABLE_RETAIL_CCREATUREACTION_PLAYERINTERACTIONBRIBE_CTOR
- engine/CCreatureAction_PlayerInteractionFlirt.h: FABLE_RETAIL_CCREATUREACTION_PLAYERINTERACTIONFLIRT_CTOR
- engine/CCreatureAction_TavernGameMasterInteraction.h: FABLE_RETAIL_CCREATUREACTION_TAVERNGAMEMASTERINTERACTION_CTOR
Each (nested in _VIRTUAL_MODEL): the public `(CThingCreatureBase&, CThing*)` ctor declaration, PTarget typed CIntelligentPointer<CThing> (FLAGS F6-1),
forward declarations + CIntelligentPointer.h include above the pack pragma; the two _VIRTUAL_MODEL asserts pinned at their old lines.

## Recipes
- Generated-script shape (b2, b3; the landed siblings 0x00EBFD10 / 0x00DC08C0): `TRetVoid _Fail_Val;` first, every terminate check
  `return _Fail_Val.Return();`, the endless loop `for (; !false; Game->NewScriptFrame()) { if (IsActiveThreadTerminating()) return ...; }`.
  For 0x00EBF390 it is what puts VC7.1's per-site inline split where retail has it (plain `while (!IsActiveThreadTerminating())`: 2005 B;
  do-while(0) wrapping single exits moved the split but two wraps re-packed the temporaries' stack slots, frame 0x64).
- Inline wrapper bodies retail expands (CScriptThing GetPos / MsgIsHitBy* / IsDead, CTimer members): define them inline after the headers in
  the row (header comment's documented convention); pk_all then shows them EQ to retail's out-of-line copies.
- Type-record query (user-declared v compiler-generated): `METH='~Class' A=$A python3 -B $A/tools/ctorq.py Class` on the llvm-pdbutil dumps
  /tmp/claude-0/egod_pdb/{Ego_r,FableWin}.types.txt (symlinked in $A/pdbq).
- Implicit destructor row on a shared header: TU harness that destroys a local by name (landed 0x00628EE0 form), no local class -> strict clean.
- CWorld EA start `movsx eax,byte [ebp+4] ; push eax ; mov esi,ecx ; call GetPlayer ; push 2Fh`: write `CPlayer& view_player = *GetPlayer(...);
  if (view_player.HasMode(...)) return;` (0x0062B8E0 form); `if (GetPlayer(...)->HasMode(...))` or a pointer local schedules the push first.
- relsym's disassembly stops at the first jump-table label: check case blocks with `llvm-objdump -r`.
- Tools: $A/t2 (cmp.sh / grade.sh / relsym.py), $A/tools (T1B4's run kit retargeted: mkrun.sh, grade_run2.sh, gates.sh, ppcheck.sh, trkrun.sh,
  lcall.sh; mkhdr.py / mkrows.py for this run; guard.py = #if stack around a header symbol).

## Table changes
- p62a180: none (no line names the old spellings or the six targets).
- b1: 13 adds (witness 0x0062A180): six ctors, six `??1`, `?IsContextSensitiveOpinionExpressionAvailable@CTCInventory@@QBE_NXZ` -> 0x00581D8E. Nothing deleted or respelt.
- b2, b3: none (every callee already bound).
