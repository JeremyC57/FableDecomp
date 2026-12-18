# MC1_CAMPOINT_1: the three missing NCameraModes::CCameraPointModeBase virtuals

Missing-code kit (MC1, phase 2). These are three referenced retail functions with no manifest row. All three sit in CCameraPointModeBase's
vtable 0x0124DDDC and in the derived camera-point mode vtables (inventory `real_code_referenced`, tracker `untracked`).

| address | bytes | row | grade |
|---|---:|---|---|
| 0x0084FDC0 | 221 | `Update` (slot 1): UpdateDesiredPos, then attract the go-to phase to it (weights 1, 2), or with CutInto set GoTo.Position directly; then look at the observed thing's camera focal position, or at pos + GetLookDirection() | RELOCATION_MATCH |
| 0x0084FEA0 | 236 | `OnInit` (slot 21): PeekTC the camera point's CTCCameraPointDefinitionBase. Copy CutInto / CutOutOf, the point's position and FOV / 360. Then either AddSubComponent(GetPhysicsMode(), false), or with CutInto set the camera FOV and SetSingleCut + SetCameraAngleChange(true) on the manager. Then OnInitLeaf | RELOCATION_MATCH |
| 0x0084FF90 | 108 | `GetPhysicsMode` (slot 26): `new CPhysicsLeaf<CPhysicsTargetModelGoTo, CPhysicsForceModelGotoOutsideSimple, CPhysicsCoordCartesian>(*this, GetCameraManager())` in a counted pointer | RELOCATION_MATCH |

- **Names**: every leaf spelling is in both the Ego_r.pdb and FableWin.pdb name sets: Ego_r 0x00850390 / 0x00850480 / 0x00850590, FableWin
  0x029D6470 / 0x029D6040 / 0x029D5F80.
- **Model**: the rows use the shared `engine/NCameraModes_CBase.h`, `NCameraModes_CPhysicsLeaf.h`, `CThing.h`, `CThingGameObject.h`,
  `NGraphicAppearance_CTCGraphicAppearance.h`, `CGameCameraManager.h` and `CTCCameraPointGeneralCase.h`. The opt-ins follow the landed
  CMoveOnCylinder::OnInit 0x0085C7D0, CRotateAround::Update 0x0087BD70 and CTrack::OnInitLeaf 0x0087B840.
  - CCameraPointModeBase has no shared header. Each row declares the same local class: the real Ego_r members 0x24 lower (CBase is 0xa4 in
    retail), as the landed GetDefaultFOV 0x0056E270 does.
  - The class's own virtuals are declared in retail slot order 24..29 (OnInitLeaf, OnDieLeaf, GetPhysicsMode, UpdateDesiredPos,
    IsTrackObservedThing, GetLookDirection), all public as the PDB spellings are (`U`).
- **0x0084FF90 was drafted on a local CBase model** (from the landed twin CFixedDolly::GetPhysicsMode 0x0087B770). It now uses the shared
  headers; the bytes are unchanged.
- **2 header edits** (FILES.tsv kind `replace`, with the HEAD sha1). Both add opt-ins that are off by default, and only kit rows turn them
  on. The gate measured 209 includers: 1 differs, and it is a kit row.
  - `engine/CTCCameraPointGeneralCase.h` `FABLE_RETAIL_CTCCAMERAPOINTDEFINITIONBASE_CUT_ACCESSORS`:
    - Inline `IsCutInto` / `IsCutOutOf` / `GetFOV` (Ego_r + FableWin `QBE` spellings; retail reads +0x0c / +0x0d / +0x10 in place).
    - `StatGetInterfaceType` (63) for PeekTC, unless SCRIPT_MODULE_SPLINE_UPDATE already declares it.
    - The default `float GetFOV()const;` declaration is kept in the `#else` branch.
  - `engine/CGameCameraManager.h`, inside the existing `FABLE_RETAIL_CGAMECAMERAMANAGER_SINGLECUT` block:
    - `FABLE_RETAIL_CGAMECAMERAMANAGER_SETCAMERAANGLECHANGE`: an inline `SetCameraAngleChange(bool)` (FableWin.pdb
      ?SetCameraAngleChange@CGameCameraManager@@QAEX_N@Z, debug 0x021FD840).
    - `..._SINGLECUT_FLAG_FIRST`: a second `SetSingleCut()` body, flag first, then the camera copy.
- **Beyond a ruling (for main): one inline with two bodies.**
  - FableWin's debug SetSingleCut (0x021FD860) stores `SingleCut = true` first, then copies Camera into OldCamera. Retail OnInit keeps that
    order (`mov [eax+0B0h],dl` before the `rep movsd` at 0x0084FF6A). The landed default body copies first.
  - Changing the default body passes all its includers by grade: 0x0084E110, 0x00878BE0 and 0x0085C7D0 stay RELOCATION_MATCH. But it
    fails the exact-text header equivalence on 6 landed rows outside the kit.
  - So the debug order sits behind a nested opt-in, and the default is untouched. A later sweep that rechecks the includers can make the
    debug order the only body.

## Gate notes
- Tracker: 3 expected moves (`-` -> agree_pdb), none outside EXPECTED_MOVES.
- Header policy: 0 gained warnings. The notes are the row-local CCameraPointModeBase (no shared header) and the test models.
- pk_all: EQ 4, NEQ 0, NOADDR 33 (unreached inline copies, unbooked: `logs/NOHOME_gained.txt`).
- Link: rows and definers both 0 LNK2005. vtgate2: no vftable (the TUs construct nothing).

## Landing
- Queue subject: `land: MC1_CAMPOINT_1, CCameraPointModeBase's Update, OnInit and GetPhysicsMode get manifest rows and byte-matching sources, 3 rows (missing-code kit MC1_CAMPOINT_1)`
- Body: `The camera-point mode base's three vtable-referenced virtuals had no manifest line. The rows are plain C++ on the shared camera-mode, thing and camera-manager headers, with add-only opt-ins: CTCCameraPointDefinitionBase's inline cut and FOV accessors, CGameCameraManager::SetCameraAngleChange, and SetSingleCut in FableWin's flag-first order. Result: 3 RELOCATION_MATCH, tests PASS, 3 expected tracker moves, 0 LNK2005.`
