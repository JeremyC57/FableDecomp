# Landing nfb11_b12b13b (2026-12-08): account B's acctB_b12b13 line 2, the 0x00991C10 binder

Agent NFB11, coordinator account A. Agent README: AGENT_README.md.

- **Row:** 0x00991C10 CASoundManager::RegisterAtmosSoundBank now calls `NProgressDisplay::DisplayProgress` (engine/NProgressDisplay.h), the
  same respell as `_nfb11_b12b13`'s 0x00B428E0.
- **reloc_bindings:** 1 delete, `?DisplayProgress@@YIXABVCCharString@@M_N1@Z 009e9f40 00991c10`.
- **Gates:**
  - pre PASS; lander 1 / 0; tracker 0 moves; pk_all OK; re-witness 2 / 2; post PASS.
  - Strict stays HEADER_POLICY, as at HEAD. R-NFB11-3 accepts binder-only ports where strict is unchanged from HEAD; the header
    reconciliation is its own unit.
- **Still bound to 0x009E9F40 in a non-PDB spelling:** 0x00A25530 `?DisplayProgress@@YIXABVCCharString@@_NM1@Z`.
  - T3 access1 / access2 / nf317 / nf321 hold that row.
  - The draft is in `pending/2026-12-08_nfb11_held/drafts/00a25530`; the item is queued as `PRIORITY nfb12`.
