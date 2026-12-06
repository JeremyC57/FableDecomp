# runs/rsT -- 0x00A36F70 -> CClassFactory::CanAllocateClassInfo + its two binders, on engine/CClassFactory.h (agent BEH11, from BEH10's held rsT)

land_scripted run dir, 3 rows. **Landing order: header `HEADERS/engine/CClassFactory.h` (add-only opt-in `FABLE_RETAIL_CCLASSFACTORY_CANALLOCATECLASSINFO`,
granted to the BEH lane) first; apply relabel.tsv (relabel_tab.py, before the land step); then this run with TABLE_CHANGES.tsv (one `replace`) and
RENAME_MAP.tsv (the two binders, for land_check post 5b).** RESULTS / SELF_SYMBOLS / RENAME_MAP / TABLE_CHANGES / relabel / EXPECTED_MOVES are
BEH10's, unchanged (re-verified below). No T3 line names any row. **The run lands whole or not at all:** trimmed alone, 0x004CA1D0's HEAD
source still calls `?CanAllocateThing@CThingManager@@QAE_N_N@Z`, whose binding the table `replace` removes (RULINGS_NEEDED #4).

| row | orig/ -> rows/ | kind |
|---|---|---|
| 0x00A36F70 | placeholder `?M@C00a36f70@@QAE_NH@Z` on a local class -> `?CanAllocateClassInfo@CClassFactory@@QBE_N_N@Z` (Ego_r + FableWin), the class from engine/CClassFactory.h's retail branch + the new opt-in | rename + **port** |
| 0x004C7380 CThing::operator new | callee `?CanAllocateThing@CThingManager@@QAE_N_N@Z` (local CThingManager) -> the PDB callee; CClassFactory / CThingManager from engine/CClassFactory.h + engine/CThingManager.h's retail branch (no local class left); self unchanged | binder + **port** |
| 0x004CA1D0 CThing::Create | as 0x004C7380 for the factory classes. HEAD's row-local CThing model (with its in-class operator new) stays: porting it is item 3's CThing unit (ruling 2), not this run | binder + **port** (factory classes only) |

## Gates
| gate | result |
|---|---|
| objsec HEAD v new (self old -> new; binders callee old -> new) | ALL_EQ x3 |
| vland --recheck-landed, STRICT_LEAF=1, non-strict headers (logs/vland_new.log) | 0x00A36F70 MATCH, binders RELOCATION_MATCH, test PASS x3; RELOC_CONFLICT / RELOC_IDENTITY 0. WARN RELOC_NAME (catalog label `_global::ReturnTrue_ret4_00a36f70`, cleared by relabel.tsv) and SHARED_HEADER_AVAILABLE CThing (0x004CA1D0) |
| strict headers (logs/vland_new_strict.log) | 0x00A36F70 MATCH, 0x004C7380 RELOCATION_MATCH; 0x004CA1D0 HEADER_POLICY on its row-local CThing, whose text is unchanged from orig/ (HEAD not strict-graded) |
| pk_all --leaf=<self> (PK_new.tsv) | 0 NEQ x3 |
| vtgate2 | no ??_7 emitted |
| hdrcheck2 | CHANGED CClassFactory.h default=same, every pre-existing macro =same; ppsub over its 9 direct includers: differ=0 |
| tracker (trksim, relabel applied to copies of build_candidates.ps1 / functions.tsv / auto-re-candidates.tsv) | exactly 0x00A36F70 split_unknown -> agree_pdb (EXPECTED_MOVES.tsv); apply_table: multi-target 22 -> 22 |
| land_check pre | screen OK; stops at the claim check. Holds by hand: no T3 line, lock or claim. Stale by hand: orig/ == repo x3; CClassFactory.h / CThingManager.h / CThing.h unchanged at the repo |

Also checked: no landed row `#include`s any row of this run (land_scripted's includer re-grade has nothing to do); the worktree's rebuild/include
is identical to the repo's (diff -rq clean after DEF8's landing).
