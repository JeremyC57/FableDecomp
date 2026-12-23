# SR30 paused 2026-12-23 19:18 (owner: save usage). Nothing of mine is running; the queue file is empty (its last content: k/queue_paused.txt).
Work folder for all commands: `cd $S/sr/SR30/oo/k`. One job at a time. Everything left at once: `cp queue_paused.txt queue.txt; nice -n 19 bash runq.sh > runq4.out 2>&1`
- `bash part.sh KIT rows.. ; bash gate2.sh KIT` = grades, tests, targets, copies, lmpre, vtpre, selpick; read with `bash sum.sh KIT`.
- `python3 -B fresh.py KIT` (are grades made from the present texts), `python3 -B stale.py KIT` (base texts), `nice -n 19 python3 -W ignore -B out6b.py KIT`
  (outside copies of new selfs), `nice -n 19 python3 -W ignore -B strong.py KIT > st_KIT.txt 2>&1` (LNK2005 pairs), `python3 -B cpall2.py KIT`, `python3 -B closes3.py KIT`.
strong.py does not read every copy of a name without a known home (K3_7: 675 of 9452); the test link in the gate stays the proof. Texts, lines, home changes: this folder.

## K3_5 (14 rows, with B6): READY
All checks ran on the present texts, base texts current at 19:17. strong.py: 0 clashes, but with at most 8 copies read per name.
NOT done: the wider rerun, it crashed on an object a builder removed (script fixed): `strong.py K3_5`.
## K3_7 (19 rows, B7 waits): NOT READY, one STOP
Ran on the present texts: 19 of 19 match, tests PASS, WRONG 0, 101 used copies equal and 59 as at HEAD, vtpre OK, closes 9, strong.py 0 clashes.
- STOP (selpick and out6b): landed push_back 00cd3e7b, outside the kit, uses its own copy of ??0CScreenFilterSThingByPass@@QAE@ABU0@@Z (30 bytes v 27 of 00cd2ae2).
  Untried idea: 00cd3e7b is compiled with optimize("y", off), which may be the 3 bytes; declare the constructor away there or take the row in on the shared headers.
- lmpre: OK; its 1 new local model is the marked emit helper in 00f37ad0 (REVIEW).
- kfl: headers.patch loses its CGPUScratchBufferTextureManager.h part, new texts 00f37ad0 00cd2ae2 00f37970, K3_7_HOME_CHANGE.tsv (2 lines).
## K3_10 (29 rows): NOT READY
Only single trials (match) ran for the new units 00b22530 00b22670 00b1f200 and for 00b2efb0. Tests and all kit checks are missing for the present texts, and the thin rows
00b20b60 00b21a00 00b1b4d0 00bbbdb0 were never compiled as thin rows. The 26-row version was clean except 7 strong clashes, which these texts are meant to cure. Missing:
`bash part.sh K3_10 00bbbdb0 00b20b60 00b2efb0 00b21a00 00b22530 00b1b4d0 00b1f200 00b22670; bash gate2.sh K3_10`, then strong.py, out6b.py, stale.py, cpall2.py, closes3.py.
Conditions: after B_OWN_4 (home 0041c090; else 00b2efb0 leaves the kit), K_LEFT_3 (00b97cb0), B_FILLN_1 (00b95f60); then closes3.py and base texts again.
## K3_13 (14 rows): NOT READY, 2 runs missing
Ran on the present texts: 14 match, tests PASS, WRONG 0, 37 used copies equal and 2 as at HEAD, lmpre 0 new, vtpre OK, selpick 0 STOP, closes 5. out6b names only
00af0880 and 00af08d0, thin rows of the kit's own 00aee560. Missing: `part.sh K3_13 00af2c50 00b05890; gate2.sh K3_13` (their HEAD objects are older than HEAD), `strong.py K3_13`.
## K3_3B (8 rows): NOT READY, no kit run yet
Only single trials ran. Its three headers were dropped, HEAD has them now. Missing: `bash ready.sh K3_3B; bash gate2.sh K3_3B`, then strong.py, out6b.py, stale.py; kinds of its homes unchecked.
Also open: K3_10B (3 rows): `bash ready.sh K3_10B; bash gate2.sh K3_10B`, `strong.py K3_10B`; NOCLOSE_ANSWER.tsv lines of K3_10 rows, K3_13, K3_3B.
