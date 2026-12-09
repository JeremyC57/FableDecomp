# run hover5 (agent DEF65, 2026-12-09): CModeHoverBase::OnActivate 0x008EACB0 onto shared headers (PRIORITY beh71 rest)

HAND_TABLE_CHANGES is empty. One header (HEADERS/engine/NCreatureMode_CModeHoverBase.h) = **hover3's header plus one add-only opt-in**: land after
hover3 / hover4 (or take this file for all three: the nine hover3 / hover4 rows preprocess identically under it, evidence/SUPERSET_hover3_hover4.txt). No test change, no self respell, no table line. 1 row, ACCEPT.

| row (self unchanged) | before | after |
|---|---|---|
| 0x008EACB0 `?OnActivate@CModeHoverBase@NCreatureMode@@UAEXXZ` | row-local CModeHoverBase, CAnimationEntry, CBlendPair / CAnimInit, CAnimateThing, CTCAnimationComplex, CTCDParticleEmitter | engine/NCreatureMode_CModeHoverBase.h (opt-ins INITIALISEMOVEMENTSPEEDS, HOVERSTATE_PREDICATES, new HOVERSTATE_CTORS), engine/CAnimationEntry.h, CAnimInit.h (`FABLE_RETAIL_CANIMINIT_CTORS`), CAnimateThing.h (`_SETASFINISHED`), CTCAnimationComplex.h, CTCDParticleEmitter.h (`_FULL`; Create's third argument written out) |

## Header (add-only; logs/ppid.txt: 8 landed includers same, 0 DIFF; control 1 DIFF = this row)
- `FABLE_RETAIL_CMODEHOVERBASE_HOVERSTATE_CTORS`: the inline `CRadialArea(float, float)` (RadHigh = 100.0f) and
  `CHoverState(const CCharString&, const CRadialArea&, EMovementType)` (MovementSpeed = 0.0f) constructors the row had locally. Parameter names descriptive.
- The header types `PCurrentState` as `CHoverState*` and `CurrentMovementType` as `EMovementType`: the row casts at the two stores (no byte change).

## Gates (evidence/)
- Grades: HEAD non-strict RELOCATION_MATCH PASS, strict HEADER_POLICY (5 SHARED_HEADER_AVAILABLE warnings); new and after tables: RELOCATION_MATCH PASS
  non-strict and strict, no warning.
- relsym 0 problems (HEAD, new, after). pk_all: 6 EQ / 1 NEQ / 37 NOADDR at HEAD and new alike; the NEQ is `??0CAnimInit@@QAE@EKJW4EAnimUpdateMode@@_NKJ@Z`
  v 0x005B33F4, reach-only and already in HEAD (post sim: debt, not a hold). Gained NOADDR `??0CAnimFrameInfo@@QAE@XZ` (the shared header's name for the old local CBlendPair ctor).
  Post simulation 0 holds.
- ppcheck 1 same. vtgate2 / vtmi OK (HEAD and new). purity genuine. passchk 0 bad. land_check pre: screen OK, stops at the claim check; lcrest PASS.
- Witness: 6 table lines reproduced, no missing pair, no derived line. Tracker (main, worktree): no move.

## Tables
SELF_SYMBOLS / TABLE_CHANGES / relabel / CATALOG_CHANGES / T3_PULL: none. No reloc_bindings line deleted or respelt.
