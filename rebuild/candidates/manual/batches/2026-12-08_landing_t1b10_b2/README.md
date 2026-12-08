# Landing t1b10_b2 (2026-12-08): 0x00E4E800 CV_BanditTollScript::CheckForBanditTollPaid

Agent T1B10 (brief `pending/2026-12-06_alloc_factories/BRIEF_T1B10.md`), batch b2. Main T1B10 record: `batches/2026-12-08_landing_t1b10_b1`.
- 0x00E4E800 (3,404 bytes; Ego_r 0x00E9FA10 + FableWin 0x03974D20): RELOCATION_MATCH PASS under strict headers and strict leaf; test prints
  `00e4e800_TEST PASS`. Plain C++, no header change, no pragma, no flag. Existing opt-ins FABLE_RETAIL_CPREDICATE_AND_INLINE_DTOR and
  FABLE_RETAIL_CV_BANDITTOLLSCRIPT_TOLLBANDIT.
- Shape: the main loop is `for (;;) { if (IsActiveThreadTerminating()) return; ... }` in the generated FOR form (guards on the main loop and the
  first bandit loop only). A `while (!IsActiveThreadTerminating())` head lets VC7.1 tail-merge retail's separate pre-loop cleanup (3372 v 3404).
- Pick-any: pk_all 10 EQ / 0 NEQ / 26 NOADDR, pvr 9 EQ / 0 NEQ; relsym 0; ppcheck same (logs/).
- reloc_bindings: no change (caller 0x00E4B5B0's PDB-spelt line was already present).
- Tracker: the one change is 0x00E4E800 landed n -> y (agree_pdb).
