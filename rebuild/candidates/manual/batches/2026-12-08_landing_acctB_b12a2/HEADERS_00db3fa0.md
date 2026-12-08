# 00db3fa0 overlay (test only; the row source compiles on stock headers)
- FABLE_RETAIL_CQ_NEWOAKVALEINTROSCRIPT_BOOKTRADER_TEST_DECLS (engine/CQ_NewOakValeIntroScript.h, test only): the CNOVI_BookTrader
  constructor (parent, data, me) that the landed Alloc 0x00DB3E30 expands (rebuild/src/compiled/00/db/...CNOVIBookTrader_Alloc_00db3e30.cpp:
  base and ParentClass in the init list, PMasterData assigned in the body; Ego_r 32-byte layout) and the implicit virtual destructor
  (scalar deleting 0x00DB3EE0). Same pattern as FABLE_RETAIL_END_GAME_BATTLE_MINION_TEST_DECLS (landed with 0x00D2D1A0). Additive; the
  default branch is token-identical.
