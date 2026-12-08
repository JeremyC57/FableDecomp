# T1B14 b1: 0x0052AD00 CThingMarker::Alloc (new row, 69 B)

Oracle `T1B14_b1` ($S/batch/T1B14_b1_oracle.tsv), prefix T1B14_, run name b1. No header touched; no TABLE_CHANGES line; EXPECTED_MOVES
`- -> agree_pdb` (Ego_r + FableWin leaf, bound at HEAD by the InitThingTypes witness 0x00522A20). Not in UNMATCHED_ROWS.tsv.

- Strict grade (STRICT_HEADERS + STRICT_LEAF): RELOCATION_MATCH, test PASS (`0052ad00_TEST PASS`), no WARN (vland.log).
  relsym 0 problems (logs/RELSYM.txt); ppcheck same for source and test (logs/PPCHECK.txt).
- Form: `return new (false) CThingMarker;` with the landed 0x0083D460 Create row's opt-in set (FABLE_RETAIL_CTHINGMARKER_CONSTRUCT: the
  FableWin.pdb inline ??0CThingMarker@@QAE@XZ; FABLE_RETAIL_CTHINGGAMEOBJECT_CTOR) plus FABLE_RETAIL_CTHINGMARKER (the Alloc declaration).
  EQ 69 on the first compile. The T1B2/T1B3 hold ("needs the full CThing virtual model, a virtual-ness change in CThing.h") is answered
  by those landed opt-ins: no RULINGS line is needed, and 0x0083D460 needs no regrade (no header changed).
- Pick-any: pk_all 2 EQ_AMBIG / 4 NEQ / 28 NOADDR; pvr 0 EQ / 3 NEQ. The 4 NEQ copies (~list<CTCBase*>, ~CThingPhysical, ~CThingGameObject,
  ??_GCThingGameObject) are reached through the vtables, not referenced by the leaf, bound at HEAD, and symeq to the copies the landed
  0x0083D460 object already emits (logs/SYMEQ.txt): 2026-11-21 case, booked in T3_PROPOSED.tsv, no new copy in the link.
- Inferred (DEBT): none (one statement, the PDB-declared inline ctor).
- reloc_bindings: added 0, deleted 0, respelt 0.
