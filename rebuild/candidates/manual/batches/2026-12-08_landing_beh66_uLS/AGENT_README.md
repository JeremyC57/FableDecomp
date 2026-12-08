# BEH66 run uLS (land_scripted, R57-2): 0x00CDD2F0 CLevelScriptNoMasterBase ctor re-landed as the pick-any COMDAT of the header's inline ctor (lands BEFORE nDC)
| row | self (unchanged) | form |
|---|---|---|
| 0x00CDD2F0 | ??0CLevelScriptNoMasterBase@@QAE@AAVCGameScriptInterfaceBase@@@Z (FableWin, one PDB) | HEAD: strong out-of-line definition. New: the ctor defined in the class under the add-only opt-in FABLE_RETAIL_CLEVELSCRIPTNOMASTERBASE_CTOR_INLINE (engine/CLevelScriptNoMasterBase.h, BEH57's draft), emitted pick-any by an anonymous-namespace `inline_depth(0)` placement-new helper (NF535-1 / NF542 form, as 0x00873A10), marked `Fidelity: scaffolding, not retail` |

## Retail form (evidence; the queue line's test "the PDBs mark it inline")
1. FableWin.pdb flags it inline: module 11 (Debug\register_scripts.obj) S_FRAMEPROC of ??0CLevelScriptNoMasterBase reads `marked inline` (also its ??_E / ??1), while
   register_scripts.cpp's own LoadDataFromMarker / ConsolePlayCutscene / CScriptInfoManager::RegisterScripts read `has eh` only (control; AUTH30's method).
   evidence/FABLEWIN_FRAMEPROC.txt (repacked 4 KB PDB, llvm-pdbutil dump -symbols -modi=11).
2. FableWin's emission order (ghidra_out/fablewin_obj_functions.tsv, evidence/FABLEWIN_ORDER_5966_5979.txt): the ctor is index 5969, emitted right after its first user in the TU,
   CGlobal_WatchForHeroDeathScript's (inline) ctor 5968, and before that class's RegisterMain 5972 -- the first-use placement of an inline COMDAT, as each script's own inline ctor
   follows its Alloc (DebugCycle 5978 / 5979).
3. Retail: 0x00CDD2F0 has no caller; the derived Allocs (0x00EE9450, 0x00EE9F00, 0x00EEB730, 0x00EED060) expand the body (evidence/retail_00eed060.dis). Consistent with an inline whose
   one out-of-line copy was kept (/OPT:NOREF), not by itself proof.
HEAD's strong definition is therefore not retail's form; every derived Alloc that expands the inline fails a VC7.1 link with it (below).

## Gates
- vland --recheck-landed strict headers + strict leaf (logs/vland_s1.log): RELOCATION_MATCH + PASS, no WARN. HEAD's source grades the same (lc head_vland: RELOCATION_MATCH PASS).
- Leaf COMDAT selection 2 (pick-any), 27 bytes EQ; the object's other COMDATs ??_7 / ??_GCLevelScriptNoMasterBase are byte-and-reloc IDENTICAL to HEAD's object (comdatcmp);
  new: the placement ??2@YAPAXIPAX@Z (pick-any, EQ 0x00405C10 in pk) and the per-TU helper ?EmitLevelScriptNoMasterBaseConstructor@?A0x...@@ (anonymous namespace, never referenced).
- pk_all (main HEAD bindings and post tables): EQ 1 / NEQ 0 / NOADDR 2 both sides (logs/pk_s1_*.txt). No NEQ copy.
- Link (VC7.1 3077, logs/LINK_R52.txt): HEAD 0x00CDD2F0 + 0x00CDD310 + the 3 HEAD Allocs 0x00EE9F00 / 0x00EEB730 / 0x00EED060: 4 x LNK2005 on ??0CLevelScriptNoMasterBase
  (0x00CDD310's object emits it too). With this run: 0. Every copy the 5 objects emit is byte-identical (comdatcmp) and EQ at 0x00CDD2F0 in pk (post bindings).
- Census (logs/CENSUS.txt): every landed source naming CLevelScriptNoMasterBase (grep of rebuild/src/compiled: 15 files) compiled and linked. The 8 nB1 Allocs (0x00EE90A0,
  0x00EEA3E0, 0x00EEA740, 0x00EEAE70, 0x00EEBD70, 0x00EEC750, 0x00EECEA0) and 0x00DA2490 define no CLevelScriptNoMasterBase symbol (they derive from CScriptBase directly or
  mention it in comments). Whole set: HEAD 5 LNK2005 (4 on this ctor + HEAD's Option S pair 0x00EE9480 / 0x00EE90F0); with uLS + nDC 2 (that HEAD pair, and nDC's Option S line).
- no-RTTI vftable (vtnortti, the R56-1 gate for classes without RTTI): ??_7CLevelScriptNoMasterBase 5 slots, slot 0 ??_G bytes EQ 30, no BAD slot (logs/vtnortti.txt). RETAIL_LONGER is not a failure under R56-1: the next dword 0x012C2F64 is the bound ??_7CQ_SunnyvaleMasterScript@NScript@@6B@.
- land_check pre (no-claim copy): PASS (logs/land_check_pre_noclaim.log). The real land_check stops at holds only for want of a BEH66 claim line.
- Tracker (trksim2, with the derived lines): no move. Witness sim: 1 / 1 RELOCATION_MATCH, 0 rows miss a pair, control reproduced.
- hdrcheck2: engine/CLevelScriptNoMasterBase.h default=same, FABLE_RETAIL_LEVEL_NOMASTER_ORIGINAL_REFERENCE_PASS29=same, FABLE_RETAIL_NSCRIPT=same; the new macro DIFF
  (the "(cpp-err)" tag is the header's FABLE_RETAIL_NSCRIPT requirement, as at HEAD); the static assert is already pinned (FABLE_STATIC_ASSERT_AT(18, ...)). Includers at HEAD: 2, both SAME.
## Table lines
- No TABLE_CHANGES. DERIVED_TABLE_CHANGES_proposed.tsv: the 4 CScriptBase slot lines of ??_7CLevelScriptNoMasterBase (witness 00cdd2f0): each binds the target's own landed
  self (slotscreen ok 4 / 4); no tracker move.
- No relabel, no descriptive line. Test: HEAD's (unchanged, not in the run).
