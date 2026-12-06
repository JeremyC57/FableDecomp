# BEH unit Alloc rows: 30 NCreatureMode Alloc factories (2026-12-06, Account A)

The Alloc rows of the modeunits run's 30 ctors (BEH u1 minus 0x00742710, BEH u4), landed right after the respell
(batches/2026-12-06_landing_beh_modeunits). 30 RELOCATION_MATCH strict with tests passing; each class declared in the row on its RTTI base
(NF462 form), no header. Object check clean; every ctor spelling referenced equals the `// Leaf:` of the respelt ctor row at the jump
target; no address gains a second spelling in reloc_bindings.tsv; bindings_multi_check line count unchanged.
Held: 0x00742710 (CarryingGoodsStand, with u3 under RN-W2B-1) and 0x00742850 (JackOfBladesFloat, with 0x00740340 under T3 nf455 b2h).
