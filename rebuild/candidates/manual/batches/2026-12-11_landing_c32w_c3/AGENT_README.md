# C32W run c3: 0x00766DD0 CTCObjectAugmentations::FrameUpdate (ruling R-HOSTMODEL item)

One new row (C32V run form, R56-2). Ruling: "For 0x00766DD0, take the FABLE_TEST_AUGMENTATION_MODEL switch out of the row source and give it
a test that links the row object."

## What changed against Codex's return
- Source (rows/): the `#ifndef FABLE_TEST_AUGMENTATION_MODEL` / `#endif` pair around the header block is removed; nothing else (note lines
  added). No landed row source carries a FABLE_TEST_* switch.
- Test (tests/): Codex's file had two branches. The `#ifndef FABLE_TEST_LINK_SUBJECT` branch compiled the row source over model types (the
  row object never ran); the other branch declares the classes, stubs every callee and links the row object. Only the link-subject branch is
  kept, unconditionally (the repo contract never defines FABLE_TEST_LINK_SUBJECT). Its inner `#ifndef FABLE_TEST_LINK_CONTAINERS` (stub
  vector erase / resize) is kept as Codex wrote it: never defined, so the stubs are always compiled; say if it should go.
- Classification: `links-row` (the test has no FrameUpdate body: the link resolves ?FrameUpdate@CTCObjectAugmentations@@UAEXXZ from the row
  object). The 15-bit input mask covers every branch; prints `00766dd0_TEST PASS`.

## Gates (evidence/GATES.txt)
RELOCATION_MATCH strict and non-strict; test PASS; purity genuine / genuine; pk_all 11 EQ, 0 NEQ; full-definer link 11 definers, 0 duplicates;
vtgate2 OK; objcheck9 0 bad; tracker: 1 self add to agree_pdb, 0 new splits. Extent ends in padding (C32V ROWS_C32: PAD); no BOUNDS line.

Landing order: none. None of its 11 definers is a ported owner (evidence/OWNER_DEPENDS.tsv has no rows), so c3 lands on its own.
