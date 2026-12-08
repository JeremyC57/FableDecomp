# BEH66 run nDC (batch form): new tier-1 0x00EE9450 ?Alloc@CGlobal_DebugCycleThroughSpeechScript@NScript@@SIPAVCScriptBase@@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z (lands AFTER uLS)
- 46 bytes /O2, BEH57's held draft (held/b1_debugcycle) unchanged in code: the class header's add-only opt-in FABLE_RETAIL_CGLOBAL_DEBUGCYCLETHROUGHSPEECHSCRIPT_ALLOC (ctor in the
  class + Alloc) over FABLE_RETAIL_CLEVELSCRIPTNOMASTERBASE_CTOR_INLINE (uLS's opt-in). `return new CGlobal_DebugCycleThroughSpeechScript(game);`.
- Identity: Ego_r + FableWin Alloc spelling (bound, witness 0x00CD52D0 RegisterScripts, "Global_DebugCycleThroughSpeech"); R1_CTOR_FLAGS: user-declared public ctor in both PDBs.
- Source: src/00ee9450.cpp and src/00ee9450_test.cpp (canonical; payload.json is built from them). New files: NEWFILES.tsv. Catalog line: $S/batch/BEH66_nDC_oracle.tsv (outside the run dir; it carries bytes).
## Gates
- vland strict headers + strict leaf: RELOCATION_MATCH + PASS, no WARN (vland.log). relocsym2 OK (CScriptBase ctor, operator new, own vftable). objcheck9 bad 0 of 1.
- pk_all against main HEAD bindings: EQ 0 / NEQ 0 / NOADDR 5; post (uLS applied): EQ 1 / NEQ 0 / NOADDR 4 (logs/pk_s1_*.txt). No NEQ copy.
  Census (logs/pk_sib_post.txt, with the sibling rows' selves as pseudo-bindings, evidence only): ??0CLevelScriptNoMasterBase EQ 0x00CDD2F0, ??0CGlobal_DebugCycle... EQ 0x00EE90F0,
  ??_GCLevelScriptNoMasterBase EQ 0x00CDD310, ??_GCGlobal_DebugCycle... EQ 0x00EE9480 (all 27 / 30 bytes); ??1CLevelScriptNoMasterBase (5-byte jmp, NOADDR) is byte-and-reloc
  identical to the copy landed 0x00EE9F00 / 0x00EED060 already emit (logs/comdatcmp_vs_00eed060.txt).
- Link (logs/LINK_R52.txt, logs/CENSUS.txt: all 15 landed sources naming CLevelScriptNoMasterBase): with uLS, 0 LNK2005 against 0x00CDD2F0 / 0x00CDD310 / the HEAD Allocs.
  Option S: the in-class ctor's pick-any copy meets the landed strong ctor row 0x00EE90F0 of the same retail compiland (FableWin register_scripts.obj 5978 Alloc / 5979 ctor /
  5983 ??_G), exactly as HEAD's ??_G row 0x00EE9480 already does (HEAD_DebugCycle_compiland: 1 LNK2005, same symbol). Basis: R57-1 (Option S) and BEH57's hold line for this row
  ("RELOCATION_MATCH + PASS strict ... RULINGS_NEEDED 2 (0x00CDD2F0 as a pick-any COMDAT), then land as drafted"); R57-2 is that ruling 2. RULINGS_NEEDED RN66-1 asks the
  coordinator to confirm the in-class (pick-any) reading of Option S.
- no-RTTI vftable (vtnortti, the R56-1 gate; vtgate2 prints GATE2 BAD only because the class has no RTTI): ??_7CGlobal_DebugCycleThroughSpeechScript 5 slots, slot 0 ??_G bytes EQ 30, no BAD slot; RETAIL_LONGER is not a failure (R56-1): the next dword 0x012F54C8 is the bound
  ??_7?$CSpawnedFunc@VCGlobal_DebugCycleThroughSpeechScript@NScript@@@@6B@.
  The HEAD objects 0x00EE90F0 / 0x00EE9480 emit the same ??_7 COMDAT with slots 1 / 3 BAD (CScriptBase stand-ins, row-local model): their copy already differed from retail at HEAD (DEBT.tsv),
  this row's is the retail one (comdatcmp DIFFER 20 v 20 = the slot relocations). Basis cited: NF419 r2 (existing debt made visible) with the nf176 data-COMDAT rule; RN66-2 asks to confirm.
- Tracker (trksim2 + derived lines, catalog line added): 1 move, 0x00EE91E0 None -> agree_pdb (the slot-2 Main line). Witness sim: 1 / 1 RELOCATION_MATCH, 0 miss, control reproduced.
- hdrcheck2: both headers default=same, every pre-existing macro same (logs/hdrcheck2.txt). 2 includers at HEAD, both SAME.
## Table lines
- No TABLE_CHANGES. DERIVED_TABLE_CHANGES_proposed.tsv (witness 00ee9450): slots 1 / 2 / 3 RegisterMain / Main / Init (slot 4 OnPersist is uLS's line); slotscreen ok.
