# Overlay opt-ins for 0x005FE840 (B12A run 14), copied from the CURRENT repo headers, add-only
- engine/CTCDRegionExit.h: FABLE_RETAIL_CTCDREGIONEXIT_ISREVERSEDONMINIMAP -- `bool IsReversedOnMiniMap() const { return ReversedOnMiniMap; }`.
  Evidence: FableWin.pdb ?IsReversedOnMiniMap@CTCDRegionExit@@QBE_NXZ (0x02099490; one PDB set, Ego_r has it inlined away);
  retail reads byte +0x28 in place after the first SetAngle (0x005FEBFF). No layout change.
- engine/CTCActionUseScriptedHook.h: FABLE_RETAIL_CTCACTIONUSESCRIPTEDHOOK_ISREVERSEDONMINIMAP -- same accessor on +0x4C.
  Evidence: FableWin.pdb ?IsReversedOnMiniMap@CTCActionUseScriptedHook@@QBE_NXZ (0x020994D0; one PDB set); retail 0x005FEF6E.
- fable_string.h: FABLE_RETAIL_CCHARSTRING_GETLENGTH_IFELSE (nested, add-only; default branch token-identical) -- FableWin.pdb's text of
  ?GetLength@CCharString@@QBEJXZ (FableWin 0x0186D390: null test, `xor eax,eax; jmp; jmp` = if / else with two returns). Needed for
  retail's `xor eax,eax` select arm at 0x005FEC97 / 0x005FF008 (default ?: spelling: DIFFER 2395v2379).
- fable_definition_table.h: UNCHANGED copy of the repo header (no opt-in). Present only so the overlay's fable_string.h wins: this
  top-level header includes "fable_string.h", which MSVC resolves from the includer's own directory first.
