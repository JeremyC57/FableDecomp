# Landing nfb8 (2026-12-08): account B's name requests on A rows (acctB_b12a7 / b12b8 / b12b9)

Agent NFB8 (brief `pending/2026-12-06_alloc_factories/BRIEF_NFB8.md`), coordinator account A. 7 A rows landed in three runs, none held; tracker
exactly the 4 expected moves (agree_pdb 34,191). No account-B row is touched; two B addresses move only by status (0x0048E0A2, 0x00645853).

- `_villagetime`: 0x006BB2F0 `?SetAsUsingVillageTime@CGameTimeManager@@QAEX_N@Z` (Ego_r + FableWin; was the stand-in `?M@C006bb2f0@@QAEXH@Z`
  over a CXMVPlaybackInfo label). B's binding from 0x00500540 is kept. The agent's new behaviour test replaces HEAD's empty stub; the coordinator
  changed only its pass line to the catalog PassPattern `OK_006bb2f0`.
- `_drawbox`: 0x00643EB2 (ported onto the shared headers; now strict RELOCATION_MATCH) and the second caller 0x005EC990 call B's
  `?DrawBox@CSubtitleRenderer@@SIX...` spelling; the made-up free `?DrawBox@@YIX...CRetailHandleVector...` binding is deleted.
- `_statbar`: 0x00645CE9, 0x00646A46, 0x007E5680, 0x005EA400 onto engine/NPlayerGui_CStatBar.h, no local CStatBar. 0x00646A46's self is
  `?DrawStatBoxWithText@CStatBar@NPlayerGui@@SIX...`; B's 0x00645853 is bound as the protected static `KIX` DrawStatBox. New add-only opt-in
  **FABLE_RETAIL_NPLAYERGUI_CSTATBAR_STATIC_DRAW** (both static declarations; logs/ppid.txt: 24 includers, 0 differ). B's 0x00645853 uses the
  same macro. T3 nf311 (0x00646A46, line 1008: the CHandleVector stand-in in 0x007E5680) is pulled: this run is that port. One derived
  witness add applied (logs/HAND_TABLE_CHANGES_applied.tsv; equals 0x00646A46's self).
- Open (AGENT_DEBT.tsv, AGENT_HEADER_REQUESTS.tsv): the local `g_pGameUI` view in 0x00645CE9 / 0x00646A46 (an inline CPlayerGui::PeekFontBank
  would retire it), 0x007E5680's local def chain (T3 nf306 0x007E5820 stays), 0x005EA400's local CTCTavernGame.
