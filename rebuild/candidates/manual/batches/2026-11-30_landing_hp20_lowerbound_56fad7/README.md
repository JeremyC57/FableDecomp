# HP20 lowerbound (2026-11-30): 0x0056FAD7's leaf-referenced LowerBound copy made EQ

The checks are in `2026-11-30_landing_hp20_stamina_dtor/README.md`.

- **The change:** CVectorMap.h moves above the row's size pragmas, with the landed
  `FABLE_RETAIL_CVECTORMAP_COMPONENT_LOWERBOUND_OWNER_PASS26` opt-in (the hp19_renown_binder form).
- **The copy:** the leaf-referenced `LowerBound<ETCInterfaceType>` copy goes NEQ (64 v 60) -> EQ (60 v 60) at 0x0040F020. The leaf is
  raw-equal, and no symbol changes.
- **Tracker:** no move. Research HOLDS line 27 is narrowed: the row's held letter respell still has to be re-landed (NF515).
