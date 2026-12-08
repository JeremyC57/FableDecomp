# Run cam2 (NFB13): the camera-manager stand-in binders, ??_GCTrack, and NFB12's two held drafts

Serves account B's acctB_b12b14 leftovers (F-NFB12-1). Releases T3 nf295 (0x0069C2F0), nf314 (0x00697E20) and nf345 (0x00699970 / 0x00699A50
duplicate self); exact lines in T3_PULL.tsv.

## Rows (9, all ACCEPT, RELOCATION_MATCH non-strict at HEAD, after and new; tests PASS)
| row | change |
|---|---|
| 0x00698D10 PushProjectileWeaponMode | binder port: SetCameraMode, CCountedPointer ctor, CProjectileWeapon ctor (its self), GetDef (FableWin template, one PDB) |
| 0x00699970 PushLookAround | rebuilt on 0x00699A50's text: inline CRotateAround ctor (vtable ??_7CRotateAround replaces the data stand-in), DEFAULT_CAMERA_MODE_DEF, script test as the auto-inlined IsUsingScriptedCameraMode (retail 0x00697AE0, its COMDAT pk EQ) |
| 0x00698F50 PushSpecialCameraMode | binder port: Reset 0x0069C2F0, AllocMain 0x0084D270 (Ego_r + FableWin), anonymous-namespace sound helper |
| 0x0056BE00 CTCBoastUI::GlobalUpdate | binder port: CSnapToPoint ctor by its self, GetDef by the FableWin template |
| 0x0069E6E0 | self ?CTrack_scalar_deleting_destructor@@.. -> ??_GCTrack@NCameraModes@@UAEPAXI@Z (FableWin; Ego_r ??_E twin; slot 0 of 0x0125C50C, RTTI CTrack); model of landed ??_GCDead 0x0069E730 + the 0x0069DF80 CTrack. Strict MATCH |
| 0x00699A50 | self ?PushLookAround (duplicate) -> ?PushOrbitGame@CGameCameraManager@@QAEXXZ (Ego_r 0x006C0960 + FableWin 0x021F6E30; COrbitGame vtable; only caller EnterGame 0x007D34A0) |
| 0x007D34A0 CTCTavernGameCoinGolf::EnterGame | calls PushOrbitGame |
| 0x00697E20 SetCameraMode | NFB12 held draft, self -> ?SetCameraMode@CGameCameraManager@@QAEXV?$CCountedPointer@VCBase@NCameraModes@@@@@Z |
| 0x0069C2F0 Reset | NFB12 held draft, self -> ?Reset@?$CCountedPointer@VCBase@NCameraModes@@@@QAEXPAVCBase@NCameraModes@@@Z. Strict MATCH |

Strict: 2 MATCH (0x0069E6E0, 0x0069C2F0; HEAD 0, both LEAF_MISMATCH); the other 7 HEADER_POLICY exactly as at HEAD. **R-NFB11-3:** binder-only
ports landing non-strict; the camera-manager header reconciliation is its own unit. No header changes (no HEADERS/), no catalog flag changes.

## Model changes worth knowing
- 0x00699970 / 0x00699A50: CRotateAround / COrbitGame declare no destructor (retail ??_G 0x0069E750 / 0x0069E770 call ??1CBase 0x0056E0E0
  directly) and the row-local CBase declares the retail 24-slot vtable, so each TU's pick-any ??_G and vtable copies equal retail's
  (vtgate2 OK 24 slots, ??_G EQ 30; HEAD 0x00699A50 was GATE2 BAD with a 1-slot vtable).
- 0x0056BE00: ReleaseTemporary written `if (--count == 0) Destroy()` so its ~CDefPointer<const CCameraModeDef> copy is the 8-instruction form
  the TU-mates emit (SYMEQ.txt); the leaf is unchanged.

## Tables
- TABLE_CHANGES.tsv: 14 deletes, 5 adds (one line per pair, witnessed by a run row). Every line the run deletes or respells:
  SetPendingMode..UCCountedCameraMode, ??0CCountedCameraMode, g_DefaultCameraModeDef..UCCameraModeDefPointer, g_RotateAroundVTable,
  ??0CBase..ABUCCameraModeDefPointer, ?PushLookAround -> 0x00699A50, g_CameraModeDef, ??0CCameraModePointer(PAU), GetDef@CGameDefinitionManager
  ..UCCameraDefPointer, ??0CProjectileWeapon..ABUCCameraDefPointer, ?Reset@CCameraModePointer, ?AllocMain@CCameraBaseInit, ??0CSnapToPoint
  (PAV / PAVCThing), ?GetDef@CDefinitionManager@@QAE..VCCameraModeDef. Census: each named only by the run's own rows (sources + compiled
  HEAD objects of 0x00698E40 / 0x00698C30 / 0x0068D890 / 0x00699BF0).
- HAND_TABLE_CHANGES.tsv: rewitness ?SetCameraMode..UCCameraModePointer to 0x00698E40 (still emits it, F-NFB13-3); add ?PushLookAround ->
  0x00699970 witnessed by the landed 0x0068D890 (retail call 0x0068DAC2).
- evidence/SLOT_TABLE_CHANGES_1.tsv: the witness derive's HP26 slot lines (CCameraPointModeBase / CTrack / CRotateAround / COrbitGame slots).
- relabel.tsv: 0x00699A50 PushOrbitGame; 0x0069C2F0 module CCountedPointer<NCameraModes::CBase>.

## Gates (evidence/)
relsym 1 problem (0x0056BE00 _StandInSink, also at HEAD with a second one, D-NFB13-1); pk: no new NEQ (0x0056BE00's 3 NEQ as at HEAD);
SYMEQ of every gained ??_G / ??1; ppcheck 9 same; vtgate2 / vtmi OK on all 9 new objects; purity genuine x9; witness stage reproduced 16/16;
land_check pre stops only at the claim check; lcrest PASS with REL=nf295,nf314,nf345; after-table grade 9/9.

## Not pulled
nf313 0x0084E420 stays open: 0x00636E90 and 0x00879620 (made-up CCameraModeBase) still bind stand-ins.
