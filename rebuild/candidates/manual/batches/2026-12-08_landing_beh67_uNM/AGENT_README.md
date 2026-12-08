# BEH67 run uNM (land_scripted, BEH66 DEBT re-ports): the Allocs 0x00EE9F00 / 0x00EEB730 / 0x00EED060 onto engine/CLevelScriptNoMasterBase.h (CTOR_INLINE)
| row | self (unchanged) | form |
|---|---|---|
| 0x00EE9F00 | ?Alloc@CExpression_FishScript@NScript@@SIPAVCScriptBase@@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z | engine/CExpression_FishScript.h under a new add-only opt-in FABLE_RETAIL_CEXPRESSION_FISHSCRIPT_NOMASTERBASE (PDB base CLevelScriptNoMasterBase, in-class ctor, Init, Alloc) |
| 0x00EEB730 | ?Alloc@CExpression_PickpocketScript@NScript@@SIPAVCScriptBase@@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z | row-local derived class (no header) on the shared base header; the 0x00EE9450 form |
| 0x00EED060 | ?Alloc@CGlobal_ToggleTimeDisplayScript@NScript@@SIPAVCScriptBase@@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z | same |
- Each HEAD row declared its own CLevelScriptNoMasterBase (inline ctor) after a row-local preamble (CCharString / CVectorMap / CRuntimeScriptedEntityPersist
  stand-ins); the preamble goes (strict headers rejected CRuntimeScriptedEntityPersist: SHARED_HEADER_AVAILABLE). Closes the BEH66_DEBT.tsv line 00ee9f00 00eeb730 00eed060.
- Name fix inside 0x00EEB730: HEAD declared an OnPersist override; retail vtable 0x012F56A0 slot 4 is CScriptBase::OnPersist 0x00CBD4E0 and neither PDB has
  ?OnPersist@CExpression_PickpocketScript, so it is dropped (no binding named it).
- Probe: all three 46 / 46 bytes, 0 diffs, before vland.
## Header change (overlay HEADERS/engine/CExpression_FishScript.h; add-only opt-in, default path unchanged; 2 landed includers, 0x00EE95C0 / 0x00EE9590, do not define it)
- FABLE_RETAIL_CEXPRESSION_FISHSCRIPT_NOMASTERBASE: `class CExpression_FishScript : public CLevelScriptNoMasterBase` with the inline ctor, RegisterMain / Main / Init
  (slot 3 0x00EE94C0, missing from the default class) / OnPersist and the static Alloc; LastFishingLevel +0x44; the existing size assert (0x48) holds for both.
## Gates
- vland --recheck-landed, strict headers + strict leaf, HEADERS overlay: 3 / 3 RELOCATION_MATCH + PASS (logs/vland_s1.log; HEAD tests).
- pk_all against main HEAD: EQ 1 / NEQ 0 each. land_check pre (no-claim): PASS. wsweep 0 missing. Witness sim 3 / 3 reproduced (the ??_7 lines). Tracker: no move.
- vtgate2: no-RTTI ("retail vftable not found"). vtnortti (evidence, logs/vtnortti.txt): Fish 0x012F54E4 and Pickpocket 0x012F56A0 every slot OK (Pickpocket's
  Main 0x00EEAEF0 noted unbound, PDB Ego_r + FableWin); ToggleTimeDisplay 0x012F57A0 slot 4 BAD only because the landed self of 0x00EED030 is the made-up
  ?PersistTransfer_TimeDisplayActive_00eed030@CPersistable_00eed030@@UAEXPAVCPersistContext@@@Z: NAME_FIXES.tsv (the PDB ?OnPersist@CGlobal_ToggleTimeDisplayScript@NScript@@UAEXAAVCPersistContext@@@Z;
  HEAD's row named the same slot). RETAIL_LONGER notes: the next dwords are the bound ??_7?$CSpawnedFunc<...> vftables (0x012F54F8 / 0x012F56B4 / 0x012F57B4).
- Link census (logs/LINK_census.txt; 36 landed sources naming the classes or the base + the 3 rows): HEAD and post give the same 6 LNK2005 (each class's strong
  out-of-line ctor row 0x00EE94A0 / 0x00EEAEC0 / 0x00EECEF0 against the Alloc's and the ??_G row's pick-any copies, the R57-1 pair); nothing added.
  Follow-up (DEBT.tsv): those three ctor rows can take uDC's pick-any emitter form, which removes the pairs (as 0x00EE90F0 did).
- Drift: the row sources and the headers used equal main HEAD.
## Table lines
- none (TABLE_CHANGES.tsv header only).
