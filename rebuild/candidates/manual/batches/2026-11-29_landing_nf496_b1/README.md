# Landing nf496 b1 (2026-11-29): 3 rows, 3 units (the surfaced splits and their callers)

- **0x0122A9E0** (GInkeyBuffer atexit thunk): the datum becomes `?GInkeyBuffer@@3VCInkeyBuffer@@A`, and the callee becomes
  `??1CInitBaseClass@@UAE@XZ` (engine/CInkeyBuffer.h, a qualified base-destructor call).
- **0x005565C0:** its local model gains the CScrollableList base; the callee becomes `?HideList@CScrollableList@NUISystem@@IAEXM@Z`. Every
  named field stays at its HEAD offset (sizeof 400).
- **0x00556980:** the self becomes `?NotifyOfRedefinition@CRedefinerList@NUISystem@@QAEXABVCActionInputControl@@PBVCKeyRedefiner@2@@Z`
  (both PDB sets; it lands alone under R489-1). The catalog Module is now NUISystem::CRedefinerList.
- **land_scripted:** 3 landed; table replace 4, misses 0.
- **R496-8 (accepted):** the sibling thunks 0x01228930 / 0x0122A9F0 still spell the stand-in `?Invoke_0099a410@AutoTinyThunkTarget@@QAEXXZ`.
  Their bindings were added as hand lines (R495-2), so 0x0099A410's split is fully visible.
- **Tracker** (b1 + b2): agree_pdb 31,457 -> 31,461, 0 new splits. 0x013CB2F8, 0x005580B0, 0x00556810, 0x005559D0 and 0x00C6B5D0
  close.
