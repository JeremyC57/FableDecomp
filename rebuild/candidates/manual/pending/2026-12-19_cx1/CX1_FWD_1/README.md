# CX1_FWD_1: three pad forwarders (CPlayerGui::GetPerceivedThings, CThingPhysical::ApplyAcceleration, CGameScriptInterface::StartLetterBox) and CDisplayEngine::StartLetterBoxMode define their PDB names

CX1 link-first hand kit (group 1, collisions). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/CX1_FWD_1.tsv`, `logs/edits.patch`). Built at 0ccea307c0. Gated at 0ccea307c0: `KIT_CX1_FWD_1_GATES_PASS` (`logs/land_check.log`).

**Rows (4).** 0x00437910 `?GetPerceivedThings@CPlayerGui@@QAEXAAV?$vector@PBVCThing@@V?$allocator@PBVCThing@@@std@@@std@@@Z` (was `?Run_0064d3a5@Sub@@QAEXXZ`), 0x006A4DC0 `?ApplyAcceleration@CThingPhysical@@QAEXABVC3DVector@@@Z` (was `?Run_006b0210@Sub@@QAEXXZ`), 0x006E7280 `?StartLetterBox@CGameScriptInterface@@IAEXMMM@Z` (was `?Run_00434ba0@Sub@@QAEXXZ`), 0x00434BA0 `?StartLetterBoxMode@CDisplayEngine@@QAEXMMM@Z` (was `?StartLetterBoxMode@CDisplayEngine_Methods@@QAEXMMM@Z`).

**Headers.** Four guarded add-only opt-ins, declarations only, off by default: FABLE_RETAIL_CPLAYERGUI_GETPERCEIVEDTHINGS (engine/CPlayerGui.h), FABLE_RETAIL_CTHINGPHYSICAL_APPLYACCELERATION (engine/CThingPhysical.h), FABLE_RETAIL_CGAMESCRIPTINTERFACE_STARTLETTERBOX (engine/CGameScriptInterface.h, the same declaration in both exclusive class forms), FABLE_RETAIL_CDISPLAYENGINE_STARTLETTERBOXMODE (engine/CDisplayEngine.h). No layout change.

**Rows.** 0x00437910, 0x006A4DC0 and 0x006E7280 were three of the rows that all define the pad forwarder stand-in `Run` on a local `T`; they are now one-line member bodies on the shared headers (RELOCATION_MATCH, 11 / 8 / 8 bytes), each calling its callee under the callee row's own spelling. 0x00434BA0 defined its body on a local class derived from CDisplayEngine; it now defines the CDisplayEngine member itself (MATCH, 83 bytes), which is the spelling 0x006E7280 (this kit) and the landed 0x007796B0 bind. Callers 0x008A8440, 0x007038D0, 0x00846410 and 0x0089B110 rename the callee (RELOCATION_MATCH).
**0x008A8440.** The row keeps its landed global and its three-pointer view of the output vector and casts both at the call; CPlayerGui comes from the shared header in its default form, so no data symbol changes. 0x00846410 likewise casts its row-local CThingObject to the shared CThingPhysical for the call.
**Ownership.** Three Codex-released link-first items (CX1 list) plus the callee row 0x00434BA0 (free in reserved.py), fixed here so that the new binding of 0x006E7280 resolves; callers are binder rows (FABLE_LANE=P1 FABLE_LANE_ALSO="P2 P3 CODEX").
**Flat-form header edits (for a later gen_class_headers.py run to carry over).** Guarded add-only declarations in generated flat class forms: engine/CPlayerGui.h `FABLE_RETAIL_CPLAYERGUI_GETPERCEIVEDTHINGS` (row 0x008A8440), engine/CThingPhysical.h `FABLE_RETAIL_CTHINGPHYSICAL_APPLYACCELERATION` (row 0x00846410), engine/CGameScriptInterface.h `FABLE_RETAIL_CGAMESCRIPTINTERFACE_STARTLETTERBOX` (row 0x0089B110). Each macro also guards the same declaration in the hand-written class form.

**Oracle names (4).** ORACLE_EDITS.tsv sets the auto-re-candidates name of 0x00437910 (`_global::Forward_GetPerceivedThings_via0x1b8_00437910` -> `CPlayerGui::GetPerceivedThings`), 0x006A4DC0 (`_global::Forward_ApplyAcceleration_via0x60_006a4dc0` -> `CThingPhysical::ApplyAcceleration`), 0x006E7280 (`CGameScriptInterface::StartLetterBoxMode` -> `CGameScriptInterface::StartLetterBox`), 0x00434BA0 (`CDisplayEngine_Methods::StartLetterBoxMode` -> `CDisplayEngine::StartLetterBoxMode`).

**Link items cleared (4).** 0x00437910, 0x006A4DC0 and 0x006E7280 leave the 89-row pad forwarder collision (three group-1 items cleared) and their four callers bind them by the PDB spelling. 0x00434BA0 now defines the spelling 0x007796B0 already referenced and 0x006E7280 now references.

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (6).** 00434ba0 split_fixable -> agree_pdb; 00437910 split_unknown -> agree_pdb; 0064d3a5 split_fixable -> agree_pdb; 006a4dc0 split_unknown -> agree_pdb; 006b0210 split_fixable -> agree_pdb; 006e7280 split_unknown -> agree_pdb.

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: three pad forwarders (CPlayerGui::GetPerceivedThings, CThingPhysical::ApplyAcceleration, CGameScriptInterface::StartLetterBox) and CDisplayEngine::StartLetterBoxMode define their PDB names, 4 rows, 6 tracker moves (CX1 kit CX1_FWD_1)`
- Body: `Link-first group 1 (Codex-released): three one-line forwarders that shared the pad forwarder stand-in with 86 other rows now define CPlayerGui::GetPerceivedThings, CThingPhysical::ApplyAcceleration and CGameScriptInterface::StartLetterBox (Ego_r + FableWin, address order checked) behind guarded add-only header opt-ins; their callers bind those spellings, and the callee row 0x00434BA0 defines CDisplayEngine::StartLetterBoxMode. Built at 0ccea307c0: 6 moves expected (split_fixable -> agree_pdb, split_unknown -> agree_pdb).`
