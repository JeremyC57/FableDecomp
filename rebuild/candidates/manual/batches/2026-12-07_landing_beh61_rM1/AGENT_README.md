# BEH61 run rM1 (land_scripted): CAIStateGroup_MeleeCombatNearby2 slot 8 to its PDB spelling (unblocks nM1 0x0090236E)
| address | old self (made-up stand-in) | new self (FableWin.pdb; one PDB) | retail references |
|---|---|---|---|
| 0x008FF9A0 | ?GetStateGroupType@CAIStateGroup_MeleeCombatNearby2_Methods@@QAEHXZ | ?GetStateGroupType@CAIStateGroup_MeleeCombatNearby2@@MBE?AW4EAIStateGroupType@@XZ | 1 vftable dword (0x0128B99C slot 8) |
- Header route, as the landed sibling 0x008FF9D2 (AttackWhenVeryClose): defined on the real class through the new add-only opt-in
  FABLE_RETAIL_CAISTATEGROUP_MELEECOMBATNEARBY2_R1_DECLS of engine/CAIStateGroup_MeleeCombatNearby2.h (an `#elif` branch on the base's R1_DECLS branch, the one the
  landed sibling Allocs 0x00902392 / 0x00902DB9 use). hdrcheck2: default and every pre-existing macro =same; includer proof 4 / 4 SAME (logs/incproof*).
  Static asserts are FABLE_STATIC_ASSERT_AT-pinned already; none moved name.
- Census: the old self only in the HEAD row; no reloc_bindings line names it. TABLE_CHANGES: none.
- T3: nf319 / nf322 / nF325 at 0x008FF9A0 are the skipped ports this run makes (T3_PULL.tsv; T3PORT="008ff9a0:nf319 008ff9a0:nf322 008ff9a0:nF325").
## Gates
- vland --recheck-landed, strict headers + strict leaf: MATCH + PASS (no HEADER_POLICY: no strict-header parity question).
- pk_all: EQ 0, NEQ 0. vtgate2: GATE2 OK. Tracker: 1 move rtti_identified -> agree_pdb (EXPECTED_MOVES.tsv). Witness sweep: 0 missing.
- land_check pre: the no-claim copy with T3PORT above PASSES.
- Combined with nM1 (work/sim_M1): moves = this run's 1; 2 / 2 graded; 0 rows miss a pair; control 0 table lines (nothing to reproduce).
## Debt (R59-1 style re-port line)
- T3_PULL retires nf319 / nf322 / nF325 at 0x008FF9A0 because this row now sits on a real-class header branch. The base's two-model problem that nf322 names
  (MELEECOMBATNEARBY_MOVE v MELEECOMBATNEARBYBASE + R1_DECLS) remains, and engine/CAIStateGroup_MeleeCombatNearby2.h now has two retail branches as well: the MOVE
  one (row 0x0093E5E0 Update) and this R1_DECLS one (0x008FF9A0, 0x0090236E). Re-port: fold the two MeleeCombatNearbyBase branches into one (OnReadyToAttack protected,
  the PDB MAE: NAME_FIXES 0x0093D720), then the two MeleeCombatNearby2 branches into one, and regrade every includer (the Allocs 0x00902392 / 0x00902DB9 / 0x0090236E,
  0x008FF9A0, 0x0093E5E0 and the MOVE-branch rows).
- Stock land_check pre (logs/land_check_pre.log) stops only at the claim line, as for BEH60's r-runs. The no-claim copy with T3PORT passes.
