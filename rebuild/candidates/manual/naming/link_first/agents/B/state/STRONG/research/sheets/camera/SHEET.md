# camera
(SR18, reading only: nothing was compiled by me. "read" = seen in a source, table or existing object; "inferred" is said. Grades are main's WAVE2 screen, RELOCATION_MATCH on the landed B_STRONG_HDR_1 headers.)
Tables: respell_batch writes self_symbols, reloc_bindings, catalog and manifest; tables.tsv is the check list. LABELS.tsv stays empty. Behaviour tests of a row whose self changes still declare the old name: update them (kit_tests.py).
## Names (both PDBs)
- 0069a850 `CGameCameraManager::SetCameraManagerDef(const CDefPointer<const CCameraManagerDef>&)`, private.
- 0069ac90 `SetCameraManagerSetDef(const CDefPointer<const CCameraManagerSetDef>&)`, public. HEAD's self has the non-const element.
- 0069ce80 `CDefinitionManager::GetDef<CCameraManagerDef>(long, ..) const`: FableWin only (one PDB).

## Rows to edit (8): one Option S unit, one home, one respell
- Owner 0069ae80 (constructor): sr/SR9/recipes/0069ae80.cpp, whole source.
- Thin rows 0069a850, 0069a8b0, 0069a920, 0069ac90, 0069adc0. Thin row = its landed comment block, the full `// Leaf:` line, one `#include` of the owner file. No other text. The recipe files of the unit are the same text apart from the Leaf line (read), so only the owner's is needed.
- 0069ce80: sr/SR9/recipes/0069ce80.cpp, explicit instantiation of the shared header body, strong -> pick-any.
- 0069b610 (claim): rename its local declaration `void AddMeleeCameraMode();` and the one call to `PushCombatCameraMode`; fix the comment line. 0069a8b0's own self is PushCombatCameraMode and landed 0069ac30, 0069ad10 bind it so.

## Settled
- Strong bodies in the owner object: the six unit rows and nothing else (read). The screen's HOLD "new strong body of another landed row" names only these six; it goes away when the five are thin.
- HEAD's owner has one foreign strong copy, 0069ac90's own function. That is the thin row's own function, so no declaration kit first (form of 0070d580 / 0070d100 and of the STEALTH unit in B_STRONG_3).
- Copies of 0069ce80 in the unit: IDENTICAL to the home (read). The screen named no pick-any copy with a strong home. Still run the 6b pre-check: the owner is edited, so its old copies count as new in the five thin rows.
- No landed source or test includes any of the five files that become thin (read).
- 004a3740, 0069ad10, 00972830, 00972f30, 004a6e30 bind right: nothing to do.
- Follow-up: 00877160 (self `CGameflowAssistanceScript` constructor, PDB `NCameraModes::CTools` constructor); the unit calls it by the PDB name.
- 006992a0 (group THINGSEARCH_LISTS) is another CGameCameraManager row; no shared file.

STATUS: READY TO TRY (compile 0069b610 and the five thin rows)
