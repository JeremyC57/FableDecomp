# NF518 landing, C1: 0x0043E420 as an Option S thin row of 0x00438230 (F516-2)

The landing's common checks are in `../2026-11-30_landing_nf518_a1/README.md`.

- **Decision:** 0x0043E420 (`??_9@$BA@AE`, a vcall thunk) is a member of 0x00438230's translation unit (player_gui.obj), not retail's
  separate function. The PDBs carry no thunk records, so the evidence is placement and references:
  - it sits among player_gui.obj's COMDATs (~CSetTextInfo, CFontBank::GetVStringWidth and CWStringParser's deleting destructor, all in
    Ego_r's player_gui.obj);
  - its retail referrers are absolute pushes inside ClearGui and inside DrawPreparePrimitivesForEngine;
  - the owner's own object defines `??_9@$BA@AE`, and pk reads that copy EQ 4 at 0x0043E420.
- **Owner 0x00438230:** a comment-only edit adds the full `// Leaf:` line that s_unit_check needs. Its object is identical HEAD v new.
- **Thin row 0x0043E420:** kind `S`; it is now only the include of the owner.
- **Gates:**
  - vland MATCH / RELOCATION_MATCH (also with the strict leaf check). The owner is strict HEADER_POLICY on both sides, so not worse
    (R500-3).
  - objgate ALL_EQ, `.drectve` equal, pk 0 NEQ, table lines 8/8 reproduced.
- **s_unit_check:** OK. The planted control fails, as it must.
- **Definer link:** HEAD's `?ClearGui@CPlayerGui@@QAEXXZ` duplicate goes 1 -> 0, with the plant adding +1.
- **Tracker:** 0 changes, as stated. Research HOLDS line 88 closes.
