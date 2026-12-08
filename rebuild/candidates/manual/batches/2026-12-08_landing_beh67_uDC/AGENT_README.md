# BEH67 run uDC (land_scripted, BEH66 DEBT re-ports): 0x00EE90F0 onto engine/CGlobal_DebugCycleThroughSpeechScript.h (NF542 emitter), 0x00EE9480 and 0x00CDD310 as thin ??_G rows
| row | self (main has no self line for these three) | form |
|---|---|---|
| 0x00EE90F0 | ??0CGlobal_DebugCycleThroughSpeechScript@NScript@@QAE@AAVCGameScriptInterfaceBase@@@Z (FableWin) | re-port: the class header (: CLevelScriptNoMasterBase) with its ALLOC + base CTOR_INLINE opt-ins; the out-of-line copy emitted pick-any by a placement-new helper under inline_depth(0) (0x00CDD2F0's form, `Fidelity: scaffolding`) |
| 0x00EE9480 | ??_GCGlobal_DebugCycleThroughSpeechScript@NScript@@UAEPAXI@Z (FableWin) | thin row on 0x00EE90F0 (its TU stores the vptr, so it emits the vtable + ??_G pick-any) |
| 0x00CDD310 | ??_GCLevelScriptNoMasterBase@@UAEPAXI@Z (FableWin) | thin row on 0x00CDD2F0 (unchanged owner); drops the strong made-up NewLevelScriptNoMasterBase and the row's own out-of-class inline ctor |
- Closes three BEH66_DEBT.tsv lines (00ee90f0 00ee9480; 00cdd310). The vtable COMDATs now name the class's own RegisterMain / Init / Main (header) instead of CScriptBase's.
- Probe: the 0x00EE90F0 emitter with and without an RN67-1 define-first use gives the same 27 bytes (user-defined inline constructors, unlike uHV's implicit
  destructor), so the row keeps 0x00CDD2F0's one-helper form.
## Gates
- vland --recheck-landed, strict headers + strict leaf, on a symlink shadow with the ported owner: 3 / 3 RELOCATION_MATCH + PASS, no WARN (logs/vland_s1.log; HEAD tests).
- pk_all against main HEAD: EQ 2 / NEQ 0 for each row.
- vtgate2 cannot find no-RTTI vftables (GATE2 BAD "retail vftable not found", as for every script class). vtnortti.py (evidence only, logs/vtnortti.txt): both
  ??_7CGlobal_DebugCycleThroughSpeechScript 0x012F54B4 and ??_7CLevelScriptNoMasterBase 0x012C2F50 every modelled slot OK (slot 0 ??_G bytes EQ 30); the
  RETAIL_LONGER notes are the next bound no-RTTI vftables (??_7?$CSpawnedFunc<CGlobal_DebugCycleThroughSpeechScript> 0x012F54C8, ??_7CQ_SunnyvaleMasterScript 0x012C2F64).
- s_unit_check --objdir: units 0x00EE90F0 + 0x00EE9480 and 0x00CDD2F0 + 0x00CDD310 OK (DEF checked); the 3 FAILs are HEAD's other units.
- Link census (logs/LINK_census.txt; the 21 landed sources naming either class + the 3 rows, VC7.1 link): HEAD 2 LNK2005 (??0CGlobal_DebugCycleThroughSpeechScript
  of 0x00EE9450 and 0x00EE9480 against the strong 0x00EE90F0); post 0 LNK2005 (the constructor is pick-any now: R57-1's pair is gone).
- land_check pre (no-claim): PASS. wsweep 0 missing. Witness sim 1 / 1 reproduced (??_7 binding, witness 0x00EE90F0). Every external of the row objects is bound
  or is a run self. Tracker sim: no move. Drift: the row sources, 0x00CDD2F0, 0x00EE9450 and the headers used equal main HEAD.
## Table lines
- none (TABLE_CHANGES.tsv header only). New self lines: the three rows (SELF_SYMBOLS.tsv).
