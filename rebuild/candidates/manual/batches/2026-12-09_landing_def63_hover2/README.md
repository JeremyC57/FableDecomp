# Landing def63_hover2 (2026-12-09): CModeHoverBase OnDeactivate and AnimUpdate move onto the shared header (beh71)

Agent DEF63 (brief `pending/2026-12-06_alloc_factories/BRIEF_DEF63.md`, queue `PRIORITY beh71`), coordinator account A. Agent README: AGENT_README.md.

- 0x008EA9B0 OnDeactivate and 0x008EAC30 AnimUpdate move onto engine/NCreatureMode_CModeHoverBase.h. Code bytes are unchanged.
- 0x008EA9B0 also uses the existing FABLE_RETAIL_CMODEBASE_ONDEACTIVATE_INLINE. Its inline base OnDeactivate copy now spells
  `?OnDeactivate@CModeBase@CTCCreatureModeManager@@UAEXXZ` and is EQ at 0x00739E60. At HEAD it had an unbound NCreatureMode::CModeBase spelling.
- Header: the add-only, default-off opt-in FABLE_RETAIL_CMODEHOVERBASE_UPDATEHOVERANIM declares the private UpdateHoverAnim() (self 0x008EA9F0).
  ppid (coordinator): 6 files, differ_raw 0.
  - Debt: to keep the `__LINE__`-keyed asserts on their lines, the agent joined three pairs of comment lines at the top of the header. The
    asserts should be pinned with FABLE_STATIC_ASSERT_AT (`lane_merge/pin_asserts.py`) and the comments re-wrapped in a later header pass.
- SELF_SYMBOLS: 2. No table lines, no tracker moves.
- Gates: pre PASS; lander 2 landed, 0 held; multi-target 21 -> 21; tracker 0 moves (as expected); pk --leaf OK, 0 NEQ; re-witness 1 of 1; post PASS.
