# LF2_SYSMGR_1: CSystemManager::SetHasInputFocus and CInputManager::SetHasInputFocus take their PDB spellings

Link-first kit (LF2). It covers HOLDS.tsv 0x009A5A30 and 0x00A5FA70 (self_respell). It also fixes the callee 0x009F4E20, whose self was spelled with a long parameter while the
binding table and every landed caller use the PDB bool spelling, so one address carried two names. Plain C++, no asm.

## Rows
| row | change | grade |
|---|---|---|
| 0x009A5A30 CSystemManager::SetHasInputFocus | respell from the free `__fastcall` stand-in `CSystemManager_SetHasInputFocus` to Ego_r / FableWin `?SetHasInputFocus@CSystemManager@@AAEX_N@Z` (private member); ported onto engine/CSystemManager.h (ApplicationHasInputFocus +0x0A, PInputManager +0x58; the WINPROCEDURE opt-in already declares the member) and engine/CInputManager.h | RELOCATION_MATCH |
| 0x009F4E20 CInputManager::SetHasInputFocus | respell `...QAEXJ@Z` -> Ego_r / FableWin `?SetHasInputFocus@CInputManager@@QAEX_N@Z`; the bool pass-through push gives the same bytes. The row is also ported off its local CMouse / CKeyboard / CJoystick / CInputManager models onto engine/CInputManager.h (`FABLE_RETAIL_CINPUTMANAGER_DEVICES`), CMouse.h, CKeyboard.h and CJoystick.h (`CJOYSTICK_VIRTUALS`), because the strict regrade rejected the local models (HEADER_POLICY) | MATCH |
| 0x00A5FA70 CInkeyBuffer::AddChar | respell `...QAEXGE@Z` -> `?AddChar@CInkeyBuffer@@QAEXG_N@Z` (Ego_r / FableWin `QAEX_W_N`, in the lane's VC7.1 wchar_t mangling: descriptive line, basis best-evidence:pdb-name-wchar-mangling, as 0x00540320); ported onto engine/CInkeyBuffer.h (ADDCHAR opt-in). This resolves the landed caller WinProcedure 0x009A5B60, whose header spelling had no definition | MATCH |

## Header (guarded, add-only)
engine/CInputManager.h gains `FABLE_RETAIL_CINPUTMANAGER_SETHASINPUTFOCUS`: the declaration `void SetHasInputFocus(bool)` (0x009F4E20), and nothing else.
The size assert is pinned (`FABLE_STATIC_ASSERT_AT(60, ...)`), so no `__LINE__` name moves.

## Table changes
- `?NotifyFocus@FocusSink@@QAEX_N@Z` 0x009F4E20 is deleted. It was the invented focus-sink member of the old 0x009A5A30 model.
- RENAMED.tsv carries the three retired self spellings.
- RESIDUAL_OK.tsv records the step 3b hits for the long spelling. They are the 0x009A6370 row and test and the 0x009A5A50 test, and all of them declare the bool member.

## Tests
- 0x009A5A30: the old test linked the free stand-in, and the new member is private, so the test is now a host model of the same two cases. It keeps its marker `SETHASINPUTFOCUS_OK`.
- 0x009F4E20: the host-model test takes bool. It still passes.
- 0x00A5FA70: the HEAD host-model test is unchanged.

Tracker moves (EXPECTED_MOVES.tsv): 0x009A5A30 agree_unverified -> agree_pdb; 0x009F4E20 split_fixable -> agree_pdb; 0x00A5FA70 agree_unverified -> agree_descriptive.

Gated at 6c314a19f0: KIT_LF2_SYSMGR_1_GATES_PASS. Step 5 pk_all NEQ 0 gained (EQ 0, NOADDR 9); step 6b 3 row objects, 0 clashes, 0 HEAD debt, 3 new selves defined nowhere else; step 7b owner link 0 LNK2005 gained; step 8 moves 3 expected 3.

## Landing
- Queue subject: `land: respell CSystemManager / CInputManager SetHasInputFocus and CInkeyBuffer::AddChar to their PDB names`
- Body: `0x009A5A30 moves from a free __fastcall stand-in onto engine/CSystemManager.h as the private member ?SetHasInputFocus@CSystemManager@@AAEX_N@Z; its callee 0x009F4E20 drops the long-parameter self for the PDB bool spelling the callers already bind; CInputManager.h gains a guarded declaration; 0x00A5FA70 CInkeyBuffer::AddChar takes the (wchar_t, bool) spelling WinProcedure calls.`
