# LF3_MESHLIST_1: four vertex-list getters (C3DMeshFileGroupChunk, C3DMeshFileVerticesChunk, C3DGroup2) define their PDB names instead of two shared stand-ins

LF3 link-first hand kit (group 1, collisions). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/LF3_MESHLIST_1.tsv`, `logs/edits.patch`). Built at 7db9e36a24. Gated at 7db9e36a24: `KIT_LF3_MESHLIST_1_GATES_PASS` (`logs/land_check.log`).

**Rows (4).** 0x00ABC370 `?GetList@C3DMeshFileGroupChunk@@QBEPBVC3DVertexBlend2@@XZ` (was `?GetList@C3DMeshFileGroupChunk@@QAEPAXXZ`), 0x00ABC420 `?GetList@C3DMeshFileVerticesChunk@@QBEPBVC3DVertex2@@XZ` (was `?GetList@C3DMeshFileGroupChunk@@QAEPAXXZ`), 0x00AC4080 `?GetVertexBlends@C3DGroup2@@QAEPAVC3DVertexBlend2@@XZ` (was `?GetList@GroupChunk8@@QAEPAXXZ`), 0x00AC40A0 `?PeekVertexBlends@C3DGroup2@@QBEPBVC3DVertexBlend2@@XZ` (was `?GetList@GroupChunk8@@QAEPAXXZ`).

**Headers.** Guarded add-only opt-in `FABLE_RETAIL_C3DGROUP2_VERTEXBLENDS` in rebuild/include/engine/C3DGroup2.h (two declarations, no layout change, no access specifier). C3DMeshFileGroupChunk::GetList and C3DMeshFileVerticesChunk::GetList were already declared (FABLE_RETAIL_C3DMESHFILEGROUPCHUNK_ACCESSORS, FABLE_RETAIL_C3DPRIMITIVE2_LOADER).

**Rows.** Each old row modelled the class locally (`struct Vec8/Vec32`, `GroupChunk8`); each is now the member body on the shared header, written through a reference to the CArray (`const CArray<T>& list = ...; return list.size() > 0 ? list.begin() : (T*)&list;`), the only spelling of the four tried that gives retail's `lea eax,[ecx+N]` before the loads.
**Ownership.** Private hport/reserved copy refuses only Codex and in-flight addresses (link_first ownership, main 2026-12-19).

**Link items cleared (4).** 0x00ABC370 and 0x00ABC420 stop defining `?GetList@C3DMeshFileGroupChunk@@QAEPAXXZ`, 0x00AC4080 and 0x00AC40A0 stop defining `?GetList@GroupChunk8@@QAEPAXXZ` (two strong duplicates, group 1); each now defines the spelling its landed caller binds.

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (4).** 00abc370 split_fixable -> agree_pdb; 00abc420 split_fixable -> agree_pdb; 00ac4080 split_fixable -> agree_pdb; 00ac40a0 split_fixable -> agree_pdb.

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: four vertex-list getters (C3DMeshFileGroupChunk, C3DMeshFileVerticesChunk, C3DGroup2) define their PDB names instead of two shared stand-ins, 4 rows, 4 tracker moves (LF3 kit LF3_MESHLIST_1)`
- Body: `Link-first group 1: 0x00ABC370/0x00ABC420 shared ?GetList@C3DMeshFileGroupChunk@@QAEPAXXZ and 0x00AC4080/0x00AC40A0 shared ?GetList@GroupChunk8@@QAEPAXXZ; they now define C3DMeshFileGroupChunk::GetList const, C3DMeshFileVerticesChunk::GetList const and C3DGroup2::GetVertexBlends/PeekVertexBlends (Ego_r/FableWin, the spellings their landed callers bind) on the shared headers (guarded opt-in FABLE_RETAIL_C3DGROUP2_VERTEXBLENDS). Built at 7db9e36a24: 4 tracker moves expected (EXPECTED_MOVES.tsv).`
