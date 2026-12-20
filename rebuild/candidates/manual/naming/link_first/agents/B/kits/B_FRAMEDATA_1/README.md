# B_FRAMEDATA_1: 0x009FE440 becomes CGraphicInfoFrame::CFrameData::ResetTexture on the shared header, so FreeTextureMemory's call binds it

Account B link-first kit (B2, group 2: wrong binding, split_fixable). Built with `respell_batch.py prep / build --headers` (hand row
edits; `logs/B_FRAMEDATA_1.tsv`, `logs/HAND.tsv`, `logs/edits.patch`). Built at ff2ecc2124. Gated at ff2ecc2124: `KIT_B_FRAMEDATA_1_GATES_PASS` (`logs/land_check.log`).

**Problem.** Row 0x009FE460 (CGraphicInfoFrame::CFrameData::FreeTextureMemory) calls `?ResetTexture@CFrameData@CGraphicInfoFrame@@QAEXXZ`,
the PDB spelling the table binds at 0x009FE440. That row's self was a local-model stand-in (`?ResetTexture@CFrameData@@QAEXXZ`), so the
call resolved to the strong copy ~CFrameData (0x009FE6C0) defined (group 2, wrong binding; the earlier NF499 attempt was held on that
CONFLICT DEF).

**Rows (2).**
- 0x009FE440 (self respell): `?ResetTexture@CFrameData@CGraphicInfoFrame@@QAEXXZ` (Ego_r.pdb; symbol map P2) on engine/CGraphicInfoFrame.h
  (FABLE_RETAIL_CGRAPHICINFOFRAME_FREE, the setup of row 0x009FE460): `ManagedTexture.Release(); Frame.UnInitialise(); CurrentMipmapLevel = -1;
  TouchedMipmapLevel = 127;`, spelt inline and emitted through an explicit-instantiation address-of helper (scaffolding comment).
  RELOCATION_MATCH. The two out-of-line callees are declared by the new header opt-in below.
- 0x009FE6C0 (~CFrameData; owner of the old strong copy, out of band): its local definition of ResetTexture is now `inline` (same text,
  still expanded in the destructor). The row stays RELOCATION_MATCH; its object now emits ResetTexture as a pick-any COMDAT, comdat_cmp
  IDENTICAL to 0x009FE440's (HAND.tsv map-only line: the spelling is unchanged).

**Headers.** One guarded default-off add-only opt-in, `FABLE_RETAIL_CFRAMEDATA_RESETTEXTURE`, declarations only, no layout change:
`?UnInitialise@CGraphicFrame@@QAEXXZ` (0x00A00B90) in engine/CGraphicFrame.h's flat CGraphicFrame, and `?Release@CManagedTexture@@QAE_NXZ`
(0x00A69AD0) in engine/CManagedTexture.h (skipped when the UploadFrame or MIP_REDUCE_PASS29 opt-ins already declare it). Only 0x009FE440
turns it on; `--headers` re-proved the includers.

**Table.** No change (the PDB spelling is already bound at 0x009FE440).

**Link items cleared (1 address, group 2 wrong binding).** 0x009FE440.

**Home changes.** 0x009FE440 `CFrameData::ResetTexture`: rule-3 form (a) (inline in the row + address-of helper); copy retired:
0x009FE6C0's strong definition, now an inline whose pick-any copy is comdat_cmp IDENTICAL. REVIEW: B2's second inline+helper home form.

**Out-of-band rows touched.** 0x009FE6C0 (no pause file lists it).

**Moves (1).** 009fe440 split_fixable -> agree_pdb.

**Left.** 0 lines. (0x009FDBE0 CFrameData::Sizeof, the same binder's other item, is not in this kit: row 0x009FDC20's local model emits
the old self spelling `?Sizeof@CFrameData@@QAEJXZ`, an orphan once it leaves the table; it needs 0x009FDC20 rebuilt on the shared header.)

## Landing
- Queue subject: `land: 0x009FE440 becomes CGraphicInfoFrame::CFrameData::ResetTexture on the shared header, so FreeTextureMemory's call binds it, 2 rows, 1 tracker move (B kit B_FRAMEDATA_1)`
- Body: `Link-first group 2 (account B, B2): the self of 0x009FE440 was a local stand-in, so 0x009FE460's PDB-spelt call resolved to ~CFrameData's strong copy. The row now emits the Ego_r spelling on engine/CGraphicInfoFrame.h through an address-of helper (inline body; its callees declared by a guarded opt-in in CGraphicFrame.h / CManagedTexture.h), and ~CFrameData 0x009FE6C0 spells its ResetTexture inline (pick-any copy IDENTICAL). Built at ff2ecc2124: 1 move expected.`
