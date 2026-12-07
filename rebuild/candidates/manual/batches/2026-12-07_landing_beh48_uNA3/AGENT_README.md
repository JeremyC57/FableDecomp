# runs/uNA3 (agent BEH48, 2026-12-07): CCreatureActionBase::StatRegisterClass (0x006F5C10), the sixth InterruptableNearAttack local declarer -- READY (independent; header byte-identical to uNA2's)

1 row, ACCEPT 1/1 strict headers + strict leaf, first attempt (RELOCATION_MATCH + HEAD's registered test PASS). Self unchanged:
?StatRegisterClass@CCreatureActionBase@@SIXXZ.

- The row-local `class CCreatureAction_InterruptableNearAttack { CCreatureAction_InterruptableNearAttack() : CCombatActionBase(150) {} }` is replaced by the
  shared header: `_VIRTUAL_MODEL` plus the new inline `_DEFAULT_CTOR` (FableWin ??0CCreatureAction_InterruptableNearAttack@@QAE@XZ, one PDB; uNA2's header,
  byte-identical). The prototype `new` expands it as before (8717 bytes, RELOCATION_MATCH).
- The gates read the same as HEAD, no new failure. The HEAD row was compiled through census.sh and gated the same way:
  - pk_all: HEAD and this run both show NEQ=1, the same pick-any `?_M_decrement@?$_Rb_global@_N@std@@...` (logs/PK_head.tsv vs PK_post.tsv). No copy is gained.
  - vtgate2: this TU models CCombatActionBase on the non-MELEE branch (70 slots), so every one of its 31 prototype vftables reads BAD at HEAD and here. The
    per-vftable OK / BAD verdicts are identical (logs/vtgate2_head.txt vs logs/vtgate2.txt), and BAD slot lines go 1028 -> 1026. Moving the TU to the
    81-slot model is outside this port.
- TABLE_CHANGES none (wsweep: nothing missing); land_check pre (no-claim) PASS. EXPECTED_MOVES: none.
