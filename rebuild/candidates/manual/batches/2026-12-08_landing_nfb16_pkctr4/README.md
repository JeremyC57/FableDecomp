# Landing nfb16_pkctr4 (2026-12-08): the last 15 PKCTRRedblackTree destructor binders onto libpk/PKCTRRedblackTree.h (R-NFB13-1, part 3)

Agent NFB16 (brief `pending/2026-12-06_alloc_factories/BRIEF_NFB16.md`), coordinator account A. Agent README: AGENT_README.md.
- 15 binder ports, as `_nfb16_pkctr2` / `_pkctr3`. Selves unchanged. No header or table change.
- Non-strict 15 RELOCATION_MATCH; strict-leaf grade identical at HEAD and after (R-NFB11-3).
- Lander: 15 landed, 0 held. Multi-target lines 21 -> 21. Tracker: 0 moves (as expected). pk: no NEQ. Witness: 0 of 15 rows miss a pair,
  control 23 of 23.
- The pkctr family now has 45 of its 46 A binders ported.
- **Held, H-NFB16-1:** 0x00C46860 defines its own `template PKCTRList` on a local CPKList with an embedded tree. Including libpk/PKCTRRedblackTree.h
  redefines it, so the port needs a decision on the shape of libpk/PKCTRList.h (queued under `PRIORITY nfb16`).
- The QAE spelling `??1PKCTRRedblackTree@@QAE@XZ 00c19250` now stays only on B's 0x00C2CC60 (R-NFB16-1) and the held 0x00C46860.
  `_nfb16_pkctr2/AGENT_README.md` is refreshed with the agent's corrected note.
