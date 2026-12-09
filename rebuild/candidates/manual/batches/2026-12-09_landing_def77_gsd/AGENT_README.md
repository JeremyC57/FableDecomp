# run gsd (agent DEF77, 2026-12-09): CCodeSectionManager::GetSectionDesc 0x009F0240 (self) and its binders 0x009F02C0 LoadSection / 0x009F02F0 UnloadSection onto engine/CCodeSectionManager.h and the PDB spellings

HAND_TABLE_CHANGES: 0 lines. No header change. Tests unchanged (self-contained models that do not include the row), not shipped. No catalog change; relabel.tsv empty. DESCRIPTIVE_NAMES.tsv: 2 lines (batch form: address, symbol, basis, note; 013caa54 is new, 013caa64 replaces the line at that address). SELF_SYMBOLS: 1 lines. 2 tracker moves. T3_PULL: 0 lines. Base wt_T1B2 at 005cac7000.
Rows (3; rowchk + bchk + bchk2 2026-12-09: UNMATCHED 0, B pools 0, no B claim, not a landed row of any acctB / hand3c / landB batch (every file searched), T3 and claims as listed in evidence/ROWCHK.txt): 009f0240 009f02c0 009f02f0.

| row | self (new; old in brackets) | change |
|---|---|---|
| 0x009F0240 | `?GetSectionDesc@CCodeSectionManager@@AAEAAUCSectionDesc@1@K@Z` (old `?GetSectionDesc@CCodeSectionManager@@QAEABUCSectionDesc@@K@Z`) | self + model port (F-DEF73-2, queue line 3947): the row moves onto engine/CCodeSectionManager.h (opt-in _GETSECTIONDESC) and defines the two-PDB private ?GetSectionDesc@CCodeSectionManager@@AAEAAUCSectionDesc@1@K@Z |
| 0x009F02C0 | `?LoadSection@CCodeSectionManager@@QAEXK@Z` | binder port: `this`, CSectionDesc and the callee on engine/CCodeSectionManager.h (opt-in _GETSECTIONDESC) |
| 0x009F02F0 | `?UnloadSection@CCodeSectionManager@@QAEXK@Z` | binder port: `this`, CSectionDesc and the callee on engine/CCodeSectionManager.h (opt-in _GETSECTIONDESC) |

## What
Scope item 3 (F-DEF73-2; queue lines 3947 / 3948 / 3949 / 3961): the GetSectionDesc family onto engine/CCodeSectionManager.h. No header change (the opt-in
`FABLE_RETAIL_CCODESECTIONMANAGER_GETSECTIONDESC` exists since run dereg). Bytes unchanged in all three rows (evidence/COPYCMP_head_new.txt).
- 0x009F0240 (self): was a row-local pad model defining the public `?GetSectionDesc@CCodeSectionManager@@QAEABUCSectionDesc@@K@Z` over a global-scope
  CSectionDesc. Now the header's private member `CSectionDesc& GetSectionDesc(unsigned long)` = `?GetSectionDesc@CCodeSectionManager@@AAEAAUCSectionDesc@1@K@Z`
  (Ego_r.pdb + FableWin.pdb), written on the header's real `std::map<unsigned long, CSectionDesc> SectionDesc` (`find`, `end`, `it->second`). Its static is named
  `desc` (both PDB symbol streams: `dynamic atexit destructor for 'desc'`), which gives exactly the spelling the atexit row 0x0122A940 already binds at 0x013CAA54.
  The out-of-line map find 0x009F0D90 is bound under the spelling its landed self row defines (non-template STLport `_Rb_tree::find`; stlport/fable_map.h with
  find declared only: FABLE_RETAIL_CTHREADEDFILE_CLOSE_STREAMS_PASS30 + FABLE_RETAIL_CTHREADEDFILE_OBJECT_FIND_DECL). Passes strict now (HEAD: WARN SHARED_HEADER_AVAILABLE, no strict pass).
- 0x009F02C0 LoadSection and 0x009F02F0 UnloadSection (binders): row-local pad models whose public GetSectionDesc bound the made-up
  `?GetSectionDesc@CCodeSectionManager@@QAEAAUCSectionDesc@@K@Z`; now the header class. Selfs unchanged (both two-PDB). 0x009F02F0 was not in the brief: the
  compile census found it as the third binder of the made-up spelling (the table line's witness is 0x009F02C0), so the delete needs it.
- DESCRIPTIVE_NAMES.tsv (2 lines, the batch form of e.g. 2026-12-09_landing_nfb34_q2; both addresses are data, not rows, so apply_records.py, which filters on rows.txt, will not apply them by itself): the guard line at 0x013CAA64 is replaced by the new spelling, and 0x013CAA54 gets a line (the static's
  name is PDB-proven, its scope ordinal is not: 5 in Ego_r, 13 in FableWin, 4 in this compile and in row 0x0122A940).

## Evidence / inference
- evidence/CENSUS_compile.txt: the 50 landed sources naming GetSectionDesc, CSectionMap or CCodeSectionManager, compiled at HEAD. Binders of a GetSectionDesc
  spelling: 009f02c0 + 009f02f0 (made-up), 009f03b0 (PDB); 009f0240 defines the old self; `?find@CSectionMap@@...` and `s_empty` are referenced by 009f0240 only.
  Retail callers of 0x009F0240 (evidence/CENSUS_only_binder.txt, raw rel32 scan): 009f02ce 009f02dd (LoadSection), 009f02fe 009f030d (UnloadSection), 009f03dd
  009f03f1 009f0400 009f0446 (DeregisterSection 0x009F03B0), 009f1395 009f13a6 (not a landed binder: no object in the census references a spelling from there).
- pk: the new 0x009F0240 object carries header inlines as pick-any copies (2 EQ, 8 NOADDR; HEAD 1 EQ, 2 NOADDR); 0 NEQ; postsim 0 holds (three gained NOADDR notes).
- WARN RELOC_CONFLICT `_$E2 -> 0122a940 here, 01228930 in landed 01219f00` is HEAD's (the compiler's per-object atexit thunk name; same warning in GRADE_head_ns).
- Inferred: the STLport find spelling at 0x009F0D90 is taken from the landed self row's Leaf line (no PDB carries STLport instances: the PDB builds use another STL).

## Not done
- 0x009F0D90 keeps a second spelling: `?find@CSectionIndexMap@CodeSections@@QAE?AU_Rb_tree_iterator@2@ABI@Z` (row 0x009F03B0, D-DEF73 debt: its three maps are
  walked through row-local tree views). 0x009F0E30 (self `?Erase_CRetailTree_009f0e30@...`) and its binder in 0x009F03B0, and row 0x009F1560's
  `Erase@CNameToHandleMap` / `Erase@CSectionDescriptorMap` stand-ins: not started (HELD).
- Tests are self-contained models: unchanged, not shipped.

## Table (TABLE_CHANGES, 6 lines: 4 deletes, 2 adds)
- delete `?GetSectionDesc@CCodeSectionManager@@QAEAAUCSectionDesc@@K@Z` -> 009f0240 (witness 009f02c0)
- delete `?find@CSectionMap@@QAE?AUiterator@1@ABK@Z` -> 009f0d90 (witness 009f0240)
- add `?find@?$_Rb_tree@KU?$pair@$$CBKUCSectionDesc@CCodeSectionManager@@@std@@U?$_Select1st@U?$pair@$$CBKUCSectionDesc@CCodeSectionManager@@@std@@@2@U?$less@K@2@V?$allocator@U?$pair@$$CBKUCSectionDesc@CCodeSectionManager@@@std@@@2@@std@@QAE?AU?$_Rb_tree_iterator@U?$pair@$$CBKUCSectionDesc@CCodeSectionManager@@@std@@U?$_Nonconst_traits@U?$pair@$$CBKUCSectionDesc@CCodeSectionManager@@@std@@@2@@2@ABK@Z` -> 009f0d90 (witness 009f0240)
- delete `?s_empty@?4??GetSectionDesc@CCodeSectionManager@@QAEABUCSectionDesc@@K@Z@4U3@A` -> 013caa54 (witness 009f0240)
- delete `?$S1@?4??GetSectionDesc@CCodeSectionManager@@QAEABUCSectionDesc@@K@Z@4IA` -> 013caa64 (witness 009f0240)
- add `?$S1@?4??GetSectionDesc@CCodeSectionManager@@AAEAAUCSectionDesc@2@K@Z@4IA` -> 013caa64 (witness 009f0240)
- Census before the deletes: evidence/CENSUS_compile.txt (compile census at HEAD, object symbols) and evidence/CENSUS_only_binder.txt (identifier grep, worktree and main).

## Queue lines (evidence/QUEUE_STATUS_diff.txt, main tracker before v after)
- 3947 | c711 | 009f0240 | ?GetSectionDesc@CCodeSectionManager@@AAEAAUCSectionDesc@1@K@Z | partial -> closed
- 3948 | c711 | 013caa54 | ?desc@?4??GetSectionDesc@CCodeSectionManager@@AAEAAUCSectionDesc@2@K@Z@4U32@A | partial -> closed
- 3949 | c711 | 013caa64 | ?$S1@?4??GetSectionDesc@CCodeSectionManager@@AAEAAUCSectionDesc@2@K@Z@4IA | open -> closed
- 3961 | c711 | 013caa54 | ?desc@?4??GetSectionDesc@CCodeSectionManager@@AAEAAUCSectionDesc@2@K@Z@4U32@A | partial -> closed

## Gates (evidence/)
- Non-strict: RELOCATION_MATCH PASS head 3, new 3, after 3 of 3 rows. Strict: head 0, new 3; verdict lines differ by design: HEAD strict rejects the three pad models (WARN SHARED_HEADER_AVAILABLE, no verdict), the new rows pass strict.
- relsym: head `relsym: 3 objects, 0 problems, 0 vftables unbound at the retail address`; new `relsym: 3 objects, 1 problems, 0 vftables unbound at the retail address`; after `relsym: 3 objects, 0 problems, 0 vftables unbound at the retail address`.
- pk (main tables + run): 0 distinct NEQ. postsim holds: 0.
- purity: ## crawl/purity.py classify, HEAD (orig/) / new (rows/): 009f0240 genuine/genuine 009f02c0 genuine/genuine 009f02f0 genuine/genuine
- passchk: passchk: 0 bad; ppcheck: 3 same / 0 DIFF; vtgate2 / vtmi: all OK.
- land_check pre: PASS pre: /tmp/claude-0/-home-user-FableDecomp/40effb6c-294b; rest: PASS (after the claim check).
- witness: {'reproduced': 3, 'reproduced_leaf': 3, 'table_lines': 3}; missing pairs: 1, the e_thunk_symbol `_$E2` -> 0122a940 (the compiler-named per-object atexit thunk of the static: not a table pair, the witness proposes no add line; HEAD's object has the same relocation, see WARN RELOC_CONFLICT in GRADE_head_ns).
- Tracker (main, fresh before, with DESCRIPTIVE_NAMES.tsv applied; evidence/TRACKER_main.txt): 009f0240 split_fixable -> agree_pdb; 013caa54 split_unknown -> agree_descriptive. The tracker block inside evidence/GATES.txt is the earlier measurement without the descriptive lines (013caa54 -> agree_unverified, 013caa64 agree_descriptive -> agree_unverified): the two lines are needed to avoid that regression.
