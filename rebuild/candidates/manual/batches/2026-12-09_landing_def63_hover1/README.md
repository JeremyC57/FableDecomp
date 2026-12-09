# Landing def63_hover1 (2026-12-09): two CModeHoverBase rows move onto the shared header (beh71)

Agent DEF63 (brief `pending/2026-12-06_alloc_factories/BRIEF_DEF63.md`, queue `PRIORITY beh71`), coordinator account A. Agent README: AGENT_README.md.

- 0x00743DD0 GetEffectName and 0x00743DF0 GetEffectHelperPointName move from their row-local CModeHoverBase models onto
  engine/NCreatureMode_CModeHoverBase.h. No header change; both objects are equal to HEAD's.
- SELF_SYMBOLS: 2. No table lines, no tracker moves.
- Gates: pre PASS; lander 2 landed, 0 held; multi-target 21 -> 21; tracker 0 moves (as expected); pk --leaf OK, 0 NEQ; post PASS.
- Flag F63-2: the 0x00743DD0 source file name says "CModeBase". A rename is optional.
