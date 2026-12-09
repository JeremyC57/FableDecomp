# Landing def74_smem (2026-12-09, account A, agent DEF74)

Three rows, selves unchanged, bytes unchanged: 0x0088FBA0 `CGameScriptInterface::SetCountBetMoneyDown`, 0x0088FBB0 `GetCountBetMoneyDown`,
0x00A69830 `CPreallocTexturePool::Allocate`. Two made-up globals move onto their two-PDB static-member names:
- 0x013BAE24 `g_countBetMoneyDown` (two spellings) -> `?CountBetMoneyDown@CTCAIScratchpad@@2_NA`, from engine/CTCAIScratchpad.h under the
  existing FABLE_RETAIL_CTCAISCRATCHPAD_BETTING. Queue line 7433 closes.
- 0x013D28E8 `g_bStealPendingTextures` -> `?ReuseBusyTextures@CTextureManager@@0_NA`, read through `CTextureManager::GetReuseBusyTextures()`
  of engine/CTextureManager.h under the existing FABLE_RETAIL_CTEXTUREMANAGER_REUSEBUSY. Queue line 11524 closes.
- Table: 3 deletes, 0 adds (the new spellings are already bound by 0x007E5570 and by B's 0x00B53F60; neither row is changed).
- Tracker: 013bae24, 013d28e8 split_fixable -> agree_pdb. No header change.
- One-PDB note: the accessor `?GetReuseBusyTextures@CTextureManager@@SI_NXZ` is in FableWin.pdb only (an existing header inline, not a table
  line). That retail's Allocate reads the flag through it is inferred; direct access gives the same bytes.
