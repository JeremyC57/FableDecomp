# Landing def62_insn (2026-12-09): the request-queue vector chains move onto std spellings over PKCStreamRequest / PKCRequest (RN62-1)

Agent DEF62 (brief `pending/2026-12-06_alloc_factories/BRIEF_DEF62.md`), coordinator account A. Agent README: AGENT_README.md (with its "Resend" section).

- Selves respelt (best-evidence, 4 descriptive lines): std::fill 0x00C13A80 / 0x00C13AA0 and vector::_Insert_n 0x00C14080 / 0x00C14270, over
  the landed libpk element names PKCStreamRequest (0x00C14080 chain) and PKCRequest (0x00C14270 chain).
- Binder-only: 0x00C14560 / 0x00C14630 and 0x00C27130 / 0x00C26CD0 (the CRetailVectorVC6 stand-in template becomes std::vector::_Insert_n).
- Table: 14 deletes, 12 adds. The two-parameter copy_backward spellings bind 0x00C13D40 / 0x00C13D70.
- First attempt (same day) reverted before commit: duplicate (symbol, target) adds, the tracker, and a gained NEQ copy_backward
  (R524-1). The resend fixes all three: one add per pair, Dinkumware two-parameter copy_backward (gained copies EQ 33 v 33).
- Gates: pre PASS; lander 8 landed, 0 held; multi-target 21 -> 21; tracker exactly the 4 expected moves (split_unknown -> agree_descriptive);
  pk --leaf OK, 0 NEQ debt; re-witness 17 of 17; post PASS.
- Flags (agent): F62-5 (the eight helper selves copy_backward / _Ucopy / _Ufill / _Xlen keep other spellings), F62-6 (PostMessage self v Push
  binder split; PKCCriticalSection_ / PKCThread_ dtor suffixes).
