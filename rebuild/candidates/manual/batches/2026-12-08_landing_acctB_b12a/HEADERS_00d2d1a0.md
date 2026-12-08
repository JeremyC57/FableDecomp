# 00d2d1a0 overlay (park50 research patches, re-applied to today's headers; all additive)
- FABLE_RETAIL_BATTLE_MINION_MEMBERS (row): CIsThingAlive.h (FABLE_FORCEINLINE ctor under inline_depth(1), dtor under inline_depth(0)),
  CScriptThing.h (inline copy ctor), CScriptGameResourceObjectBase.h / CScriptGameResourceObjectScriptedThingBase.h (FABLE_FORCEINLINE
  default ctors), CSpawnedFunc1.h (ctor specialization for <CQ_EndGameFocalSitesScript,CScriptThing> under inline_depth(1): Par1 copied
  through the out-of-line CScriptThing copy ctor 0x004ABE90 as retail calls it). Each block measured necessary today: dropping
  CSpawnedFunc1's -> DIFFER(687v620); CScriptThing's -> DIFFER(595v620); the two base ctors -> DIFFER(604v620).
- FABLE_RETAIL_END_GAME_BATTLE_MINION_PASS29 (row): CQ_EndGameFocalSitesScript.h declares FadeCreatureUp(CScriptThing) and the
  CBattleMinion class (Ego_r/FableWin: Alloc, GetParentScript, Main private, Init, OnPredicateFail; ParentClass&, PMasterData).
  park50 hunks 2/3 (assert pins) are already at HEAD.
- FABLE_RETAIL_END_GAME_BATTLE_MINION_TEST_DECLS (test only): quest ctor (CScriptDataBase*, CGameScriptInterfaceBase&) (park50
  test-declarations.patch, Ego_r/FableWin), the entity ctor the landed Alloc 0x00D2C340 expands, virtual ~CBattleMinion.
pin_asserts: 0 pinned on all six.
