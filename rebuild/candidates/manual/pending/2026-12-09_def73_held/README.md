# DEF73 hand-back (2026-12-09, account A)

Four runs, six rows: `batches/2026-12-09_landing_def73_{substr,gdtor,vsync,dereg}`. Ruling RN73-1 = (a): vsync landed with T3 nf297 set aside
and restored. dereg corrects ccsim: 0x009F03B0 is `CCodeSectionManager::DeregisterSection` (both PDBs), not the descriptive RemoveSection;
DEF72's opt-in FABLE_RETAIL_CCODESECTIONMANAGER_REMOVESECTION now has no user and stays in the header (add-only rule).
Not started: the CTCFineDialogue shared header, the full re-port of 0x0070A570, the naming-queue lines after the PRIORITY blocks.
Open flags (AGENT_FLAGS.tsv): T3 nf303 0x009F7250 looks stale; 0x009F0240 and its binder 0x009F02C0 carry non-PDB GetSectionDesc spellings;
0x009F0E30 / 0x009F0D90 stand-in map instances; five made-up CodeSections table lines stay behind 0x009F03B0 (AGENT_DEBT.tsv);
fable_string.h declares GetSubString(start, length) but the body treats the second parameter as an end index.
Successor brief: `pending/2026-12-06_alloc_factories/BRIEF_DEF74.md`.
