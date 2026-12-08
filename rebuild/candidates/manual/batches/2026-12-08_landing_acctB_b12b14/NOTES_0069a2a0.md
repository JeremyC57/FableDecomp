# 0x0069A2A0 CGameCameraManager::UpdateTransitions (b1208 run 14, B12B)

## State: blocked (ruling) -- RELOCATION_MATCH (fg, 13 grades), test PASS, strict vland PASS (no WARN / RELOC_ / NOT_GENUINE), pick-any all EQ. Source 0069a2a0.cpp (= v/a6.cpp). Inline-budget marker on line 2.
## What made it match (symptom -> source form)
1. Helpers called instead of expanded (258v1452, stock flags; `inline` keyword changes nothing) -> FABLE_FORCEINLINE on the twelve
   row-local IsSwitchingInto<X> / SwitchInto<X> helpers (owner 2026-11-08 preference 3, marked `// Inline-budget:` on line 4).
   Preference 2 failed, measured: /d2inlT150 expands only SwitchIntoScriptedControl (402v1452); /d2inlS sweep 20..1000: GeneralCase
   needs S>=230, but every S above the default also expands the CCountedPointer<CBase> copy ctor at the cold manual-mode site, which
   retail calls (0x0069A838 -> 0x0056C050): 1434v1452 at best; lowering T with S240 changes nothing.
2. Four register ties after the front() node load (DIFFER 1452v1452) -> the FableWin.pdb locals: `bool fixed_dolly|track|dead|gen_case
   = ptc_cam_pt->IsX(); return ...;` in the Dolly / Track / Dead / GeneralCase testers (FixedPoint returns the call directly).
3. Pick-any (after the leaf matched): ??_GCCameraPointModeBase called ??1 (retail expands it) -> inline empty `virtual
   ~CCameraPointModeBase() {}` (the landed 0x0056E2F0 model); ??_GCFixedDolly called ??1CFixedDolly -> inline empty `virtual
   ~CFixedDolly() {}`; IsCameraAutoControl 14-byte xor-eax copy vs retail 12 bytes -> `return UsingCameraManually ? false : true;`
   (FableWin 0x021F6350 two-return shape). Leaf unchanged (RELOCATION_MATCH re-graded).
## Pick-any results (final object)
- pickany_vs_retail.py with rebuild/oracles/reloc_bindings.tsv: 10 EQ / 0 NEQ (pickany_vs_retail.log).
- pk2.py (pk.py form, extra copies): ??_G CCameraPointModeBase 0x0056E2F0, CFixedDolly 0x0069DF50, CDead 0x0069E730,
  CIntelligentPointer<const CThing> 0x0048A4F0, SwitchIntoGeneralCase 0x0069E2E0, ??1CCameraPointModeBase 0x0056E2D0,
  IsCameraAutoControl 0x006976A0: all EQ (pk2.log).
- findcopies.py (every emitted body >= 16 bytes searched in retail .text, relocs wildcarded) + reltgt.py (each relocation's retail target
  vs our symbol): retail keeps out-of-line copies of all emitted helpers (0x0069D650 / 0x0069D6C0 / 0x0069D730 / 0x0069D7A0 / 0x0069D810,
  0x0069E210 / 0x0069E3D0 / 0x0069E460 / 0x0069E500 / 0x0069E5D0, ctors 0x0056E210 / 0x0069DEE0 (CFixedDolly) / 0x0069E070 (CDead)),
  byte-equal with every target agreeing. Only ?ReleaseData@?$CCountedPointer@VCBase... (53 bytes, expanded into ~CCountedPointer)
  has no retail copy; it is an unreferenced COMDAT.
- vtcmp.py: the four emitted vtables (CCameraPointModeBase 0x0124DDDC, CFixedDolly 0x0125C48C, CDead 0x0125C5F4, CIntelligentPointer
  0x01237F1C) have the retail slot count and every slot with a landed name agrees, except slot 0 (??_E in our table vs ??_G landed,
  the usual alias) and two landed spellings that are wrong (NAME_FIXES.tsv: 0x0087B6F0, 0x0087BD20).
## For the coordinator
- FABLE_FORCEINLINE in a row source: allowed by EXTRA_RULES (owner 2026-11-08, preference 3; brief line 102 bans only a bare
  `__forceinline`), but the run prompt said "No `__forceinline` in a row source". Ruling needed if the prompt meant the macro too.
- Row-local classes with no shared header: NCameraModes::CCameraPointModeBase / CSnapToPoint / CFixedDolly / CTrack / CDead (landed
  rows also model them row-locally; no engine header exists).
- BLOCKED.md: the run prompt's "No `__forceinline` in a row source" vs EXTRA_RULES preference 3 (EXTRA_RULES line 102 says
  `__forceinline` means the FABLE_FORCEINLINE spelling). Match is packaged; state blocked until ruled.
- R3, strong definitions in this TU: IsCameraAutoControl (retail 0x006976A0, no row yet; EQ; same TU as the leaf in retail) and
  GetFOV / the five general-case getters, which the landed 0x0069E2E0 row also defines strongly, together with its leaf
  SwitchIntoGeneralCase (a FABLE_FORCEINLINE COMDAT here: strong vs select-any). SwitchIntoScriptedControl is `inline` in landed
  0x00699E60 and FABLE_FORCEINLINE here (both COMDAT). Needs a unit with 0x0069E2E0 or the getters moved to a header.
- NAME_FIXES.tsv (brief column order: address, landed, correct, evidence): 11 entries; the first 7 are (this leaf's two caller stand-ins; three helper copies landed under wrong names: 0x0069E3D0 is not
  CCombatSequence_WillLightning::OnCreate; 0x0069E460 / 0x0069E5D0 made-up names; ??_GCDead; two vtable-slot spellings).
Lessons that apply (top):
1. Leaf name: ?UpdateTransitions@CGameCameraManager@@AAEXXZ (Ego_r 0x006C1560 + FableWin 0x021FE250). Landed callers bind stand-ins
   RefreshMode (0x0069A990 row) and UpdateMode (0x0069B790 row) -> NAME_FIXES.tsv.
2. FableWin 0x021FE250 gives the statement form: if/else-if chain of IsSwitchingInto<X>() / SwitchInto<X>() helpers (all expanded in
   retail; asserts and GFOutputDebugString lines are debug-only). Helper bodies read from FableWin (asserts dropped).
3. Reuse landed sibling texts: 0x00699E60 (FULL + SCRIPTEDCONTROL, SwitchIntoScriptedControl body, RESET_NOINLINE) and 0x0069E2E0
   (SwitchIntoGeneralCase body, GetFOV / general-case getters).
4. CBase vtable order: the CYLINDER model declares all 24 CBase slots in retail order (matches vtables 0x0124DDDC / 0x0125C48C / 0x0125C5F4).
5. Expected inline split: CCountedPointer<CBase> copy ctor expanded at 0x0069A2F8 / 0x0069A356 / 0x0069A7E8, called (0x0056C050) at
   0x0069A838 -> inline-budget rule (2026-11-08) order: plain form, /d2inlT<N>, source control.
6. No local padded struct for classes with a header; CCameraPointModeBase / CSnapToPoint / CFixedDolly / CTrack / CDead have NO shared
   header (row-local, PDB member names from FableWin types; flagged for the coordinator).
