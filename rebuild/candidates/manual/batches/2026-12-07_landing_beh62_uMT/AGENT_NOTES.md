# Agent BEH62 (2026-12-07): the 8 remaining tier-1 rows (worktree wt_BEH62)
Tools: BEH61's tools/ copied and repointed (agentBEH62 / wt_BEH62 / BEH62), unpatched; shared symeq / vtgate2 from $S/w23/tools. No git. Every grade /
compile / pk / land_check waited on $S/LANDING_IN_PROGRESS (env.sh). One text-only write job that was waiting on the marker was stopped and redone
without the gate (no compile in it). No background job is left.
No T3 line names 013ca894 / 009d8890 / 009d87f0 / 009d8690 (T3_PORT_QUEUE.tsv, T3_CLOSED_*.tsv).
Header set: none touched (the MicroThread rows have no engine header; engine/MicroThreadSleep.h used unchanged). BRIEF_DEF52's set is not touched.
Def-lane check: main repo HEAD has the same 0x009D8890 / 0x009D87F0 sources and tests, and the same engine/MicroThreadSleep.h, as the worktree.

## Running count (of 8)
| state | n | rows |
|---|---:|---|
| landed-ready | 1 | nMT 009d8690 MicroThreadReturn (after uMT, the R56-4 respell of 0x013CA894 in 0x009D8890 / 0x009D87F0) |
| held (census written, not built: context) | 1 | 00902021 PerformAction: a 6-row unit + 2 headers (HELD.tsv) |
| not attempted (context) | 6 | 00900d9e, 0073a2e0, 00742710, 00744250, 00744160, 00ee9450 (HELD.tsv) |

## Landing order
1. uMT (land_scripted; TABLE_CHANGES: replace _ActiveThread -> _PActiveScript, delete ?g_pActiveMicroThread@...; no header, no T3 line; the queue
   line `PRIORITY beh60 0x013CA894` retires).
2. nMT (batch form; manifest line already present; catalog line in oracle form, $S/batch/BEH62_bMT_oracle.tsv; no header; DERIVED lines none).
EXPECTED_MOVES_ALL.tsv: 1 move (013ca894 split_unknown -> agree_unverified, uMT). nMT moves nothing (009d8690 is already agree_pdb via its binding).

## Findings
- R56-4 form: Ego_d's PActiveScript is an S_LDATA32, a TU-static of retail's lib_microthread TU, which holds all four referencers (0x009D8620
  unlanded, 0x009D8690, 0x009D87F0, 0x009D8890; whole-PE scan). VC7.1 names a static datum in C form (`_PActiveScript`), whatever its
  namespace or type. 0x009D87F0 needs the static (an extern changes its store order), so the only single spelling is `_PActiveScript`: every row
  declares `static MicroThreadDetails* PActiveScript;`. A never-written static still loads from memory under VC7.1 /O2 (0x009D8890 unchanged).
  The mangled `?PActiveScript@MicroThread@@3PAVMicroThreadDetails@1@A` of the 2026-11-18 NAME_FIXES line would have left a split.
- Tracker: S_LDATA32 names are in no tracker name set, so the move is to agree_unverified (RULINGS_NEEDED R62-1). No descriptive line (R56-4).
- 0x009D8890 had no `// Leaf:` line, so its HEAD payload leaf is the short name and strict leaf fails at HEAD. uMT adds the line.
- 0x009D87F0's pick-any `?resize@?$vector@EV?$allocator@E@std@@@std@@QAEXI@Z` is NEQ (25 v 24) in HEAD's landed object too. It is symeq-identical,
  relocations included (7d3a9990b09c), so it is not gained (runs/uMT/evidence/PK_HEAD_009d87f0.txt).
- pk_all on all three objects against the main-repo HEAD bindings, rerun after the 23:01 landing (logs/pk_main.txt in each run): 0x009D8890 and
  0x009D8690 have no NEQ; 0x009D87F0 has only the resize copy above. The def-lane cmp still matches after that landing (sources, tests, header).
- MicroThreadReturn's test escapes the endless loop with setjmp / longjmp. Use <setjmp.h>: VC7.1's <csetjmp> does not put jmp_buf in std, and
  tests compile /Od (TCC_FAIL otherwise).
- build_batch.py needs `Class::Name` in spec column 2 for a non-Alloc row. mkbrun.py appends the leaf to spec column 5; strip it before relocsym2.
- PerformAction (HELD.tsv): BEH61's map missed both ??_G slot-0 rows (0x008FEA25 / 0x008FEF9D, made-up free functions), the PerformAction ctor
  0x008FEF8B (it binds 0x008FE95B under a third spelling), and the 327-byte re-port of 0x00935160 onto the template.
