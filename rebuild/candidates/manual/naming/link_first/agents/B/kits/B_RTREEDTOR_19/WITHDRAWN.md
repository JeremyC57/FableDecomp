# WITHDRAWN (B1c for main, 2026-12-20; main's R-B1c-3 answer)

Do not queue or land this kit. Under A's rule of log line 2657 (EXTRA_RULES "Tree-dtor twin placed by the tree's own member run") its ~_Rb_tree
twin 0x00A2E1B0 has no positive witness. The witness the README and WITNESS_17_18_20.md named, "directly after insert_unique 0x00A2DEF0", does
not hold: in retail function order an unrowed function, 0x00A2E190 (a short wrapper that calls 0x00A2DEF0), sits between them, and 0x00A2DEF0's
tracker status is split_unknown, which EXTRA_RULES ("split_unknown is not a member-run witness") rules out in any case. The ~map side
(0x00A2E240 after the stand-in ctor 0x00A2E200) has no witness either. The pair stays held on B's side.
The parts that still stand are rebuilt as B_RTREEDTOR_19_2: the 0x00A2DC20 callee respell (V?$pair -> U?$pair) only. The clear 0x00A2DEB0
is left out: its retail neighbours are 0x00A2DE90 (vector<CCountedPointer<CMeshDataBankEntry> >::resize, another container) and 0x00A2DEF0
(split_unknown), so it fails the ruling-(1) witness test (B1c CLEAR_AUDIT.md).
