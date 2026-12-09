# DEF78 hand-back (2026-12-09, account A)

Agent DEF78 (wt_T1B2 at 63f9a69ada, brief `pending/2026-12-06_alloc_factories/BRIEF_DEF78.md`) finished: three runs, 6 rows, all landed:
`batches/2026-12-09_landing_def78_{tos,bsr,gsm}`. Files here: AGENT_NOTES.md, AGENT_HELD / DEBT / FLAGS / NAME_FIXES / RULINGS_NEEDED.tsv.
- tos: 0x009E2560 self -> `CPersistTraitsSLONG::TransferOut`, T3 nf303 for the address resolved (the 0x009E2560 family is closed).
- bsr: the four rows with the propagated `BoughtSomething` label get their PDB names (F-DEF77-2).
- gsm: 0x0043151D self -> `GFSerialiseMapBinaryIn<long, CCharString>`, the last T3 nf291 line resolved.

## Rulings (coordinator)
- R-DEF78-1: accepted (the pick-any optimisation island in 0x0043151D; batch gsm README, RN78-1).
- R-DEF78-2: a ppid DIFF that is only the `__FILE__` path of the overlay copy is accepted after a normalised recheck, and a `__LINE__`
  shift inside an add-only header is accepted when it only changes a test's failure code (checked line by line at landing). Making ppid.py
  normalise the include root itself is a tools follow-up.
- Account B stopped (owner, 2026-12-09) while DEF78 ran; its rows are no longer reserved.

## Open (for the next naming agent)
- 0x009F0E30, the second made-up spelling at 0x009F0D90 (row 0x009F03B0), row 0x009F1560's Erase stand-ins (also behind T3 nf374).
- qcand.py candidates; the 0x0070A570 re-port (mind T3 nf311 on 0x006CB010); CTCFineDialogue / 0x0093D580; 0x005D97F0, 0x005D98B0 (T3 nf303).
- Inferred, not checked: the 12-byte NEQ copy of `CWorld::SetAsStarting3DRendering` in 0x004A3740's TU is unreachable.
