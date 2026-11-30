# Correction (coordinator, 2026-11-30, after NF542)

This hand-back proposes `?SwapInPlayerToMainPlayer@CPlayerManager@@QAEXJ@Z` for 0x00449CB0 (D2). That spelling is wrong and never landed:
the unit was pulled under NF539-1. NF542 showed 0x00449CB0 is `?UpgradePlayerToMainPlayer@CPlayerManager@@QAEXJ@Z`: CTCCoopSpirit::SwapToHero
calls UpgradePlayerToMainPlayer in Ego_r.exe and FableWin.exe at the point where retail 0x0066FF20 calls 0x00449CB0, and the body calls
Kill and GetPControlledCreature twice, as Ego_r's Upgrade does (NF542-2; `pending/2026-11-30_nf542_handback/batches/I3/evidence/call_targets.txt`).
The files here are kept as handed back.
