# B_FRAMEDATA_2: 0x009FDBE0 becomes CGraphicInfoFrame::CFrameData::Sizeof on the shared header, and StopLoading (0x009FDC20) moves onto the header so it stops emitting the old stand-in spelling

Account B link-first kit (B2, group 2: wrong binding, split_fixable). Built with `respell_batch.py prep / build --headers` (hand row
edits; `logs/B_FRAMEDATA_2.tsv`, `logs/edits.patch`). Built at 74ca15ec99. Gated at 74ca15ec99: `KIT_B_FRAMEDATA_2_GATES_PASS` (`logs/land_check.log`).

**Problem.** Row 0x009FE460 (CGraphicInfoFrame::CFrameData::FreeTextureMemory) calls `?Sizeof@CFrameData@CGraphicInfoFrame@@QBEKXZ`, the
PDB spelling the table binds at 0x009FDBE0, but that row's self was a local-model stand-in (`?Sizeof@CFrameData@@QAEJXZ`), so the call
resolved to FreeTextureMemory's own pick-any copy of the header inline (group 2, wrong binding). The second B_FRAMEDATA unit: in
B_FRAMEDATA_1's first gate the respell stopped at step 3d because row 0x009FDC20 (StopLoading), a local model, still emitted the old
spelling (an orphan once it leaves the table).

**Rows (2).**
- 0x009FDBE0 (self respell): `?Sizeof@CFrameData@CGraphicInfoFrame@@QBEKXZ` (Ego_r.pdb + FableWin.pdb; symbol map P1). The body is the
  header's inline `CFrameData::Sizeof` (engine/CGraphicInfoFrame.h, FABLE_RETAIL_CGRAPHICINFOFRAME_FREE: sizeof 0x44 + CGraphicFrame::Sizeof
  + LoadingManagedTexture +0x28 when valid), emitted through an explicit-instantiation address-of helper (scaffolding comment), the setup
  of row 0x009FE460. RELOCATION_MATCH; its COMDAT is comdat_cmp IDENTICAL to 0x009FE460's and 0x009FDC20's pick-any copies.
- 0x009FDC20 (self respell, rebuilt on the header; in band, not on B_LIST): `?StopLoading@CFrameData@CGraphicInfoFrame@@QAE_NXZ` (Ego_r.pdb + FableWin.pdb;
  symbol map). The local CFrameData / CManagedTexture / count-block stand-ins give way to engine/CGraphicInfoFrame.h with the setup of the
  landed UploadFrame 0x009FF220 plus engine/CBankFileAsyncData.h (IsFinished): `FileData.ReleaseData()` is the inlined count-block release,
  `LoadingManagedTexture.Release()`, then `SetResourceSize(Sizeof())`. RELOCATION_MATCH. Its object now emits the PDB Sizeof as a pick-any
  copy IDENTICAL to the home's, and no longer the old stand-in spelling.

**Headers.** engine/CGraphicInfoFrame.h: one guarded default-off add-only opt-in, `FABLE_RETAIL_CFRAMEDATA_STOPLOADING`, the declaration
of `CFrameData::StopLoading` (0x009FDC20) in the FREE branch; no layout change. Only 0x009FDC20 turns it on.

**Table.** One add: `?StopLoading@CFrameData@CGraphicInfoFrame@@QAE_NXZ` at 0x009FDC20 (its new self; the Sizeof spelling was already bound). The old selves leave with the respells.

**Link items cleared (1 address, group 2 wrong binding).** 0x009FDBE0.

**Home changes.** 0x009FDBE0 `CFrameData::Sizeof`: rule-3 form (b) (the header's inline body + address-of helper); no copy retired (the
pick-any copies of 0x009FE460 and 0x009FDC20 are IDENTICAL).

**Rows touched that are in band, not on B_LIST.** 0x009FDC20 (no pause file lists it; self respell onto the header).

**Moves.** See EXPECTED_MOVES.tsv.

**Left.** 0 lines.

## Landing
- Queue subject: `land: 0x009FDBE0 becomes CGraphicInfoFrame::CFrameData::Sizeof on the shared header and StopLoading 0x009FDC20 moves onto the header, so FreeTextureMemory's Sizeof call binds its home, 2 rows (B kit B_FRAMEDATA_2)`
- Body: `Link-first group 2 (account B, B2): 0x009FDBE0's self was a local stand-in, so 0x009FE460's PDB-spelt Sizeof call resolved to its own pick-any copy. The row now emits the Ego_r spelling from engine/CGraphicInfoFrame.h's inline through an address-of helper; StopLoading 0x009FDC20 is rebuilt on the same header (opt-in declaration FABLE_RETAIL_CFRAMEDATA_STOPLOADING) with its PDB self, so no object emits the old stand-in spelling. Built at 74ca15ec99.`
