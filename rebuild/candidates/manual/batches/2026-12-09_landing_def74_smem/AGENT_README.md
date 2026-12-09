# run smem (agent DEF74, 2026-12-09): two made-up globals onto PDB static members through their shared headers (CTCAIScratchpad::CountBetMoneyDown, CTextureManager::ReuseBusyTextures)

HAND_TABLE_CHANGES: 0 lines. No header change. Tests unchanged (self-contained models that do not include the row), not shipped. No catalog or descriptive change; relabel.tsv empty. SELF_SYMBOLS: 0 lines. 2 tracker moves. T3_PULL: 0 lines. Base wt_T1B2 at af5aa756af.
Rows (3; rowchk + bchk 2026-12-09: UNMATCHED 0, B pools 0, acctB rows.txt 0, no B claim / B batch, T3 and claims as listed in evidence/ROWCHK.txt): 0088fba0 0088fbb0 00a69830.

| row | self (old = new) | change |
|---|---|---|
| 0x0088FBA0 | `?SetCountBetMoneyDown@CGameScriptInterface@@UAEX_N@Z` | data respell (queue land1011aq line 7433): the row-local `g_countBetMoneyDown` at 0x013BAE24 becomes the PDB static member `CTCAIScratchpad::CountBetMoneyDown` (?CountBetMoneyDown@CTCAIScratchpad@@2_NA |
| 0x0088FBB0 | `?GetCountBetMoneyDown@CGameScriptInterface@@UAE_NXZ` | data respell (queue land1011aq line 7433): the row-local `g_countBetMoneyDown` at 0x013BAE24 becomes the PDB static member `CTCAIScratchpad::CountBetMoneyDown` (?CountBetMoneyDown@CTCAIScratchpad@@2_NA |
| 0x00A69830 | `?Allocate@CPreallocTexturePool@@QAEPAVCManagedTextureData@@XZ` | data respell (queue line 11524): the row-local `g_bStealPendingTextures` at 0x013D28E8 becomes the PDB private static `CTextureManager::ReuseBusyTextures` (?ReuseBusyTextures@CTextureManager@@0_NA |

## What
Two made-up globals become the PDB static members, each through the shared header that already declares it (existing opt-ins, no header change, no new macro):
- 0x013BAE24 `g_countBetMoneyDown` (declared `unsigned char` in 0x0088FBA0 and `bool` in 0x0088FBB0: two mangled spellings) -> `CTCAIScratchpad::CountBetMoneyDown` (public static bool) from engine/CTCAIScratchpad.h under FABLE_RETAIL_CTCAISCRATCHPAD_BETTING. The setter now stores the bool parameter directly (the `(unsigned char)` cast is gone); same bytes.
- 0x013D28E8 `g_bStealPendingTextures` -> the private static `CTextureManager::ReuseBusyTextures`, read in 0x00A69830 through `CTextureManager::GetReuseBusyTextures()` of engine/CTextureManager.h under FABLE_RETAIL_CTEXTUREMANAGER_REUSEBUSY (CPreallocTexturePool is not a CTextureManager member, so it cannot name the private static directly).

## Evidence / inference
- Names: evidence/PDB_names.txt. `?CountBetMoneyDown@CTCAIScratchpad@@2_NA` and `?ReuseBusyTextures@CTextureManager@@0_NA`: S_PUB32 in Ego_r.pdb and FableWin.pdb, in the Ego_d carved set. Already bound by 0x007E5570 and 0x00B53F60.
- ONE PDB: the accessor `?GetReuseBusyTextures@CTextureManager@@SI_NXZ` is in FableWin.pdb only (the header says so). It is an inline here (a gained pick-any copy without a retail address), not a table line.
- Inferred: that retail's CPreallocTexturePool::Allocate reads the flag through that accessor (a friend declaration or a direct access would give the same bytes; the accessor is the only PDB-evidenced route).

## Not done / inherited
- The two CGameScriptInterface rows now pull the CTCBase / CThing class models (seven class-model macros + engine/ETCInterfaceType.h) only to reach one static; the bytes and the strict verdicts are HEAD's.
- 0x00A69830 keeps its row-local CPreallocTexturePool / CManagedTextureData models (HEAD's; the header comment says no shared pool header exists in this configuration).

## Table (TABLE_CHANGES, 3 lines: 3 deletes, 0 adds)
- delete `?g_countBetMoneyDown@@3EA` -> 013bae24 (witness 0088fba0)
- delete `?g_countBetMoneyDown@@3_NA` -> 013bae24 (witness 0088fbb0)
- delete `?g_bStealPendingTextures@@3_NA` -> 013d28e8 (witness 00a69830)
- Census before the deletes: evidence/CENSUS_only_binder.txt (grep of each old identifier over rebuild/src + rebuild/include, worktree and main, code positions): every code user is a row of this run unless the fragment above says otherwise.

## Queue lines (evidence/QUEUE_STATUS_diff.txt, main tracker before v after)
- 7433 | land1011aq | 013bae24 | ?CountBetMoneyDown@CTCAIScratchpad@@2_NA | partial -> closed
- 11524 | land1119h3c2831 | 013d28e8 | ?ReuseBusyTextures@CTextureManager@@0_NA | partial -> closed

## Gates (evidence/)
- Non-strict: RELOCATION_MATCH PASS head 3, new 3, after 3 of 3 rows. Strict: head 2, new 2; verdict lines identical at head and new (R-NFB11-3: strict exactly as at HEAD).
- relsym: head `relsym: 3 objects, 0 problems, 0 vftables unbound at the retail address`; new `relsym: 3 objects, 0 problems, 0 vftables unbound at the retail address`; after `relsym: 3 objects, 0 problems, 0 vftables unbound at the retail address`.
- pk (main tables + run): 0 distinct NEQ. postsim holds: 0.
- purity: ## crawl/purity.py classify, HEAD (orig/) / new (rows/): 0088fba0 genuine/genuine 0088fbb0 genuine/genuine 00a69830 genuine/genuine
- passchk: passchk: 0 bad; ppcheck: 3 same / 0 DIFF; vtgate2 / vtmi: all OK.
- land_check pre: PASS pre: /tmp/claude-0/-home-user-FableDecomp/40effb6c-294b; rest: PASS (after the claim check).
- witness: {'table_lines': 2, 'reproduced': 2, 'reproduced_leaf': 2}; missing pairs: 0.
- Tracker (main, fresh before): 013bae24 split_fixable -> agree_pdb; 013d28e8 split_fixable -> agree_pdb.
