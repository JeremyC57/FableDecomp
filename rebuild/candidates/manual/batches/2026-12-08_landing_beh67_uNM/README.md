# Landing BEH67 uNM (2026-12-08): the Fish and Pickpocket script Allocs onto CLevelScriptNoMasterBase; Toggle held

| row | change |
|---|---|
| 0x00EE9F00 | `?Alloc@CExpression_FishScript@NScript@@SIPAVCScriptBase@@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z`: the class now derives from engine/CLevelScriptNoMasterBase.h (PDB base) through a new add-only opt-in `FABLE_RETAIL_CEXPRESSION_FISHSCRIPT_NOMASTERBASE` in engine/CExpression_FishScript.h; the row-local preamble is gone |
| 0x00EEB730 | the Pickpocket Alloc on the same base (`FABLE_RETAIL_CLEVELSCRIPTNOMASTERBASE_CTOR_INLINE`); the class stays row-local (no header exists), and its wrong `OnPersist` override is dropped (retail slot 4 is CScriptBase::OnPersist; neither PDB has a Pickpocket OnPersist) |

**Held: 0x00EED060** (the ToggleTimeDisplay Alloc, `pulled_00eed060/`). Its ported object's vftable names the PDB spelling
`?OnPersist@CGlobal_ToggleTimeDisplayScript@NScript@@UAEXAAVCPersistContext@@@Z` at slot 4. The landed self of the slot target 0x00EED030 is still the
made-up `?PersistTransfer_TimeDisplayActive_00eed030@CPersistable_00eed030@@...`, so vtnortti reads slot 4 BAD. As in RN66-5, the row waits for
0x00EED030's respell (NAME_FIXES; queued `PRIORITY beh68`).

## Coordinator checks
- Header: hdrcheck2 `=same` (agent); the moved default-path assert is re-pinned at its HEAD line 31 (`FABLE_STATIC_ASSERT_AT(31, ...)`). ppid with
  HEAD's header as overlay: 2 landed includers, 0 differ, 0 errors.
- land_check: pre PASS; land 2 / 2, 0 held; multi-target 21 → 21; tracker 0 moves (as expected); pk_all --leaf OK; witness OK (control 2 / 2).
- Link census (agent): the same 6 LNK2005 before and after.
