# BEH68 run uCT (land_scripted, PRIORITY beh68 BEH67 DEBT): the three script ctor rows to the uDC pick-any form, their ??_G rows to thin rows
Lands AFTER uTD (0x00EECEF0 / 0x00EED090's vftable names 0x00EED030's new self at slot 4).
| row | self (unchanged) | form |
|---|---|---|
| 0x00EECEF0 | ??0CGlobal_ToggleTimeDisplayScript@NScript@@QAE@AAVCGameScriptInterfaceBase@@@Z | the strong out-of-line ctor on a CScriptBase-only model (no CLevelScriptNoMasterBase, a user-declared destructor neither PDB has) -> the pick-any copy of the in-class ctor, the same row-local class as the Alloc 0x00EED060 (uTD), on engine/CLevelScriptNoMasterBase.h CTOR_INLINE; placement-new emitter under inline_depth(0) (`Fidelity: scaffolding`, 0x00EE90F0 form) |
| 0x00EEAEC0 | ??0CExpression_PickpocketScript@NScript@@QAE@AAVCGameScriptInterfaceBase@@@Z | same, the Alloc 0x00EEB730's row-local class |
| 0x00EE94A0 | ??0CExpression_FishScript@NScript@@QAE@AAVCGameScriptInterfaceBase@@@Z | same, on engine/CExpression_FishScript.h FABLE_RETAIL_CEXPRESSION_FISHSCRIPT_NOMASTERBASE (at HEAD since uNM) |
| 0x00EED090 / 0x00EEB760 / 0x00EE9F30 | ??_GCGlobal_ToggleTimeDisplayScript / ??_GCExpression_PickpocketScript / ??_GCExpression_FishScript @NScript@@UAEPAXI@Z | thin rows `#include` of their ctor row (uDC 0x00EE9480 form); each carried its own strong ctor copy (the LNK2005 pair) and a vftable naming CScriptBase's slots |
## Gates
- vland --recheck-landed, strict headers + strict leaf, no overlay, on a symlink shadow root holding the 3 ported owners: 6 / 6 RELOCATION_MATCH + PASS, no WARN (HEAD's tests).
- pk_all against main HEAD: EQ 3 / NEQ 0 for each of the 6.
- vtnortti (evidence; logs/vtnortti.txt): Fish 0x012F54E4 and Pickpocket 0x012F56A0 every slot OK (Pickpocket's Main 0x00EEAEF0 noted unbound, as uNM). Toggle 0x012F57A0 slot 4 BAD
  at HEAD bindings only; with uTD's SELF_SYMBOLS applied 0 BAD. ??_7CLevelScriptNoMasterBase 0x012C2F50 0 BAD in all.
- s_unit_check --objdir: units 0x00EECEF0 + 0x00EED090, 0x00EEAEC0 + 0x00EEB760, 0x00EE94A0 + 0x00EE9F30 OK (DEF checked); the 3 FAILs are HEAD's.
- Link census (logs/LINK_census.txt; the 37 landed sources naming the three classes or CLevelScriptNoMasterBase, VC7.1 link): HEAD 6 LNK2005 (the R57-1 ctor pairs), post 0.
  New unique unresolved symbol: ??0CScriptBase@@QAE@XZ (bound 0x00CB8110; HEAD's link stops at LNK1169 before listing it; logs/LINK_new_unresolved.txt).
- land_check pre (no-claim): PASS. wsweep: 0 witnessed. Witness sim: 0 table lines. Tracker: no move.
## Table lines
- none; no reloc_bindings line is deleted or respelt. T3_PORT_QUEUE: no line names these rows.
