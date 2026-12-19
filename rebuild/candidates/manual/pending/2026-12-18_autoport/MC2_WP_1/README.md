# MC2_WP_1: CSystemManager::WinProcedure 0x009A5B60

Gated KIT_MC2_WP_1_GATES_PASS on origin/FullDecomp b29ee15127 (logs/land_check.log). Results:
- regrade 1/1;
- header equivalence: 239 includers, the only difference is in the kit row;
- pk_all NEQ 0 (7 new no-home inline copies listed, none booked);
- 0 LNK2005;
- moves 1, expected 1.

## The row
- 0x009A5B60 ?WinProcedure@CSystemManager@@CGJPAUHWND__@@IIJ@Z, 1382 B with its three switch tables. RELOCATION_MATCH, test PASS.
- It is the window class procedure that InitWindow 0x009A64B0 registers. Ego_r.pdb and FableWin.pdb both name it as a private static __stdcall member.
- Body:
  - the IME hook (IMEMessageFunc +0x178) gets the message first;
  - then the message switch:
    - WM_CREATE stores the create parameter;
    - WM_DESTROY;
    - WM_SIZE: minimise saves the display gamma and sets 1.0; restore and maximise put the saved gamma back;
    - WM_ACTIVATE, WM_SETFOCUS, WM_KILLFOCUS. The two focus cases are the sound save/restore that ActivateWindow 0x009A5A50 also does, on ForceMusicPlay / ForceMusicPlayOffset +0x16C/+0x170;
    - WM_PAINT calls SwapScreens;
    - WM_CHAR feeds GInkeyBuffer;
    - WM_ACTIVATEAPP, the Alt / F10 system keys, screen save / monitor power, the two suspend power broadcasts, mouse buttons 0-4 and the wheel;
  - everything else goes to DefWindowProcW.
- Shape points that matter for the match:
  - SYSCOMMAND and POWERBROADCAST come first in the switch. Placed later, their merged deactivate block becomes the one shared return-0 exit and costs 8-12 bytes.
  - PAINT keeps the display pointer in a local.
  - WM_CHAR is an if/else of two AddChar calls.
  - The procedure's manager pointer 0x013CA798 is a file static (`s_winProcSystemManager_013ca798`). No PDB name set has a public for it, and VC only skips the reloads past byte stores when the pointer is internal and its address is never taken. Precedent: s_audioActive_0143bc14 (0x00C3E760).

## Header opt-ins (guarded, add-only, no layout change)
- CSystemManager.h, FABLE_RETAIL_CSYSTEMMANAGER_WINPROCEDURE: declarations of WinProcedure, ActivateWindow, SetHasInputFocus and SetAsActive, all PDB spellings.
- CDisplayManager.h, FABLE_RETAIL_CDISPLAYMANAGER_GETGAMMA: the FableWin.pdb inline GetGamma.
- CInkeyBuffer.h, FABLE_RETAIL_CINKEYBUFFER_ADDCHAR: the FableWin.pdb AddChar(wchar_t, bool).

## Names
- GSavedGamma (0x0138E0B8):
  - The name comes from one PDB name set (Ego_d carved ?GSavedGamma@@3MA), the only gamma global in any set.
  - The address is tied to it by role: initialised 1.0f, saved on minimise, restored on restore.
- NAME_FIXES.tsv has three respells for the coordinator:
  - InitWindow 0x009A64B0 binds the stand-in ?SystemManagerWndProc@@YGJPAXIIJ@Z.
  - The self row 0x009A5A30 is the free stand-in ?CSystemManager_SetHasInputFocus@@YIXPAVCSystemManager@@H_N@Z.
  - The self row 0x00A5FA70 is ?AddChar@CInkeyBuffer@@QAEXGE@Z. The PDB spelling is (wchar_t, bool), which the lane mangles G_N; this is the same wchar_t case as descriptive_names 00540320.
- Tracker: 009a5b60 agree_unverified -> split_fixable. This is the stand-in binder's spelling, and it clears when InitWindow is respelled.

## Landing
- Queue subject: `land: MC2_WP_1, the system manager's window procedure gets its body, 1 row (missing-code kit MC2_WP_1)`
- Body: `Adds CSystemManager::WinProcedure 0x009A5B60 (Ego_r + FableWin), the window procedure InitWindow registers: an IME hook, then the message switch for size / focus / sound suspend / input, RELOCATION_MATCH with a passing test. Three guarded add-only opt-ins (CSystemManager, CDisplayManager::GetGamma, CInkeyBuffer::AddChar) and three NAME_FIXES respells for the stand-in spellings at 0x009A64B0, 0x009A5A30 and 0x00A5FA70.`
