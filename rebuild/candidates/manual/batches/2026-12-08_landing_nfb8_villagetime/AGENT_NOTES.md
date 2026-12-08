# Agent NFB8 (2026-12-08): account B's acctB_b12a7 / b12b8 / b12b9 name requests (FABLE_ROOT wt_T1B2 at d9fff178fc, read-only)

## Count (running)
| run | rows | B row served | table lines | moves |
|---|---|---|---|---|
| villagetime | 006bb2f0 (self `?M@C006bb2f0@@QAEXH@Z` -> `?SetAsUsingVillageTime@CGameTimeManager@@QAEX_N@Z`, Ego_r + FableWin; relabel) | B's landed 0x00500540 (its RELOC_NAME on 0x006BB2F0) | none | 006bb2f0 split_fixable -> agree_pdb |
| drawbox | 00643eb2 (ported onto the shared headers; strict now PASS), 005ec990 (second binder found by the census; callee respelt) | B's 0x0048E0A2 (held READY) | 1 delete (`?DrawBox@@YIX...CRetailHandleVector...`) | 0048e0a2 split_fixable -> agree_pdb (B's address, status only) |
| statbar | 00645ce9 (full port onto NPlayerGui_CStatBar.h; strict now PASS), 00646a46 (self inserted; port; strict now PASS), 007e5680 + 005ea400 (callee respelt; 005ea400 found by the census) | B's 0x00645853 `?DrawStatBox@CStatBar@NPlayerGui@@KIX...` | 1 self insert; 3 deletes + 1 add | 00645853 split_unknown -> agree_pdb (B's, status only); 00646a46 split_fixable -> agree_pdb |

**Totals: 3 runs, 7 rows respelt or ported, 0 held.** Every gate passes. Header changes: 1 add-only opt-in (statbar).

## Landing order
1. villagetime (independent: no header change, no table line).
2. drawbox (independent of 1; no header change; one delete).
3. statbar (independent of 1 and 2). It brings HEADERS/engine/NPlayerGui_CStatBar.h, SELF_SYMBOLS (1 insert) and TABLE_CHANGES (3 deletes + 1 add).
   Land it with `--release-t3` for the T3_PORT_QUEUE line `nf311 0x00646A46`, which this run is the port of (lcrest PASS with REL=nf311).

## reloc_bindings lines deleted or respelt (for account B)
- drawbox: 1 deleted: `?DrawBox@@YIXPAVCEnginePrimitivePrepareInfo@@PAUCRetailHandleVector@@ABVC2DBoxF@@W4EEngine2DLayer@@@Z 0048e0a2 00643eb2`.
- villagetime: none (B's `?SetAsUsingVillageTime@CGameTimeManager@@QAEX_N@Z 006bb2f0 00500540` kept; it now equals the self).
- statbar: 3 deleted, 1 added:
  - deleted `?DrawStatBox@CStatBar@NPlayerGui@@SIXABVCEnginePrimitivePrepareInfo@@AAV?$vector@VCEnginePrimitiveHandle@@V?$allocator@VCEnginePrimitiveHandle@@@std@@@std@@ABVC2DVector@@JABVCWideString@@JE_N44@Z 00645853 00646a46`
  - deleted `?DrawStatBox@CStatBar@NPlayerGui@@SIXABVCEnginePrimitivePrepareInfo@@AAU?$CRetailVector@VCEnginePrimitiveHandle@@@@ABVC2DVector@@JABVCWideString@@JE_N44@Z 00645853 00645ce9`
  - deleted `?DrawStatBoxWithText@@YIXABVCEnginePrimitivePrepareInfo@@AAUCHandleVector@@ABVC2DVector@@JABVCWideString@@JE_N@Z 00646a46 007e5680`
  - added `?DrawStatBox@CStatBar@NPlayerGui@@KIXABVCEnginePrimitivePrepareInfo@@AAV?$vector@VCEnginePrimitiveHandle@@V?$allocator@VCEnginePrimitiveHandle@@@std@@@std@@ABVC2DVector@@JABVCWideString@@JE_N44@Z 00645853 00646a46`
  - self_symbols insert: `00646a46 ?DrawStatBoxWithText@CStatBar@NPlayerGui@@SIX...JE_N@Z`. Kept: the virtual `?DrawStatBox@CStatBar@NPlayerGui@@MAEX... 00645ce9 0064619f`.

## Header opt-ins
- drawbox: none (existing opt-ins only: C2DBOXF_INITIALISE, CDRAWQUESTINFO_DRAWMINIGAMEINFO, CDRAWBASE_HANDLES / _SETASDRAWING, SUBTITLE_DRAW_TEXT_BOX_PASS30 path).
- villagetime: none (existing engine/CGameTimeManager.h FABLE_RETAIL_CGAMETIMEMANAGER_FULL).
- statbar: **new add-only opt-in `FABLE_RETAIL_NPLAYERGUI_CSTATBAR_STATIC_DRAW`** (engine/NPlayerGui_CStatBar.h). It declares the public static
  `DrawStatBoxWithText` (0x00646A46) and the protected static `DrawStatBox` overload (0x00645853). **B's 0x00645853 needs this same declaration.**
  hdrcheck2: default and existing macros =same. All 24 landed includers preprocess identically. Existing opt-ins used: CINTELLIGENTPOINTER_CTOR_OUTOFLINE /
  _ASSIGN_OUTOFLINE / _COMPARE_NULL_INT, CPARTICLEEMITTER_KILL / _CREATE2D, CPARTICLEEMITTERMANAGER_CREATE2D, CRIGHTHANDEDSET_CTOR,
  CGRAPHICDATABANK_GRAPHICSIZE, CFONTBANK_STRING_HELPERS / _VSTRINGWIDTH, CPLAYERGUI_PEEKGUIDEF, CPLAYERGUIDEF_CLASS.

## Not attempted (brief item 4: open `PRIORITY nfb5` leftovers that NFB7 does not take)
NAME_FIXES_QUEUE.tsv line `PRIORITY nfb5 0x007713C0 / 0x0059D9AD / 0x00D347B0`. NFB7 takes H-NFB3-2 (0x007713C0) and the name candidates
0x007719C0 / 0x0056D0C0 / 0x00771510. The rest is still open; none was attempted here, and each is blocked for this agent anyway:
- R-NFB3-3: ResetInventoryTradeItems as the CTCInventoryTrade.h default. A rename, which needs a ruling first.
- H-NFB3-1 / D-NFB3-2: the CQ_FireHeartScript.h port for the resize(n) copy. CQ_* is tier-1b, not this agent's.
- D-NFB3-3: 0x00A15140 onto the nav headers. Account B decides R-NFB3-4 first.

## T3_PORT_QUEUE lines touching these runs
- `nf311 0x00646A46` (binder 0x007E5680's CHandleVector stand-in): **resolved by statbar**. Land with `--release-t3 nf311`.
- `nf306 0x007E5820` (same-TU stand-in GetSubDef body, binders 0x007E50C0 / 0x007E5680): **not resolved**. 0x007E5680 keeps its stand-in
  GetSubDef (DEBT.tsv). That line names 0x007E5680 only in its reason column, so it holds no statbar row.
- None of 0x0048E0A2 / 0x00643EB2 / 0x005EC990 / 0x006BB2F0 / 0x00645853 / 0x00645CE9 / 0x005EA400 is named.

## Rulings
None needed (RULINGS_NEEDED.tsv is empty). No rename, no virtual-ness change, and no B row touched.

## RESULTS.tsv
`new` is each row's own self symbol: land_scripted checks the object for it. A callee respell is written in `reason` as `callee old -> new`.

## Learned
- Tool kit = NFB5's (tools/), paths moved to agentNFB8 / wt_T1B2; every .sh exports PYTHONDONTWRITEBYTECODE=1.
