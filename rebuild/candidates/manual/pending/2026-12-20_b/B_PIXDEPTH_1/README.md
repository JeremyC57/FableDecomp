# B_PIXDEPTH_1: CPixelFormat::GetByteColourDepth (0x009E3800) takes its PDB spelling as the home of the header inline and reads GD3DFormats, so its PDB-spelt callers bind it

Account B link-first kit (B2, group 2: wrong binding, split_fixable). Built with `respell_batch.py prep / build --headers` (hand row
edits; `logs/B_PIXDEPTH_1.tsv`, `logs/edits.patch`). Built at e78f21ef10. Gated at d5f749924b: `KIT_B_PIXDEPTH_1_GATES_PASS` (`logs/land_check.log`).
The leaf is proven by the R-B2-1 data-addend leafeq route (A, 6549b2ae79), using DATA_ADDEND.tsv.

**Problem.** Row 0x009E3800 defined a stand-in self, `?CPixelFormat_GetByteColourDepth@@YIKPAVCPixelFormat@@@Z`: a __fastcall free
function reading an invented global `?g_pixFmtTable@@3PAUPixFmtEntry@@A`. Its callers spell the PDB member
`?GetByteColourDepth@CPixelFormat@@QBEKXZ` (Ego_r.pdb + FableWin.pdb, symbol map P2): CEngineLandscapeRenderer::BuildBlendingTables
0x00B67294 and the CTexture rows 0x009F31C0 and others. The converter rows emit that member as pick-any copies of the header inline.

**Row (1, on B_LIST).**
- 0x009E3800 (self respell): `?GetByteColourDepth@CPixelFormat@@QBEKXZ` on engine/CPixelFormat.h.
- The body is the header's inline (FABLE_RETAIL_CPIXELFORMAT_CONVERT): `GD3DFormats[FormatIndex].BitDepth / 8`.
- Home form (b): an address-of scaffolding helper emits the inline as this row's pick-any COMDAT. The row grades RELOCATION_MATCH,
  with pk_all NEQ 0.
- The behaviour test now calls the header member on a four-entry GD3DFormats. It previously exercised its own copy of the stand-in.

**Data relocation (DATA_ADDEND.tsv).** The leaf's one data relocation changes spelling and addend together:
- At HEAD it reads `?g_pixFmtTable@@3PAUPixFmtEntry@@A` + 0, which reloc_bindings binds to 0x0129BA48 (witness 0x009E3800).
- The new body reads `?GD3DFormats@@3QBVCD3DFormatInfo@@B` + 8, the BitDepth member at offset 8 of the 36-byte record. reloc_bindings
  binds GD3DFormats to 0x0129BA40 (witness 0x009E3640).
- 0x0129BA48 + 0 = 0x0129BA40 + 8: the same retail byte. Every other byte is equal, and the step-4 grade is unchanged (RELOCATION_MATCH
  before and after).
- **New symbol's PDB evidence.** `?GD3DFormats@@3QBVCD3DFormatInfo@@B` is spelt in Ego_r.pdb, FableWin.pdb and Ego_d.pdb (carved
  PUB32, `ghidra_out/egod_carved_names.tsv`). engine/CD3DFormatInfo.h declares it as `extern const CD3DFormatInfo GD3DFormats[]`, with
  the 36-byte record (D3DFormat, PFType, BitDepth +8, ...). It is already landed at 0x0129BA40 in reloc_bindings and in the
  CDisplayManager rows 0x009BE610 / 0x009BE6C0 / 0x009BE750.

**Headers.** None changed.

**Table.** The `?g_pixFmtTable@@3PAUPixFmtEntry@@A` line loses its only binder (TABLE_CHANGES.tsv). The stand-in self has no table line.

**Link items cleared (1, group 2 wrong binding).** 0x009E3800.

**Moves (1, expected).** 009e3800 split_fixable -> agree_pdb (EXPECTED_MOVES.tsv). Built by hand: respell_batch cannot prove the addend change, so it left the line; the staged files, OWNERS, LEAFEQ, SELF_SYMBOLS, RENAME(D) and DATA_ADDEND are written for this one row.

**Home changes.** 0x009E3800 becomes the pick-any home of the header inline (form (b)). REVIEW: address-of helper.

**Ownership.** Account B link-first (B_LIST group 2), producer B2 (successor B2b). The row was held on R-B2-1 and released by main
after A's 6549b2ae79.

## Landing
- Queue subject: `land: CPixelFormat::GetByteColourDepth takes its PDB spelling as the home of the header inline and reads GD3DFormats, 1 row (B2 kit B_PIXDEPTH_1)`
- Body: `Link-first group 2 (account B, B2): the row was a __fastcall stand-in over an invented table while its callers spelt the PDB member. The row now emits the header inline through an address-of helper; its one data relocation moves from g_pixFmtTable+0 to GD3DFormats+8, the same retail byte 0x0129BA48 (DATA_ADDEND.tsv, R-B2-1 route). Built at e78f21ef10.`
