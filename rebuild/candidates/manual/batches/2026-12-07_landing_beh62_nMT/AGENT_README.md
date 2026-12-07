# BEH62 run nMT (batch form, R56-2): new tier-1 0x009D8690 ?MicroThreadReturn@MicroThread@@YIXXZ (lands AFTER uMT)
- Plain C++, /O2: `PActiveScript->MarkAsDead(); for (;;) MicroThreadSleep();`. The 6-byte `lea ebx,[ebx+0]` at 0x009D869A is VC7.1's
  alignment padding for the loop head 0x009D86A0. No `ret` (the loop never exits), 23 bytes.
- Names: self Ego_r + FableWin; MarkAsDead slot 0 (Ego_r + FableWin ?MarkAsDead@MicroThreadInfo@MicroThread@@UAEXXZ, virtual call, no
  relocation); MicroThreadSleep 0x009D8650 (landed); PActiveScript as uMT (`_PActiveScript`, a TU-static, the R56-4 name).
- Classes are row-local (no engine header models MicroThreadInfo / MicroThreadDetails), as in the landed siblings 0x009D87F0 / 0x009D8890.
## Gates
- vland strict headers + strict leaf: RELOCATION_MATCH + PASS (vland.log). The test escapes the endless loop with longjmp from a stub sleep.
- relocsym2 OK (`_PActiveScript`, MicroThreadSleep). The one "unreferenced copy" is the row's own .bss static `_PActiveScript` (local, `b`),
  the same form 0x009D87F0 already lands. objcheck9 bad 0 of 1. vtgate2 OK (no vftable).
- pk_all: EQ 0 / NEQ 0 / NOADDR 0, against the worktree bindings (PK_post.tsv) and main-repo HEAD after the 23:01 landing (logs/pk_main.txt,
  --row-length=23, source a yes). The object defines no pick-any copy.
- Link (evidence/LINK_R52.txt): link.exe with the uMT objects of 0x009D87F0 / 0x009D8890: no LNK2005 (each static is local).
- Combined sim (uMT + nMT, logs/sim_MT): moves = uMT's one (013ca894); 3 / 3 graded; 0 rows miss a pair; no derived slot lines.
- Catalog: the manifest already has `009d8690 23 ?MicroThreadReturn@MicroThread@@YIXXZ`; the catalog line is the oracle form (CATADD).
