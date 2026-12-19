# LF2_INPUTDX_1: the CInputManagerDX constructor moves onto the shared input headers, so CCountedPointer<CJoystick>::DeleteData lands

Link-first kit (LF2, HOLDS.tsv items 0x00A5FB70 and its unblocker 0x00A60050). 1 new row, 2 landed rows changed in place, 3 shared headers
get guarded add-only opt-ins. All plain C++, no asm.

## Rows
| row | change | grade |
|---|---|---|
| 0x00A60050 CInputManagerDX::CInputManagerDX | retype: its 8 local models (CSystemManager, CInputManagerInit, CJoystick, CJoystickDX, CKeyboard, CMouse, CMouseDX, CInputManager) replaced by the shared headers; CKeyboardDX / CInputManagerDX stay local (no header) | RELOCATION_MATCH, leaf unchanged |
| 0x00A5FC30 CCountedPointer<CJoystick>::CCountedPointer(CJoystick*) | self respell from the stand-in `??0CCountedPointer_00a5fc30@@QAE@PAUCObject@@@Z` (local count block) to the FableWin.pdb spelling `??0?$CCountedPointer@VCJoystick@@@@QAE@PAVCJoystick@@@Z` (explicit instantiation of engine/CCountedPointer.h over engine/CJoystick.h) | RELOCATION_MATCH |
| 0x00A5FB70 CCountedPointer<CJoystick>::DeleteData | new row (the MC3_DELDATA_2 draft held for this retype): `template void FABLE_FASTCALL CCountedPointer<CJoystick>::DeleteData(void*);`, Ego_r.pdb + FableWin.pdb | MATCH, test PASS |

## Why
- 0x00A60050 modelled CJoystick locally with a destructor only, so the pick-any `DeleteData<CJoystick>` COMDAT it emits called slot 0 while
  retail (and the new row) call the destructor in slot 9. With engine/CJoystick.h's FABLE_RETAIL_CJOYSTICK_VIRTUALS the copy is EQ to 0x00A5FB70.
- 0x00A60050 called `??0?$CCountedPointer@VCJoystick@@@@QAE@PAVCJoystick@@@Z`, which no row defined: it bound its own pick-any copy. The row
  0x00A5FC30 now defines that spelling.
- The local CInputManager model had an implicit inline destructor, so 0x00A60050 also emitted a differing `??1CInputManager@@UAE@XZ`
  (self of 0x009F5C80). The shared header declares it out of line; the copy is gone.

## Header opt-ins (guarded, add-only, declarations / an inline accessor; no default-path change)
- engine/CSystemManager.h `FABLE_RETAIL_CSYSTEMMANAGER_WININSTANCEHANDLE`: FableWin.pdb `?GetWinInstanceHandle@CSystemManager@@QAEPAUHINSTANCE__@@XZ`, inline (body descriptive).
- engine/CInputManager.h `FABLE_RETAIL_CINPUTMANAGER_DEVICES`: the PDB constructor `??0CInputManager@@QAE@ABVCInputManagerInit@@_N@Z`
  (0x009F5BD0, declaration) and PMouse / PKeyboard / PJoysticks typed at +0x24 / +0x28 / +0x2C (boost::scoped_ptr, STLport vector), rest opaque.
- engine/CJoystickDX.h `FABLE_RETAIL_CJOYSTICKDX_CTOR`: the constructor `??0CJoystickDX@@QAE@AAVCInputManagerDX@@_N@Z` (0x00AB7850) and the
  three FableWin.pdb overrides of pure CJoystick slots the other opt-ins leave out (GetJoystickDeviceNumber slot 8, AddRumble 17,
  ClearAllRumbles 18), so the class is concrete. Declarations only.
- 0x00A60050 also uses `FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY`: with the overflow body visible the TU emits a 254-byte
  `_M_insert_overflow` copy that differs from 0x00A5FEF0 (218 bytes); retail calls it, and the declaration alone keeps the leaf identical.
- The new owner object's vftable `??_7CInputManagerDX` (retail 0x0129D620) now names slots 1 / 2 as the landed selves
  `?SetExclusiveMode@CInputManager@@UAE_N_N@Z` 0x009F4E70 and `?Update@CInputManager@@UAEXXZ` 0x009F57A0 (TABLE_CHANGES adds).

## Link items cleared (link probe link_probe2, by address)
- wrong binding: 0x00A5FC30 (`W_nonrow_copy_pickany`, bound object 0x00A60050).
- collision: the strong duplicate `??1CInputManager@@UAE@XZ` emitted by 0x00A60050 against its self 0x009F5C80.
- unresolved: `?CountedDestroy_00a5fb70@@YIXPAX@Z` (`b_missing_code`, 0x00A5FB70): the caller 0x00A5FC30 now stores `&CCountedPointer<CJoystick>::DeleteData`.
- HOLDS.tsv: 0x00A5FB70 (missing_code_hold) can be deleted. No other probe object emits `DeleteData<CJoystick>`.

## Tables
- reloc_bindings: the `?CountedDestroy_00a5fb70` line is swapped for the PDB spelling (same target and witness); two vftable lines added.
- Tracker: 0x00A5FC30 split_fixable -> agree_pdb, 0x00A5FB70 standin -> agree_pdb (EXPECTED_MOVES.tsv).

## Landing
- Queue subject: `land: LF2_INPUTDX_1, the CInputManagerDX constructor moves onto the shared input headers and CCountedPointer<CJoystick>::DeleteData gets its row, 1 row + 2 in-place ports (link-first kit LF2_INPUTDX_1)`
- Body: `0x00A60050 modelled CJoystick, CInputManager and six more classes locally, so its pick-any DeleteData<CJoystick> called the wrong vtable slot and it bound its own copies of the CCountedPointer<CJoystick> constructor and ~CInputManager. It now uses the shared headers (three guarded opt-ins: CSystemManager::GetWinInstanceHandle, the CInputManager constructor and device members, the CJoystickDX constructor and remaining overrides), leaf unchanged. 0x00A5FC30 takes its FableWin.pdb spelling, and the held 0x00A5FB70 DeleteData lands (MATCH). Clears one wrong binding, one strong duplicate and one unresolved stand-in.`
