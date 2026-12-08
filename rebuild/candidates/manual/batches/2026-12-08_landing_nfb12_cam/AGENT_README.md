# cam (NFB12) -- account B's acctB_b12b14 name fixes (NAME_FIXES_QUEUE 14439-14449): the camera-mode selves and bindings around B's 0x0069A2A0

Serves B's queued `acctB_b12b14` (B's record `batches/2026-12-08_landing_acctB_b12b14/`, NAME_FIXES_0069a2a0.tsv, 11 lines). B's landed
0x0069A2A0 CGameCameraManager::UpdateTransitions is not edited. Built against `$A/base` = wt_BEH69 with every newer main-checkout file
(src / tests / include / oracles / manifest, catalog, UNMATCHED / claims / T3 tables) laid over it, so B's row and headers are present.
orig/ equals the main checkout (land_check stale: OK, 20 files). Tests unchanged (standalone HEAD tests). No header changed: every opt-in is an
existing macro (no HEADER_REQUESTS line; CCountedPointer.h untouched).

## Rows (10 land; 2 held)
| row | was | now | how |
|---|---|---|---|
| 0x0069A990 ResetCamera | calls `?RefreshMode@..QAEXXZ` | calls `?UpdateTransitions@CGameCameraManager@@AAEXXZ` | rename in the row-local model (private) |
| 0x0069B790 Update | calls `?UpdateMode@..QAEXXZ` | same | rename in the row-local model (private) |
| 0x0069E3D0 | `?OnCreate@CCombatSequence_WillLightning@@QAEXXZ` | `?SwitchIntoScriptedControl@CGameCameraManager@@AAEXXZ` (FableWin 0x022002F0, one PDB) | ported: 0x0069A2A0's header set (CGameCameraManager.h FULL + SCRIPTEDCONTROL + UPDATETRANSITIONS, NCameraModes_CScriptedControl.h, CCountedPointer RESET_NOINLINE) |
| 0x0069E460 | made-up `SetTrackFirstCamPointMode` | `?SwitchIntoTrackMode@CGameCameraManager@@AAEXXZ` (FableWin 0x02200850, one PDB) | ported: same set + 0x0069A2A0's row-local CCameraPointModeBase / CTrack |
| 0x0069E5D0 | made-up `SetSnapToFirstCamPointMode` | `?SwitchIntoFixedPointMode@CGameCameraManager@@AAEXXZ` (FableWin 0x022018C0, one PDB) | ported, as 0x0069E460 with CSnapToPoint |
| 0x0069E730 | `?CDead_scalar_deleting_destructor@@YIPAXPAUCDead@@HI@Z` | `??_GCDead@NCameraModes@@UAEPAXI@Z` (Ego_r + FableWin) | ported: NCameraModes_CBase.h CYLINDER + row-local CCameraPointModeBase / CDead; CDead declares no destructor (see below); TU-internal scaffolding `new CDead` emits the vtable (0x00413480 precedent) |
| 0x0087B6F0 | `?OnInitLeaf@CFixedDolly@@QAEXXZ` | `?OnInitLeaf@CFixedDolly@NCameraModes@@UAEXXZ` (Ego_r + FableWin; vtable 0x0125C48C slot 24) | self respell in the row-local model (namespace + virtual; nothing constructed, no vtable emitted) |
| 0x0087BD20 | `?UpdateDesiredPos@CDead@@QAEXH@Z` | `?UpdateDesiredPos@CDead@NCameraModes@@UAEXAAVC3DVector@@@Z` (Ego_r + FableWin; slot 27) | ported onto the CDead model; empty body (`ret 4`) |
| 0x0069DF80 | `??0CTrack@..@@QAE@PAV..PBV..PBVCThing@@@Z` | `??0CTrack@NCameraModes@@QAE@AAVCGameCameraManager@@ABV?$CDefPointer@$$CBVCCameraModeDef@@@@ABVCThing@@@Z` (FableWin, one PDB) | ported: CIntelligentPointer.h + NCameraModes_CBase.h; the CBase ctor now binds its PDB self |
| 0x0056E330 | `??0CSnapToPoint@..PAV..PBV..PBV` | `??0CSnapToPoint@NCameraModes@@QAE@AAV..ABV?$CDefPointer@$$CBV..ABVCThing@@@Z` (Ego_r + FableWin) | ported, as 0x0069DF80 |
| 0x00697E20 SetCameraMode | `..QAEXU?$CModePointer@..@@@Z` | `?SetCameraMode@CGameCameraManager@@QAEXV?$CCountedPointer@VCBase@NCameraModes@@@@@Z` (Ego_r + FableWin) | **held** (rows_held.txt, draft held/): T3 nf314 names the row (its stand-in binders 0x00698D10 / 0x00699970 are not ported) |
| 0x0069C2F0 Reset | `?Reset@CCountedPointer_0056c0f0@@QAEXPAX@Z` | `?Reset@?$CCountedPointer@VCBase@NCameraModes@@@@QAEXPAVCBase@NCameraModes@@@Z` (Ego_r + FableWin) | **held**: T3 nf295 (stand-in binder 0x00698F50 CCameraModePointer not ported) |

The two held drafts grade RELOCATION_MATCH (0x00697E20 on engine/CCountedPointer.h with DELETEDATA_DECL_ONLY; 0x0069C2F0 the 0x00436CC0
explicit-instantiation form, strict PASS) and land once a run ports 0x00698D10 / 0x00699970 / 0x00698F50 (then T3_PULL nf314 / nf295).
Both callees are already bound by their PDB spellings elsewhere (0x006987A0, 0x00698840, 0x0069A2A0), so the 10 rows do not need them.

Model choices proven from retail bytes (same-TU classes are row-local: no engine header models CCameraPointModeBase / CTrack / CSnapToPoint / CDead):
- ~CDead is implicit: retail ??_GCDead 0x0069E730 calls 0x0056E2D0 (??1CCameraPointModeBase) with no CDead vtable store. A user-declared
  `virtual ~CDead() {}` compiles to an out-of-line `??1CDead` (`mov [ecx],??_7CDead ; jmp ??1CCameraPointModeBase`) that ??_G calls.
- ~CSnapToPoint is user-declared inline empty (retail ??_G 0x0056E3E0 stores 0x0124DE5C first; the landed 0x0056E3E0 model); ~CTrack is
  implicit (??_G 0x0069E6E0 = 0x0069E730's shape).
- The ctor rows emit the CTrack / CSnapToPoint vtables (pick-any COMDATs), so their models carry retail's overrides: CSnapToPoint OnInitLeaf
  (slot 24 0x00850700), CTrack OnInitLeaf / OnDieLeaf (24 / 25) and the new slot 30 GoBehindPlayer(float) (Ego_r + FableWin publics).

## Tables
- TABLE_CHANGES.tsv: 9 deletes (RefreshMode, UpdateMode, the 0x0069E3D0 made-up SetCameraMode / Reset / CCameraMode_0069dfe0 ctor /
  g_cameraDescriptor, the stand-in CTrack / CSnapToPoint ctor spellings, the pointer-parameter CBase ctor) + 1 add
  (`?UpdateTransitions@CGameCameraManager@@AAEXXZ 0069a2a0`, witness 0x0069A990). Census before each delete: no other landed source names it.
- HAND_TABLE_CHANGES.tsv: 2 rewitness lines (out-of-run witnesses): `?Destroy_0056c0f0@@YIXPAX@Z` -> 0x00636E90, `?g_CameraModeDef@@..` -> 0x00699A50
  (0x0069E460 no longer emits them; both still used there).
- SELF_SYMBOLS.tsv: 8 selves. relabel.tsv: 4 catalog labels (the SwitchInto trio, NCameraModes::CFixedDolly).
- Witness stage: 0 missing pairs, 0 add lines. It derives 27 HP26 slot adds (x/wit_cam/derive/SLOT_TABLE_CHANGES_1.tsv copied to
  evidence/): the vtables the ctor / ??_G rows emit (HEAD emitted them too, with v00 placeholder slots). Not in TABLE_CHANGES; land_check post derives them.

## Gates (evidence/)
- Grades (vland --recheck-landed, `$A/base` tables): non-strict RELOCATION_MATCH x9 + MATCH x1 (0x0087BD20), as HEAD. Strict: 6 now pass
  (HEAD: 0 of 10; 0x0069A990 / 0x0069B790 / 0x0087B6F0 stay HEADER_POLICY, unchanged row-local models). After sandbox (GRADE_after_*): same.
- relsym 0 problems. pk_all: no new NEQ (gained EQ: SwitchInto* copies, ??1 / ??_G CCameraPointModeBase, CIntelligentPointer ctor, ??_GCSnapToPoint).
- symeq of the gained ??_GCDead v B's landed 0x0069A2A0 object (compiled from main): equal modulo one relocation, B's `??1CDead@NCameraModes@@UAE@XZ`
  (defined nowhere) v ours `??1CCameraPointModeBase@NCameraModes@@MAE@XZ` (retail's 0x0056E2D0) -> R-NFB12-3. SwitchInto* copies equal B's modulo
  the anonymous-namespace hash of DEFAULT_CAMERA_MODE_DEF.
- vtgate2 / vtmi: OK x10 against the after tables (VTGATE2_after.txt; against `$A/base` tables 0x0069E730 reads BAD only because slot 27's
  target 0x0087BD20 still has its old self there). ppcheck 10 same. purity genuine x10.
- Tracker (trkrun2, fresh baseline): 9 moves (EXPECTED_MOVES.tsv), incl. B's 0x0069A2A0 split_fixable -> agree_pdb.
- land_check pre stops only at the claim line; lcrest PASS (after the git shim's ls-files was made to follow the sandbox's symlinks).

## Not done here
- R3 debt 0x0069A2A0 v 0x0069E2E0 (strong getters in both): needs a B-row edit either way -> R-NFB12-2.
- Stand-in binders 0x00698D10 / 0x00699970 / 0x00698F50 / 0x0056BE00 (deep row-local models; T3 nf314 / nf295) and the 0x0069E6E0 self
  `?CTrack_scalar_deleting_destructor@@..` (??_GCTrack, FableWin): a follow-up port run.
- The catalog Name of the 4 respelt self rows keeps the old label (vland's non-blocking STANDIN_LEAF warn); relabel.tsv covers functions.tsv.
