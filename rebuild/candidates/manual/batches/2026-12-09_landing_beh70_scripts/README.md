# Landing beh70_scripts (2026-12-09): the two script headers, their 16 includers, and the 0x00EED030 file rename

Agent BEH70 (brief `pending/2026-12-06_alloc_factories/BRIEF_BEH70.md`, queue `PRIORITY beh70`), coordinator account A. Agent README: AGENT_README.md.

## Headers
- New shared header engine/CGlobal_ToggleTimeDisplayScript.h (PDB layout; BEH68's request, granted in BRIEF_BEH69). No includer before this run.
- engine/CExpression_PickpocketScript.h: add-only opt-in FABLE_RETAIL_CEXPRESSION_PICKPOCKETSCRIPT_NOMASTERBASE (the class on CLevelScriptNoMasterBase,
  as both PDBs give its base). Its size assert is pinned as FABLE_STATIC_ASSERT_AT(28, ...). Coordinator ppid: 0 differ (logs/ppid.txt).

## Rows (16, same bytes)
- The 9 CGlobal_ToggleTimeDisplayScript rows move onto the new header; the 7 Pickpocket rows onto the opt-in.
- All strict MATCH / RELOCATION_MATCH (the 6 Pickpocket rows were HEADER_POLICY at HEAD). Objects equal HEAD's (4 after normalising the anonymous-namespace
  hash; agent evidence/OBJEQ_head_v_new.txt).
- 0x00EED030's source and test are renamed (git mv) from `unattributed_PersistTransferTimeDisplayActive00eed030_00eed030` to
  `NScriptCGlobalToggleTimeDisplayScript_OnPersist_00eed030`, with the catalog Source / TestSource (CATALOG_CHANGES.tsv; logs/rename_00eed030.py,
  run as a hook after pre).
- B's 0x00EEAEF0 (a Pickpocket includer) is untouched; the agent's regrade is EQUAL (evidence/INCLUDER_00eeaef0.txt).

## Landing
- Lander: 16 landed, 0 held. Multi-target lines 21 -> 21. Tracker: 0 moves (as expected). No table lines.
- pk: 0 leaf-referenced NEQ; 4 debt lines, each also NEQ in HEAD's object (logs/UNEXPECTED.txt).
- Witness: 0 of 16 rows miss a pair. The control stage FAILs on 4 lines, accepted by the coordinator as a witness-reader limit:
  - the lines are 0x00EED060's vtable-slot lines for Init / Main / OnPersist / RegisterMain;
  - the landed 0x00EED060 object has the same code and relocations as HEAD's, and its vtable in `.rdata` references all four
    (logs/WITNESS_00eed060.txt);
  - so the same lines fail on HEAD's object too. No table change follows.
