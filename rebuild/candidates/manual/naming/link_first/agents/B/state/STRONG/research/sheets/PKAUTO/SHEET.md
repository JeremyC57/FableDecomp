# PKAUTO
libpk: DESCRIPTIVE names, descriptive_names lines in tables.tsv.
## Names
- 00c17740 PKCAutoDelete<CBankData>::GetChecked: the body names PKCAutoDelete.h line 32 (read); callers 00c17400 and 00c17940 hold a CBankData (read). Twin 00c09920 is another T.
- 00c17850 PKCAutoDelete<CBankData>::Release: line 42 (read), only caller 00c17940 (read). Released by A (claims file: "released by A (LF23)"), claimed by B for this kit; A_INFLIGHT.txt still lists it.
- 00c16ce0 RunBankProcessor(CScriptHost*, CBankData*, CLoadLog*, const SBankRequest*): the spelling its callers use (read).
## Rows with a recipe that matches (sr/SR11/recipes/)
- homes/00c17740.cpp: explicit instantiation; strong -> pick-any; g_pfnErrorReport -> g_pfnAssertHook at 0143bb2c.
- 00c17400 00c16ce0 00c16d90 00c16f00 00c17640 (one text of the same source file, own Leaf in each) and 00c17940. CBankDataOwner is gone from all of them.
## Rows to try
- 00c17850: copy homes/00c17740.cpp, change the last line to `template CBankData* PKCAutoDelete<CBankData>::Release();` and the Leaf to the name above. Same header body already matches for three other T.
- 00c08d40: calls 00c17640 as a member CProcessor_00c09110::Load; use the free function OpenBankFile, the self of 00c17640 (rows.tsv has the declaration).
## Settled
- Strong -> pick-any of 00c17740: the strong copy in 00c16ce0 (which stopped the screen) and the one in 00c17400 go with the recipes; the recipe copy is IDENTICAL.
- 00c174a0: leave. It uses old names, but only for file statics of its own text; no name leaves the object.
- 00c17640 keeps its two differing copies from HEAD.
- Funclet 01211dac: its self line names the removed GetChecked stand-in; new line in tables.tsv. The other funclets only need a regrade.
- After the kit CBankDataOwner has no user in these rows: leave the class in libpk/PKCAutoFile.h.
- Order: before LIBPK_BANKRECORDS (shared row 00c17940). Unclaimed: 00c16ce0 00c16d90 00c16f00 00c17640 00c08d40.
## Tables and tests
tables.tsv holds the lines; respell_batch writes self_symbols, a reloc_bindings line leaves when its last binder is respelt (note column says KEEP where another row still needs it). Each row's test (rebuild/tests/<same path>_test.cpp) holds a copy of the row text: respell it with the row.

STATUS: READY TO TRY (compile 00c17850 and 00c08d40; the seven recipe rows match)
