# Landing def75_rn741 (2026-12-09, account A, agent DEF75)

Two rows, selves unchanged, bytes unchanged: 0x0069E980 and 0x00435530. The made-up `g_RenderFrame_013b7d70` becomes the two-PDB `GWorldFrame`
(`?GWorldFrame@@3KA`, 0x013B7D70) in both rows and both tests. This answers RN74-1:
- 0x013B7D70 is GWorldFrame; GRenderFrame is 0x013B7D6C (already bound there by 0x00417001). Both PDBs place GRenderFrame 4 bytes below
  GWorldFrame (Ego_r 0003:477364 / 477368, FableWin 0004:508996 / 509000), matching retail; in both PDB builds CDisplayEngine::DoRender
  holds GWorldFrame's address, never GRenderFrame's (evidence/PDB_BUILD_USERS.txt).
- Naming-queue line 12517 (`?GRenderFrame@@3KA` at 0x013B7D70) is refuted by that evidence.
- Table: 1 delete (`?g_RenderFrame_013b7d70@@3KA`, no other code user). Tracker: 013b7d70 split_fixable -> agree_pdb.
- Inherited from HEAD: 0x00435530's two NEQ copies (0x00434740, 0x00436D60) and purity retail_asm.
- Inferred, not proven: that the PDB builds' own CView3DBase::Render reads GWorldFrame (not scanned).
