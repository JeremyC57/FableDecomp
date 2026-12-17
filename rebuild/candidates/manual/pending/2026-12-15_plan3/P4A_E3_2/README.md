# PLAN5 kit P4A_E3_2: seven constant-return vftable predicates take their PDB member names, 7 tracker moves

PLAN5 agent A, round 20 (2026-12-17). E3 (rtti_emit_member), the constant-return predicate family with no engine header: each row's
extern "C" fastcall stand-in becomes the const virtual member on a minimal local polymorphic model of the retail class (one generator:
`class C { public: virtual T M() const; }; T C::M() const { return v; }`). Every leaf is byte- and relocation-equal to HEAD's stand-in
(lane cmpc: BYTES EQ 3/3, no new undefined symbols), so LEAFEQ runs old self -> PDB name. No vftable is emitted.

- **Queue subject:** `land: P4A_E3_2, seven constant-return vftable predicates are defined as members under their PDB names, 7 tracker moves (PLAN5 kit P4A_E3_2)`
- **Body:** `Rows 0x00690DF0 (CCombatAction_GenericBreakOffDrain::IsAbleToBeAttacked), 0x008659E0 (CCreatureAction_BeStunned::GetAnimDelayTime), 0x008C3890 (CCreatureAction_JackGetUp::IsToEvadeAllHits), 0x008CF970 / 0x008CF9F0 (CCreatureAction_TentacleIdle / TentacleStrikeLoop::IsMovementUsingPhysics), 0x008CFA80 (CCreatureAction_TentacleStrikeOutOf::IsOverrideableByActionOfSamePriority) and 0x008E4400 (CCombatAction_RecoverFromDazed::IsOverrideableByActionOfSamePriority) drop their fastcall stand-ins and define the const virtual member (FableWin.pdb names, retail RTTI slots) on a local model; none of these classes has an engine header. No table line changes.`

Gated on a78406c6c9; the last line of `logs/land_check.log` is `KIT_P4A_E3_2_GATES_PASS` (run g1, first run). Step 8: moves 7 expected 7.

## Tracker moves: 7 (all rtti_identified -> agree_pdb)
0x00690DF0, 0x008659E0, 0x008C3890, 0x008CF970, 0x008CF9F0, 0x008CFA80, 0x008E4400 (names in DECISIONS.tsv).

## Repo files outside FILES.tsv
None.
