# Overlay for 0x00EEAEF0 NScript::CExpression_PickpocketScript::Main (B12A run 14)
- engine/CExpression_PickpocketScript.h: NEW header (no repo header exists for this class; the landed Alloc 0x00EEB730 / ctor 0x00EEAEC0 /
  RegisterMain 0x00EEB670 rows model it row-locally). Written in the form of the repo's engine/CExpression_StealScript.h (same family:
  base CScriptBase, `CGameScriptInterfaceBase* Game` at +0x40, FABLE_STATIC_ASSERT sizeof 0x44, `#error` unless FABLE_RETAIL_NSCRIPT,
  exactly as the Steal header). Evidence: Ego_r.pdb ?Main@CExpression_PickpocketScript@NScript@@UAEXXZ and Ego_d.pdb proc
  NScript::CExpression_PickpocketScript::Main (scope + name); Ego_r.pdb size 88 = CScriptBase 0x54 + Game, retail CScriptBase 0x40, so
  Game +0x40 (every Game call in Main reads [esi+40h]; the landed ctor 0x00EEAEC0 stores it); the script vtable 0x012F56A0 read from
  Fable.exe = { 0x00EEB760, 0x00EEB670, 0x00EEAEF0, 0x00EEAEE0, 0x00CBD4E0 } (dtor, RegisterMain, Main, Init, CScriptBase::OnPersist).
  TOUCHES AN A-AREA (script) HEADER: a new file, no existing text changed. Coordinator decides whether it lands as a shared header (and
  whether the landed Alloc / ctor / RegisterMain rows move onto it) or the class stays row-local.
- pin_asserts.py: not applicable (it diffs the repo copy against the overlay copy; there is no repo copy -- the run failed with
  FileNotFoundError on rebuild/include/engine/CExpression_PickpocketScript.h). The header's one FABLE_STATIC_ASSERT is new, not moved.
- No other overlay headers: every other include is the repo header unchanged. Opt-ins used are existing ones (FABLE_RETAIL_CCHARSTRING,
  _NSCRIPT, _BASE_OBJECT, _DEF_CLASS_BASE, _CDEFSTRINGTABLE, _CSCRIPTTHING_IMPLICIT_ASSIGNMENT).
