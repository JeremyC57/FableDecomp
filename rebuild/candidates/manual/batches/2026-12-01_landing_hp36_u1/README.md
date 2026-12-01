# HP36 landing (2026-12-01): the RHP34-1 CalcCRC unit on a CBankStateBlock.h out-of-line opt-in

The hand-back is the saved partial `pending/2026-12-01_hp36_partial/` (HP36 was stopped after item 1; the rest continues as HP37).
Ruling RHP36-1 (land, as debt) is in BRIEF_NF_BATCH.md. agree_pdb 32,647 -> 32,648 (0x00A00940 to agree_pdb; 0x00A00950 split_unknown ->
split_fixable, 5 -> 4 spellings: the three `?Helper@C*BankStateBlock` callers stay, F-HP36-1 for HP37).

## Header (add-only opt-in)
engine/CBankStateBlock.h `FABLE_RETAIL_CBANKSTATEBLOCK_CALCCRC_OUTOFLINE`: a declaration-only `CalcCRC` (FableWin.pdb, one PDB), as an
`#elif` beside the PASS29 inline form. No static assert moves (the one assert is already pinned with FABLE_STATIC_ASSERT_AT).

## Rows (unit 00a00950)
0x00A00950 respelled to `?CalcCRC@CBankStateBlock@@IAEKPAXK@Z` (out of line, HEAD's hand-expanded loop: DEBT), 0x00A00940 calls it,
0x00A25040 spells its first CRC as the wrapper body `CCRC::Calc(0, ...)` (retail inlines CalcCRC there: DEBT). Table: the `?Helper@C@@`
stand-in pair replaced by the CalcCRC pair. DEBT lines in the hand-back's DEBT.tsv; HEADER_QUEUE item "RHP36-1 CCRC::Calc expandable form".

## Coordinator checks
- Resume check: `rows/fin/` drafts graded at HEAD with the header hunk as overlay: 3 of 3 RELOCATION_MATCH, and each HEAD -> new symbol
  diff equals HP36's `evidence/objcmp`; 0x00A25040's object defines and references no CalcCRC symbol (RHP36-1's condition).
- Includers: the header reaches 4 headers and 14 rows (same as HP36's closure). The 13 rows outside the unit graded with HEAD's header and
  with the hunk: 13 / 13 wins both sides, every row object SYMS_EQUAL / SECTIONS_EQUAL (objeq.sh); one test object differs only by its own
  `__FILE__` path string (the two grade dirs).
- land_all: pre, lander 3 landed / 0 held, multi-target 21 -> 21, relabel 1, tracker exactly the 2 expected moves, pk_all every `# leaf`
  the self with 0 leaf-referenced NEQ, witness clean. T3: nf294 / nf303 / nf404 / nf418 lines (relocation targets) pulled and restored.
