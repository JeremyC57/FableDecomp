# NF504 i2 landing (2026-11-29): 0x00AF0710 CCountedPointer<NParticleEngine::CParticleSystem>::DeleteData, a registered best guess

- The self `?DeleteData@?$CCountedPointer@VCParticleSystem@NParticleEngine@@@@SIXPAX@Z` replaces the stand-in `DeleteViaVtable0`.
- **R504-6, one source:** FableWin particle_emitter.obj 96 has the decorated name. Ego_r has only the proc string at the matching
  object-order slot. So it is registered in descriptive_names.tsv (`one-source:fablewin-pdb`), to be proven when an agree_pdb member of
  the same instantiation binds the address.
- **Census:**
  - The old spelling's census is scoped by type (R504-5).
  - The new name's is not: it has no target but 0x00AF0710 in self_symbols or the table.
- **Tracker:** 0 moves. The address stays split_pdb_multi, because 0x00AEEF40 binds `?DeleteData@?$CCountedPointer@VCGuiVarTransferBase@@@@SIXPAX@Z`
  there (an identical folded body). That is a fold question, and the fold tool is spent (R503-4), so it stays open.
- Catalog: relabelled to CCountedPointer<NParticleEngine::CParticleSystem>::DeleteData.
