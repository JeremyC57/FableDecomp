# HL_1 and HL_2: names held back only by harmless used copies (SR28, 2026-12-23)

READY TO BUILD as one small kit (B7): 4 rows. Lines: HL/HL_1/lines.tsv and HL/HL_2/lines.tsv in <lane>/ORIG_OPEN. MERGE FullDecomp BEFORE THE BUILD
(newest state: coordinator/kit/harmless_copy.py, step 5 and respell_batch.py --harmless; a copy nothing refers to is no longer refused there). First whole test of the rule in a builder and a gate.

Rows and texts (each compiled alone: RELOCATION_MATCH; the landed tests PASS unchanged):

- 0070b240 src2/0070b240.cpp, 0070aaf0 src2/0070aaf0.cpp, 0070b350 src2/0070b350.cpp (HL_1)
- 00ae3c30 src2/00ae3c30.cpp, byte for byte B4's k10/src/00ae3c30.cpp (HL_2). Alone, because B4 lands 009b71b0 009b05f0 009b7ca0 009b83b0 00ae2d90 without it (HL/B4_009b71b0):
  build this row after that kit, its two lines about 009b71b0 name the home that kit brings.

Names with one name after it: 0070aa50 0070b1c0 0070b240 0070aaf0. Of these OPEN_NOW.txt still lists 0070aa50; the other three keep one name.
00ae3c30 frees no address. It gives the row its self line (PDB name) and makes its copy of 009b71b0 equal to the home, so the line in HL/B4_009b71b0 is no longer needed after it.

Files for the kit: folder HL/B7_KIT (the two kits joined), to be given to the builder as `--harmless <plans>/HL/B7_KIT`

- DIFFCOPY_REF.tsv (5 lines), DIFFCOPY_OK.txt, README.md (five "Cures tried for" lines): read and copied by the builder.
- PK_DEBT.tsv: 0070b240 and 0070aaf0, _Vector_base(n, a) of CCompositeBlendDesc (56 bytes, home 005baa6b 54), emitter 0070b1c0, comdat_cmp IDENTICAL for both; the texts have the
  `// Pick-any:` lines with the decorated name. For the builder: `--pk-debt .../B7_KIT/PK_DEBT.tsv`.
  This stays the way for 005baa6b, although a proof line would do as well since the rule change.
- NOHOME_BOOK.tsv: __uninitialized_fill_n of C3DTriangle2 (48 bytes) in 00ae3c30, emitter:00ac2a80, IDENTICAL. The builder does not make this file: put it into the kit by hand.

Measured with the merged step 5, cut out of land_check.sh, on the objects of these texts:

| row | harmless accepted | pk debt | NEQ left | no-home stops |
|---|---|---|---|---|
| 0070b240 | 2 | 1 | 0 | 0 |
| 0070aaf0 | 1 | 1 | 0 | 0 |
| 0070b350 | 0 | 0 | 0 | 0 |
| 00ae3c30 | 2 | 0 | 0 | 0 |

The builder's own lines (section 5 and --harmless), run on the same objects of 0070b240 and 00ae3c30, accept the same copies. 005baa6b is left to --pk-debt there.

SPLIT: without 00ae3c30 (main, 2026-12-23: the other three rows may land alone) give the builder `--harmless <plans>/HL/HL_1 --pk-debt .../HL/HL_1/PK_DEBT.tsv`; 00ae3c30
then comes later with HL/HL_2 (its own DIFFCOPY files, README_CURES.txt and NOHOME_BOOK.tsv).

If a text is changed, the hash of a copy may change and the copy is refused: tell SR28, do not edit the hash.
