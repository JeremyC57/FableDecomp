# NF511 landing (2026-11-29): the lsp.c vorbis_ftoi Option S unit (L1) and 0x0049E740's datum read (P6)

The hand-back is in `pending/2026-11-29_nf511_handback/`, and rulings R511-1..7 are in BRIEF_NF_BATCH.md.
`2026-11-29_landing_nf511_p6/` is the same landing. 6 rows, 0 held; agree_pdb stays 31,903 (0 moves).

## L1 (this batch, 5 rows, one Option S unit)
- **Owner 0x00CA4570** `@vorbis_lsp_to_curve@32`: the TU's `vorbis_ftoi` goes from its own `(int)f` /QIfist copy to the shared
  `VORBIS_FTOI` body, external, inside the `extern "C"` block. The pk copy at 0x00CA3B10 goes NEQ -> EQ, and the owner's leaf is
  raw-equal.
- **Thin rows** (`kind` S): 0x00CA3B10 `_vorbis_ftoi@8`, and the three lookups 0x00CA3E50 / 0x00CA3EA0 / 0x00CA3F00.
- **Catalog:** the four thin rows take the owner's CompilerFlags character for character (`/O2 /Oy /W3 /O2 /Oy /QIfist`), applied
  before the lander. 0x00CA3B10's Module becomes libvorbis.
- **purity, HEAD v new:** only 0x00CA4570 moves, genuine -> retail_asm (R511-6). Its `// Retail-asm:` line cites the lsp.c copy's own
  0x00CA3B11 / 0x00CA3B15. 0x00CA3B10 stays retail_asm, and the lookups stay genuine.
- **The 0x00CA3B10 row driver retires (R511-7):**
  - With the driver kept, portable_twins_check gives `00ca3b10_vorbis_ftoi_driver.cpp vc71-row-dual LINK_FAIL` on the owner's lookup
    data (`_FROMdB2_LOOKUP`).
  - With it retired: 480 steps, and only the long-standing 00b98e10 failure remains.
  - `test_vorbis_ftoi.cpp` passes all its steps in both runs. It is now the helper's only dual-path coverage, since no row driver is
    left.

## The coordinator's checks (both batches)
- **Claim, locks and staleness:** NF511's claim was closed and its 7 locks were already released. orig/ (rows and tests) equals HEAD,
  and the payloads equal fresh recheck.py payloads as parsed JSON.
- **Lander:** L1 landed 5, held 0, `s_members` 4; P6 landed 1. Multi-target stays 21.
- **Symbols (llvm-nm):** `T _vorbis_ftoi@8` in the owner and the thin objects; `t` in both vorbisfile owners (0x00C8BB20, 0x00C8BEE0).
- **pk_all `--leaf`** from each row's own `// Leaf:` line: all 6 `# leaf` lines name the self. 0 NEQ.
- **s_unit_check:** expected 245; measured 245 checked, 0 failed, 0 unchecked (`s_unit_check.log`).
- **T3 and hash-keyed lists:** no line names any of the six. P6 gets one new datum_witnesses line, its hash recomputed with `row_sha1`.
- **Tracker** against the dump after HP17: 0 moves.
- **Re-witness** of the 6 rows: 5 RELOCATION_MATCH and 1 MATCH; 0 missing pairs; the control reproduces 12 of 12.
- **HOLDS:**
  - 0x00CA3B10's R509-1 line closes, and 0x013CAA28's route now names only 0x009A60D0.
  - New: CLHFile (R511-4), the 0x00693EF0 identity table (R511-1), and "destructor letters are header-lane work" (item 2's census).
