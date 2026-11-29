# NF510 F3V (2026-11-29): the vorbisfile half of vorbis_ftoi; 0x00C89BE0 becomes ov_read's static, as an Option S thin row

The shared checks are in `2026-11-29_landing_nf510_p5/README.md`.

- **Rows:**
  - In 0x00C8BB20 ov_read and 0x00C8BEE0 ov_read_float, `vorbis_ftoi` is static inside each TU's `extern "C"` block, as os.h's MSVC
    branch has it.
  - 0x00C89BE0 is the thin row of owner 0x00C8BB20 (`kind` S), with Leaf `_vorbis_ftoi@8`.
- **The lsp.c side stays external (R509-1).** llvm-nm shows `_vorbis_ftoi@8` as `t` (static) in both vorbisfile owners and the thin
  object, and `T` (external) in 0x00CA3B10.
- **Catalog:** 0x00C89BE0 `FtoL` -> `libvorbis::vorbis_ftoi`, Module libvorbis, and CompilerFlags `/O2 /Oy /W3 /GS` (the owner's: one
  object, one flag set).
- **descriptive_names:** the `_FtoL@8` line is replaced, not doubled, by a `best-evidence:vendor-source-libvorbis-1.0.1` line.
- **Retail-asm line:** NF510's thin row had dropped HEAD's `// Retail-asm:` line, so purity.py graded it `genuine`.
  - The coordinator restored the line (comment only; objeq of the regraded object: SYMS_EQUAL / SECTIONS_EQUAL).
  - All four vorbis_ftoi rows now grade `retail_asm`, as at HEAD.
- **R510-2, the driver:** `rebuild/tests/portable/rows/00c89be0_FtoL_driver.cpp` is retired, because it included the row and called
  FtoL.
  - portable_twins_check: HEAD 482 steps; new 481. The only difference is that driver's step.
  - The 00ca3b10 driver and test_vorbis_ftoi.cpp still cover the helper. The p31d thin row 0x00C6B260 never had a driver.
  - The one failure in both runs, `00b98e10_ClipSubSectionsSIMD_driver.cpp vc71-row-dual` ("output lengths differ"), predates this
    landing (`portable_twins_{head,new}.tsv`).
- **R510-5, the file-statics rule:** not applied. `naming_status_file_statics.patch` and `FILE_STATICS.tsv` are filed here, with a HOLDS
  line saying when to apply them.
- **Tracker:** 0x00C89BE0 split_unknown -> agree_descriptive. HOLDS' NF506 F3 line closes.
