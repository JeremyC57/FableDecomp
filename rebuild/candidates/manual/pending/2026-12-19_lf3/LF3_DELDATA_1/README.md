# LF3_DELDATA_1: six CCountedPointer<T>::DeleteData deleters define their PDB names instead of the shared AutoTinyVirtualObject stand-in

LF3 link-first hand kit (group 1, collisions). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/LF3_DELDATA_1.tsv`, `logs/edits.patch`). Built at a37853013f. Gated at a37853013f: `KIT_LF3_DELDATA_1_GATES_PASS` (`logs/land_check.log`).

**Rows (6).** 0x00A99FD0 `?DeleteData@?$CCountedPointer@VCChunkedFileSuperChunk@@@@SIXPAX@Z` (was `?DeleteData@@YIXPAUAutoTinyVirtualObject@@@Z`), 0x00A99FE0 `?DeleteData@?$CCountedPointer@VC3DAnimFileRootChunk@@@@SIXPAX@Z` (was `?DeleteData@@YIXPAUAutoTinyVirtualObject@@@Z`), 0x00A9A000 `?DeleteData@?$CCountedPointer@VC3DAnimFile@@@@SIXPAX@Z` (was `?DeleteData@@YIXPAUAutoTinyVirtualObject@@@Z`), 0x00A9CB20 `?DeleteData@?$CCountedPointer@VC3DMeshFileRootChunk@@@@SIXPAX@Z` (was `?DeleteData@@YIXPAUAutoTinyVirtualObject@@@Z`), 0x00A9CB50 `?DeleteData@?$CCountedPointer@VC3DMeshFile@@@@SIXPAX@Z` (was `?DeleteData@@YIXPAUAutoTinyVirtualObject@@@Z`), 0x00B94F90 `?DeleteData@?$CCountedPointer@VCEngineSceneGrid@@@@SIXPAX@Z` (was `?DeleteData@@YIXPAUAutoTinyVirtualObject@@@Z`).

**Headers.** No header change. Each row is the explicit instantiation `template void FABLE_FASTCALL CCountedPointer<T>::DeleteData(void*);` on the shared engine/CCountedPointer.h, with T from its shared header (CChunkedFileSuperChunk, C3DAnimFileRootChunk, C3DAnimFile, C3DMeshFileRootChunk, C3DMeshFile); CEngineSceneGrid has no shared header, so that row declares only the polymorphic root the deleter needs (`class CEngineSceneGrid { public: virtual ~CEngineSceneGrid(); };`).

**Names.** Each spelling is in FableWin.pdb only (one PDB name set: used as proven, owner 2026-11-30; no descriptive line), and each is the spelling the landed caller that builds the counted pointer binds at the address. Same form as the landed CCountedPointer<CFontDataBank>::DeleteData 0x009E2960.
**Catalog.** 0x00A99FE0, 0x00A9CB20 and 0x00B94F90 carried the catalog stand-ins `_global::DeleteViaVtable0_<addr>`; MANIFEST_RELABEL.tsv relabels them CCountedPointer<T>::DeleteData (hand lines).
**Left out.** 0x0098BA10, 0x00A110D0 and 0x00ACF440 also define their DeleteData spellings, but landed caller units 0x0098B860 / 0x00A2E9A0 / 0x00ACD5A0 emit DIFFERENT pick-any copies of the same symbols (the gate's strong-definition pre-check); they wait for a shared-header body or Option S thin rows.
**Ownership.** Private hport/reserved copy refuses only Codex and in-flight addresses (link_first ownership, main 2026-12-19).

**Link items cleared (6).** the six rows 0x00A99FD0, 0x00A99FE0, 0x00A9A000, 0x00A9CB20, 0x00A9CB50, 0x00B94F90 stop defining the shared stand-in `?DeleteData@@YIXPAUAutoTinyVirtualObject@@@Z` (17 rows, a strong duplicate, group 1) and each defines the spelling its landed caller binds (the callers' group-4 spellings resolve).

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (6).** 00a99fd0 split_fixable -> agree_pdb; 00a99fe0 split_fixable -> agree_pdb; 00a9a000 split_fixable -> agree_pdb; 00a9cb20 split_fixable -> agree_pdb; 00a9cb50 split_fixable -> agree_pdb; 00b94f90 split_fixable -> agree_pdb.

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: six CCountedPointer<T>::DeleteData deleters define their PDB names instead of the shared AutoTinyVirtualObject stand-in, 6 rows, 6 tracker moves (LF3 kit LF3_DELDATA_1)`
- Body: `Link-first group 1: six deleters 0x00A99FD0..0x00B94F90 shared ?DeleteData@@YIXPAUAutoTinyVirtualObject@@@Z; each is now the explicit instantiation CCountedPointer<T>::DeleteData (FableWin.pdb, the spelling its landed caller binds) for T = CChunkedFileSuperChunk, C3DAnimFileRootChunk, C3DAnimFile, C3DMeshFileRootChunk, C3DMeshFile, CEngineSceneGrid. Built at a37853013f: 6 tracker moves expected (EXPECTED_MOVES.tsv).`
