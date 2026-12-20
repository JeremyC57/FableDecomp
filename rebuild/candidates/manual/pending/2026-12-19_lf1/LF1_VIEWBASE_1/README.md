# LF1_VIEWBASE_1: NDisplayView::CViewBase GetWorld / PeekWorld / PeekDisplayEngine / GetDisplayEngine define their PDB names, and CView3DThirdPerson::GetCamera calls PeekWorld

LF1 link-first hand kit (group 1, collisions). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/LF1_VIEWBASE_1.tsv`, `logs/edits.patch`). Built at d56a7fe1d4. Gated at d56a7fe1d4: `KIT_LF1_VIEWBASE_1_GATES_PASS` (`logs/land_check.log`).

**Rows (4).** 0x00640000 `?GetWorld@CViewBase@NDisplayView@@IAEAAVCWorld@@XZ` (was `?GetDisplayEngine@CViewBase@@QAEPAXXZ`), 0x00640010 `?PeekWorld@CViewBase@NDisplayView@@IBEABVCWorld@@XZ` (was `?GetDisplayEngine@CViewBase@@QAEPAXXZ`), 0x00640020 `?PeekDisplayEngine@CViewBase@NDisplayView@@IBEABVCDisplayEngine@@XZ` (was `?GetDisplayEngine@CViewBase@@QAEPAXXZ`), 0x00640030 `?GetDisplayEngine@CViewBase@NDisplayView@@IAEAAVCDisplayEngine@@XZ` (was `?GetDisplayEngine@CViewBase@@QAEPAXXZ`).

**Headers.** None changed (shared engine/CWorld.h and CMainGameComponent.h as at HEAD).

**Folded binder.** 0x0069E8F0 NDisplayView::CView3DThirdPerson::GetCamera now calls PeekWorld().GetCurrentRenderCamera(info) on the shared CWorld.h (RELOCATION_MATCH). Its test stand-in is CRenderWorldStandIn (header policy).
**Census residual.** POST_BUILD adds RESIDUAL_OK and the table delete for `?GetDisplayEngine@CViewBase@@QAEPAXXZ` (coordinator ruling (c)).
Ownership (main ruling 1): link_first ownership; only codex and in-flight addresses are refused. Resumed by LF5 after the 2026-12-19 stop (kit sources from rebuild/candidates/manual/wip/2026-12-19).

**Oracle names (4).** ORACLE_EDITS.tsv sets the auto-re-candidates name of 0x00640000 (`CViewBase::GetDisplayEngine` -> `NDisplayView::CViewBase::GetWorld`), 0x00640010 (`CViewBase::GetDisplayEngine` -> `NDisplayView::CViewBase::PeekWorld`), 0x00640020 (`CViewBase::GetDisplayEngine` -> `NDisplayView::CViewBase::PeekDisplayEngine`), 0x00640030 (`CViewBase::GetDisplayEngine` -> `NDisplayView::CViewBase::GetDisplayEngine`).

**Link items cleared (4).** 0x00640000, 0x00640010, 0x00640020, 0x00640030 (all C_strong): each stops defining the shared made-up CViewBase stand-in and defines its own PDB spelling; 0x0069E8F0 binds 0x00640010.

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (3).** 00640000 split_fixable -> agree_pdb; 00640010 agree_unverified -> agree_pdb; 00640020 split_fixable -> agree_pdb.

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: NDisplayView::CViewBase GetWorld / PeekWorld / PeekDisplayEngine / GetDisplayEngine define their PDB names, and CView3DThirdPerson::GetCamera calls PeekWorld, 4 rows, 3 tracker moves (LF1 kit LF1_VIEWBASE_1)`
- Body: `The four NDisplayView::CViewBase accessors 0x00640000..0x00640030 take their PDB names and CView3DThirdPerson::GetCamera 0x0069E8F0 binds PeekWorld. Built at d56a7fe1d4: 3 moves expected (agree_unverified -> agree_pdb, split_fixable -> agree_pdb).`
