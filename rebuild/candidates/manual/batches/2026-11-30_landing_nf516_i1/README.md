# NF516 I1 (2026-11-30): 0x00856240 -> ?InitialiseActionMovement@CCombatActionBase@@MAEXXZ (a narrowing)

The checks are in `2026-11-30_landing_nf516_f1/README.md`.

- **The change:** the free stand-in `?CCombatActionBase_InitialiseActionMovement@@YIXXZ` becomes the PDB member (Ego_r and FableWin), on
  engine/CCombatActionBase.h with the landed JACKDRAGON declaration opt-in.
- **Identity:** slot 61 of all 303 vftables that hold it, every one CCombatActionBase or derived.
- **Checks:** vland MATCH, objgate ALL_EQ, strict PASS, name_gate 1 -> 0. The definer link resolves NF515 E3's three binders.
- **Table:** R495-2 hand line `?InitialiseActionMovement@CCombatActionBase@@MAEXXZ` -> 0x00856240, witness 0x00908A20 (its vftable).
- **T3:** nf324 line 2524 closes.
- **Tracker:** rtti_identified -> split_fixable, because the held 0x008C74F0 still binds the UAE spelling (R516-2). It closes with
  0x008C74F0's letters.
