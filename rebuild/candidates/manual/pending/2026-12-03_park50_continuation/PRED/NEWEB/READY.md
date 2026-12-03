# READY (P50PRED, 2026-12-03): NEW 0x00EB5750 DoAskingHeroToTalkToAssassin
Apply HEADERS_00eb5750.diff (add-only, new macro used only by this row), then verify_and_land rows/00eb5750.cpp + tests/00eb5750_test.cpp
(CATALOG.tsv, FLAGS.tsv: none). Gates: GATES.md. Rulings: ../RULINGS_TAKEN.md RT-P50PRED-3 (2026-11-24 decision + RN-W2B-2 debt).
T3: add 0x00EB5750 as an emitter on the nf340 0x006E7B80 line (T3_PULL.tsv). Expected tracker move: 0x00EB5750 none -> agree_pdb.
Independent of the isthingalive_dtor unit (either order). Lock: P50PRED on 0x00EB5750.
