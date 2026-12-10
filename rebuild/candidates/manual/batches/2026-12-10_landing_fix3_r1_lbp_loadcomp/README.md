# Landing fix3_r1 (2026-12-10, account A, agent FIX3): 0x00BE8920 CLandscapeBackgroundPatch::LoadCompressed, now byte-exact

The row was in the landed catalog but never byte-matched (DIFFER(328v365); full scan 2026-12-09). Re-authored on the shared headers with its PDB
leaf; new test. RELOCATION_MATCH PASS non-strict and strict.
- Callers 0x00BF8030 ProcessBackgroundLoading and 0x00BF84C0 ProcessLoadTask respell the callee only (RELOCATION_MATCH PASS non-strict, before and
  after; strict HEADER_POLICY before and after, from their own local class models, untouched; tests unchanged).
- Header: engine/CLandscapeBackgroundPatch.h, add-only default-off opt-in FABLE_RETAIL_LANDSCAPE_BACKGROUND_PATCH_LOAD (Load(CDataInputStream&,
  float, float) 0x00BE7D70 and LoadCompressed(CMemoryDataInputStream&, float, float) 0x00BE8920); ppid: PPID.txt.
- Table: delete `?Load@CLandscapeBackgroundPatch@@QAE_NAAVCDataInputStream@@MM@Z` -> 00be8920 (witness 00bf8030; it is the PDB name of
  0x00BE7D70); add it -> 00be7d70 (witness 00be8920); add `?LoadCompressed@...@@MM@Z` -> 00be8920 (witness 00bf8030; FableWin
  ProcessBackgroundLoading calls LoadCompressed at 02de2918). The three rows and the table land together.
- Left as is: the binding `?DAT_01436ea8@@3PAEA` keeps witness 00be8920 (no longer emitted by it; HEAD 00bf4130, 00bf4220, 00bdc510 still emit it).
  T3 nf314 0x00BF8C10 (binder 0x00BF8030, a ??_G call-shape port) is not touched by the callee respell and stays open.
- Debt: candidates/landscape_background_patch_compressed.h has no includer left. NAME_FIXES (not applied): the scratch buffer at 0x013CB498 is
  `?GScratchBuffer@@3VCScratchBuffer@@A` in both PDBs; landed rows spell g_ScratchBuffer (a family respell).
- Tracker: 00be7d70 unmeasured -> agree_pdb (the moved Load binding).
