# BEH68 run uTD (land_scripted, PRIORITY beh68): 0x00EED030 ported + respelt to the PDB OnPersist, 0x00EED060 (pulled from uNM) re-landed with it
| row | old self | new self | sets | form |
|---|---|---|---|---|
| 0x00EED030 | ?PersistTransfer_TimeDisplayActive_00eed030@CPersistable_00eed030@@UAEXPAVCPersistContext@@@Z (made-up class, pointer signature; status standin) | ?OnPersist@CGlobal_ToggleTimeDisplayScript@NScript@@UAEXAAVCPersistContext@@@Z | Ego_r 0x00F673D0 + FableWin 0x03AE02F0 | port: row-local CGlobal_ToggleTimeDisplayScript on engine/CLevelScriptNoMasterBase.h (CTOR_INLINE, the same class text as 0x00EED060) + engine/CPersistContext.h (Transfer<bool>), replacing the pad struct and the local CPersistContext stand-in |
| 0x00EED060 | ?Alloc@CGlobal_ToggleTimeDisplayScript@NScript@@SIPAVCScriptBase@@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z | unchanged | Ego_r + FableWin | BEH67 uNM's port, unchanged (`batches/2026-12-08_landing_beh67_uNM/pulled_00eed060/rows/00eed060.cpp`), re-graded at this worktree's HEAD |
- Identity of 0x00EED030: retail vftable 0x012F57A0 (no RTTI; stored by the Alloc 0x00EED060) slot 4 = 0x00EED030; slots 1..3 are the landed RegisterMain 0x00EECF70 / Main 0x00EECF20 / Init 0x00EECF10, slot 0 the ??_G 0x00EED090.
- Byte probe before vland: 33 / 33 and 46 / 46, 0 diffs. The body `context.Transfer("TimeDisplayActive", TimeDisplayActive, false)` (the default a temporary) is the first try.
- Tests: HEAD's (both unchanged; 0x00EED030's test is shape-only and does not name the symbol).
- relabel.tsv: 0x00EED030 catalog Module `_unattributed` -> `NScript::CGlobal_ToggleTimeDisplayScript`, name OnPersist (the manifest and auto-re-candidates already carry it). Rename for the coordinator's rename step:
  `00/ee/unattributed_PersistTransferTimeDisplayActive00eed030_00eed030.cpp` (+ `_test.cpp`) -> `00/ee/NScriptCGlobalToggleTimeDisplayScript_OnPersist_00eed030.cpp` (+ `_test.cpp`).
## Gates
- vland --recheck-landed, strict headers + strict leaf, no overlay (the opt-ins used are at HEAD), relabelled payload: 0x00EED030 RELOCATION_MATCH + PASS, 0x00EED060 RELOCATION_MATCH + PASS, no WARN (logs/vland_s1.log).
- pk_all against main HEAD: 0x00EED030 EQ 0 / NEQ 0 (the object defines the leaf only); 0x00EED060 EQ 2 / NEQ 0.
- xcheck (logs/relocs.txt): 0x00EED030 references only `??$Transfer@_N@CPersistContext@@QAEXPBDAA_NAB_N@Z` (0x004045C0, Ego_r + FableWin, DEF) and its literal.
- vtgate2: 0x00EED030 GATE2 OK; 0x00EED060 no-RTTI ("retail vftable not found"). vtnortti (evidence, logs/vtnortti.txt): with HEAD's bindings slot 4 reads BAD (the made-up
  self, the reason uNM pulled the row); with this run's SELF_SYMBOLS applied (vtsimN) ??_7CGlobal_ToggleTimeDisplayScript 0x012F57A0 reads 5 slots, 0 BAD, and
  ??_7CLevelScriptNoMasterBase 0x012C2F50 0 BAD. Only the RETAIL_LONGER notes remain (the next dwords are the bound CSpawnedFunc vftable, as in uNM).
- land_check pre (no-claim): PASS. wsweep: 0 missing. Witness sim: 0 add lines (logs/witsim_summary.txt); its "1 / 1 (leaf 1)" is the ??_7CGlobal_ToggleTimeDisplayScript vftable pair witnessed by 0x00EED060 (the DERIVED_TABLE_CHANGES_proposed slot lines), not a TABLE_CHANGES line (TABLE_CHANGES.tsv is header-only).
- Link census (logs/LINK_census.txt; the 23 landed sources naming CGlobal_ToggleTimeDisplayScript or CLevelScriptNoMasterBase + 0x00EED030, VC7.1 link): HEAD and post give the
  same 2 LNK2005 (??0CGlobal_ToggleTimeDisplayScript: 0x00EED060 / 0x00EED090 pick-any copies against the strong ctor row 0x00EECEF0, the known DEBT pair). The set of
  unresolved symbols: LNK2001 line count 125 v 126 (one more referencing object). CAVEAT: that link ran with LINK set (LNK1181), so the unique-set diff was empty and is NOT verified; recheck with `unset LINK` (uCT method) at landing.
- Tracker: 0x00EED030 standin -> agree_pdb. 0x00EED060 stays agree_pdb. The derived lines below add no move (trksim with them applied: logs/trksim2_derived.txt).
- Drift: orig/ of both rows equals HEAD (land_check stale check).
## Table lines (reloc_bindings)
- TABLE_CHANGES: none. No reloc_bindings line names the old 0x00EED030 self (it is only in self_symbols, respelt by SELF_SYMBOLS.tsv); nothing deleted or respelt.
- DERIVED_TABLE_CHANGES_proposed.tsv: 4 slot lines of ??_7CGlobal_ToggleTimeDisplayScript (witness 00eed060): RegisterMain 00eecf70, Main 00eecf20, Init 00eecf10,
  OnPersist 00eed030, each the target's own self. slotscreen against HEAD: 3 / 4 ok; the 4th conflicts only with 0x00EED030's old self, which this run respells.
- T3_PORT_QUEUE: no line names 0x00EED030 or 0x00EED060.
