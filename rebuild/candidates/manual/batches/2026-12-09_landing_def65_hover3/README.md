# Landing def65_hover3 (2026-12-09): six CModeHoverBase rows re-ported onto the shared header (beh71 rest)

Agent DEF65 (brief `pending/2026-12-06_alloc_factories/BRIEF_DEF65.md`, queue `PRIORITY beh71`), coordinator account A. Agent README: AGENT_README.md.

- Body re-ports, no name change: 0x00743E20 GetAnimFilter (CModeWalkInAllDirections), 0x007440D0 GetAnimFilter (CModeHoverNormal),
  0x00744250 CModeHoverNormal::Alloc, 0x008EA500 InitialiseMovementSpeeds, 0x008EA8A0 GetMovementSpeed, 0x008EA930 GetBestHoverState.
  Strict: 0x008EA8A0 / 0x008EA930 go HEADER_POLICY -> RELOCATION_MATCH; the other four PASS at HEAD and after.
- Header `engine/NCreatureMode_CModeHoverBase.h`, add-only: opt-ins `FABLE_RETAIL_CMODEHOVERBASE_INITIALISEMOVEMENTSPEEDS` and
  `FABLE_RETAIL_CMODEHOVERBASE_HOVERSTATE_PREDICATES`; its two size asserts are now pinned with `FABLE_STATIC_ASSERT_AT(56 / 57)`.
  Coordinator ppid over the 8 includers: differ_raw=0.
- Debt kept: the comment lines DEF63 joined stay joined (re-wrapping changes preprocessed blank lines for four includers, so ppid would not stay identical).
- Table, self, catalog, T3: no change. Tracker: 0 moves, as expected.
- Gates: pre PASS; lander 6 landed, 0 held; multi-target 21 -> 21; pk --leaf OK (0 NEQ); re-witness 6 of 6, control 6 of 6; post PASS.
