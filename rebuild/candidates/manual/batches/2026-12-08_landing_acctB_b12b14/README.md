# B12B run-14 landing, 2026-12-08 (Account B): 0x0069A2A0 CGameCameraManager::UpdateTransitions

RELOCATION_MATCH + test PASS under strict headers, no WARN, 13 grades, stock flags. All 162 includers of the four changed headers regrade PASS
(48 MATCH, 114 RELOCATION_MATCH).

**Inline control (coordinator decision 2026-12-08):** FABLE_FORCEINLINE on the twelve row-local helpers IsSwitchingInto<X> / SwitchInto<X>.
This is preference 3 of the owner's 2026-11-08 inline controls, which explicitly allows it for a pure inline-budget residue. The source has an
`// Inline-budget:` line 2. The agent held the row only because its run prompt said "no `__forceinline` in a row source"; that line was stricter
than the rules and has been corrected. Preference 2 (a flag) was measured and fails (FORCEINLINE_QUESTION_0069a2a0.md):
- stock flags call every helper (258v1452);
- /d2inlT150 expands only the scripted-control helper (402v1452);
- /d2inlS needs S>=230 for the general-case helper, but every S above the default also expands the cold CCountedPointer<CBase> copy ctor that
  retail calls; the best result is 1434v1452.
FableWin.pdb marks every helper inline, and retail keeps byte-equal out-of-line copies of each.

What else mattered:
- FableWin's bool locals (fixed_dolly / track / dead / gen_case) in four tester helpers fixed the last register ties.
- Pick-any fixes that leave the leaf unchanged: an inline empty ~CCameraPointModeBase (the landed 0x0056E2F0 model), an inline empty
  ~CFixedDolly, and IsCameraAutoControl as `UsingCameraManually ? false : true` (retail's 12 bytes).

Pick-any: 17 EQ / 0 NEQ (pickany_vs_retail 10, pk2 7). Every emitted helper and constructor has a byte-equal retail copy with agreeing call
targets. The four emitted vtables have retail's slot counts.

**R3 debt (`// Debt (R3 ...)` line):** IsCameraAutoControl (0x006976A0, no row yet), GetFOV and the five general-case getters are strong
definitions here, all EQ. The landed 0x0069E2E0 defines the getters and SwitchIntoGeneralCase strongly too; here SwitchIntoGeneralCase is a
FABLE_FORCEINLINE COMDAT. It is resolved by a unit with 0x0069E2E0, or by moving the getters to engine/CTCCameraPointGeneralCase.h. The lander
reworded the agent's `// R3:` line to the standard Debt form, line for line.

Row-local models: NCameraModes::CCameraPointModeBase, CSnapToPoint, CFixedDolly, CTrack and CDead have no shared header. The landed camera
rows model them locally too.

Add-only opt-ins (HEADERS_0069a2a0.md):
- CGameCameraManager.h UPDATETRANSITIONS;
- CTCCameraPointGeneralCase.h CTCCAMERAPOINTDEFINITIONBASE_POINTTYPES;
- NCameraModes_CScriptedControl.h ONINITDIE (with an assert pinned to _AT);
- NCameraModes_CStringAndCageBase.h ONINITDIE.

NAME_FIXES_0069a2a0.tsv (11 lines, queued as acctB_b12b14):
- 0x0069A2A0 UpdateTransitions (the callers 0x0069A990 / 0x0069B790 bind RefreshMode / UpdateMode);
- 0x0069E3D0 / 0x0069E460 / 0x0069E5D0, landed under made-up names, are SwitchIntoScriptedControl / SwitchIntoTrackMode / SwitchIntoFixedPointMode;
- 0x0069E730 is ??_GCDead;
- 0x0087B6F0 / 0x0087BD20 need the NCameraModes scope and their real signatures;
- four callee self-spellings (0x00697E20 / 0x0069C2F0 / 0x0069DF80 / 0x0056E330).
