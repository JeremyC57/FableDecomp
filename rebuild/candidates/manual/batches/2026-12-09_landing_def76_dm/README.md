# Landing def76_dm (2026-12-09, account A, agent DEF76)

Four rows, selves unchanged, bytes unchanged (0x00BEA110, 0x00B2CB40, 0x00B5A160, 0x00B99D90): three made-up spellings at 0x01436E1C become
`?GPDisplayManager@NEngineInternal@@3PAVCDisplayManager@@A` (Ego_r + FableWin + Ego_d set; already bound, witness 0x00B24690).
- Table: 3 deletes, 0 adds. No tracker move and no queue line closes: the address stays split because the mis-identified stand-in row
  0x00B86A10 still binds `?g_buyHost_b86a10@@3PAUCBuyHost@@A` (RN76-1, not touched here); queue line 8889 stays partial.
- 0x00B5A160 keeps its row-local view, reached by reinterpret_cast at the one use (debt: the header port fails the clang gate in that row).
- engine/CDisplayManager.h's global-scope `GPDisplayManager` is a different global (0x013B8390); the rows use the NEngineInternal-qualified
  declaration (checked in each object).
- 0x00B5AF80 is not a binder (dead extern). Compile census: 215 sources at HEAD.
- Inherited from HEAD: relsym 2 problems; vtgate BAD on 0x00B2CB40 / 0x00B99D90; purity retail_asm on 0x00BEA110.
