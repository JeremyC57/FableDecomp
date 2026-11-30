# NF516 H1 (2026-11-30): 0x00644644 ClearEffects off its truncated local model

The checks are in `2026-11-30_landing_nf516_f1/README.md`.

- **Before:** HEAD's definer link had `?ClearEffects@CDrawHealth@NPlayerGui@@QAEXXZ` defined at both 0x00644644 (strong, over a
  truncated local model) and 0x00647AB4 (pick-any, from the header's in-class body; EQ 8 v 8, not leaf-referenced). Retail's
  ClearEffects is 0x00644644.
- **Now:** the row takes the class from engine/NPlayerGui_CDrawHealth.h. It emits the body pick-any through an anonymous-namespace
  "Fidelity: scaffolding" helper, the RHP1-1 form that 0x00BB1740 and 0x008CEE50 also use. The self is unchanged.
- **Checks:**
  - purity reads genuine.
  - The helper `?UseClearEffects@?A0x...` is the only gained symbol: NOADDR, not leaf-referenced.
  - pk `# leaf` names ClearEffects. Leaf raw-equal, and strict-leaf passes.
  - Strict HEADER_POLICY -> PASS. name_gate 1 -> 0 fails.
  - Definer link 1 -> 0 on the name. The test is unchanged.
- **Records:** research HOLDS line 83 and the DEBT duplicate line close. Two DEBT lines narrow.
