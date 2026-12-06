# runs/pe (DEF24, BRIEF_DEF24 scope 1 / campaign run 3): 0x0053673B NUISystem::CList::ProcessEvent onto the shared headers

Worktree HEAD eea6211a71. One header diff: HEADERS/NUISystem_CManager.h.diff (add-only opt-in FABLE_RETAIL_CMANAGER_GETRESTORING).

- Was a row-local CUIInterface / CObserver / CManager model: 0x013B8A98 as the made-up `NUISystem::g_ComponentList` (list<CComponent*>), the
  self `?ProcessEvent@CList@NUISystem@@UAEXW4EEventType@2@@Z` with a made-up enum, made-up slot names (IsFlagC9, FlagA4, Flag20A).
- Now engine/NUISystem_CList.h (GPreviousSelected `1V` via FABLE_RETAIL_PASS22_SLIDER_PROCESS_EVENT; Time / LastInputTime / InputDelay;
  ScrollUpProcess / ScrollDownProcess slots 182 / 183), engine/NUISystem_CManager.h (GetMouseDisabled, slot 11 = 0x0042D4F0; GetRestoring,
  FableWin one PDB set, inline, Restoring +0xA4), engine/NUISystem_CUIDef.h (PartOfListTree +0x20A), engine/CDefPointer.h; the TU form of
  the siblings 0x005367F3 / 0x00537956. Self = the Ego_r + FableWin spelling `...UAEXW4EEvent@2@@Z` (SELF_SYMBOLS).
- Strict RELOCATION_MATCH PASS (HEAD: strict HEADER_POLICY, non-strict RM), 68 / 68 instructions on the first compile
  (evidence/CMP_0053673b.txt). pk 0 NEQ (the GetRestoring / CDefPointer COMDATs are NOADDR). relsym 0 problems; no ??_7.
- Header: hdrcheck2 default=same and every pre-existing macro =same (the only DIFF is the new macro); 324 landed includers preprocess
  identically (PPINCLUDERS.txt). Retail has three unreferenced `mov al,[ecx+0A4h] ; ret` bodies (0x00415B00, 0x00535D1F, 0x00B9CDC0; no call,
  no pointer, not catalogued); none is claimed as GetRestoring.
- TABLE_CHANGES: delete `?g_ComponentList@NUISystem@@3V?$list@PAVCComponent@NUISystem@@@std@@A` (witness 0x0053673B, its only emitter per
  evidence/CENSUS_8A98.txt).
- EXPECTED_MOVES: 0x0053673B agree_unverified -> agree_pdb.
- New behaviour test (the model + the body verbatim) printing the registered PassPattern `0053673b_TEST PASS`.
- land_check pre: stops only at the claim line; rest PASS.
- Post-BEH29 check: orig/ equals the main tree; ppcheck rerun: all `same`; NUISystem_CManager.h identical in worktree and main.
