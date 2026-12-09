# Landing def65_hover5 (2026-12-09): CModeHoverBase::OnActivate on shared headers (beh71 rest)

Agent DEF65 (brief `pending/2026-12-06_alloc_factories/BRIEF_DEF65.md`, queue `PRIORITY beh71`), coordinator account A. Agent README: AGENT_README.md. hover4 and hover5 landed in one template run (claim DEF65d) on hover5's header, a superset of hover3's.

- Body re-port, self unchanged: 0x008EACB0 `?OnActivate@CModeHoverBase@NCreatureMode@@UAEXXZ`. Six row-local classes replaced by shared headers
  (CModeHoverBase, CAnimationEntry, CAnimInit, CAnimateThing, CTCAnimationComplex, CTCDParticleEmitter). Strict HEADER_POLICY -> RELOCATION_MATCH PASS.
- Header `engine/NCreatureMode_CModeHoverBase.h`: add-only opt-in `FABLE_RETAIL_CMODEHOVERBASE_HOVERSTATE_CTORS` (inline CRadialArea and
  CHoverState constructors). Coordinator ppid over 14 includers: differ_raw=0.
- No table, self, catalog or T3 change. Tracker: 0 moves, as expected.
- Gates: pre PASS; lander 1 landed, 0 held; multi-target 21 -> 21; pk --leaf OK (1 NEQ debt line, `??0CAnimInit` v 0x005B33F4, also NEQ at HEAD);
  re-witness 1 of 1, control 6 of 6; post PASS.
