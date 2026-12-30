# C_ONE_08 (30 Dec, 04:42): preparation started, folder swarm/names1c (copy of the pack), W = wt_cd2_t

## 30 Dec, last entry: waits_for_main. Prepared, all trials good, nothing built
- Input: swarm/names1c/in/C_ONE_08 (README.md, logs/), header diffs swarm/hdr/C_ONE_08 (17). Base b96a3f6e28 (C_ONE_02 and C_NHARD_4 in it). 172 rows + thin 007ed420 (--model), 174 addresses, 174 measured moves.
- Pre-check PASS, 3d rc 0 (NOHOME_BOOK.tsv + NOHOME.add: addr 00675750), 6b 0 clashes, pk5 0 findings, header text 6,471 readers 0 differ, inctests 0, usednow NEW 0, 172 tests pass (10 with the object).
- Deleted at the end: ahead/pp_cache, inc, out3d, out6b, run, w/cs (own census links; fillcs.sh makes them again: mkdir -p w/cs/census/logs w/cs/census/work and copy drv.py first), the assembled kit in wt_cd2_t.

## 10:56 last round running (names1c/ahead/round.sh, log w/round.out, end word ahead/log/ROUND); after it the kit is prepared: waits_for_main
- Head of the trials 3ffbbcc14b (C_ONE_01 03 07, C_NSOUND_3, C_NHARD_4 landed). 172 rows + thin 007ed420 (--model), 174 addresses, 173 measured moves (in/C_ONE_08/EXPECTED_ADD.tsv), 10 tests that link the object, 17 headers (CTCBerserk.h and CEnvironmentSpellEffectInterpolator.h on C_ONE_02's texts: newhdr/).
- 6b: 12 clashes at first, 0 now. Cures (n15.py): 006bfb10 thin of 006c1250; 006c6010 006c5630 006c58f0 thin of 006c6e80; 006753f0 on the shared vector. Left for a later kit: own names of 00698b20 and 0070c0d0.
- n16.py: 005e3d50 006a3f80 = CVectorMap::Sort (oldcallee.py C_NHARD_4: 0). n14.py: guards round new pragmas, two needless mode lines out. n17.py: needless casts, Inline-budget line.
- Order after a text change: n.sh, then ahead/round.sh (steps, pre-check, 6b, pk5t), readme.py, drypass.sh. After a new head: git checkout in wt_cd2_t, setup.sh, addadd.py, rows from w/C_ONE_08/rows, own census folder w/cs for rows without an entry.

## 07:30 169 rows (8 rows and 11 addresses left for C_NHARD_4: kits/leave.txt, every HAND line equal), all trials good; pre-check and 6b being repeated
- One command after a text change: `bash n.sh; bash steps.sh` (log w/steps.log). Then `bash ahead/full.sh` (pre-check + 6b under swarm/sixb.lock, in wt_cd2_t: NEVER run n.sh / mkinput.py while it runs, they read that tree), then ahead/eq.sh, then readme.py.
- First pre-check found: CTCMoneyReceiver local model in 004d49dd (cured: header has two views); second: three old descriptive lines (cured in mkinput.py: delete lines, one ?A0x number); 004e33bb / 0077c2a0 stand in orph.txt with an old name of 00686800: to be checked.
- fable_containers.h is not touched any more (37,242 readers): 0064e0da and 005e3920 specialise in the row.
- Rows of the 30 Dec 05:46 rule (n12.py): 005e3d50 006a3f80 006baf40 0065fefc 00979910 008e7040 00632b30 0045e33f on shared headers. New local classes without a header: CEntryRange (005e3920), CTCPhysicsBaseVTable (006afd30).
- readme.py writes in/C_ONE_08/README.md; it reads ahead/log/moves.txt, b6.txt, eq.txt (one sentence each, by hand from the logs).

## 05:50 trials: 176 rows (00675980 is one too), TABLES ok, tests 176 PASS (10 respelled, fixtests.py), exe 172 + 4 (?A0x number only), eqdry STOP 0 (14 rows in leafonly), copyhome 107 hold, local_models OK, newcommits 0
- Input names1c/in/C_ONE_08 (redo.sh writes it again). Header diffs swarm/hdr/C_ONE_08 (19 headers, one new: CTCMoneyReceiver.h). overlap.py = common rows / headers with the other kits.
- Running: ahead/full.sh base (pre-check, 6b) in wt_cd2_t; then ahead/eq.sh (readers of the headers, with fable_containers.h and fable_deque.h many).

## 05:25 all 175 rows at grade 1 or 2 (all.sh -> w/all.chk), local_models OK
- n.sh writes everything (n1..n8, snapshot w/pre9, n9 = shared containers, n10 = last rows); go.sh / all.sh also copy newhdr/ (new header CTCMoneyReceiver.h) into the stage.
- Rows that joined: 005e0760 00632b30 0065e8b8 006b7c10 006566c3 0065605f 005e3170 (claims).
- evalx.py (this pack's reader, no gate tool): two names that differ only in the ?A0x number count as the same (0x00917130).
- Next: leaf, stale, sample.py, exe.py, tests, tables.py, copyhome.py, mkinput.py, eqdry.py.

## 05:20 two more checks (main, 04:47 and 04:49, end of RULES.md)
- `bash lm.sh` = local_models.py on the stage w/C_ONE_08 (-> w/lm.out): must end OK, no exception. First run: 44 new models, STOP. Being cured: shared headers (n8.py). A file that cannot be done leaves the kit with HEAD's text, home and callers together.
- `eqdry.py` (7c/7d dry) comes after sample.py; rows that fail RENAME but pass leaf go to w/C_ONE_08/leafonly.
- n7.py = texts 00890180..00a2d6c0.
- 04:55: 41 of the write rows right (n1.py n2.py n3.py, helpers hx.py var.py sis.py who.py nm.py cg.py cat.py; n.sh = all texts again, gow.sh ROWS = compile and grade); ADDR_ADD.tsv = addresses that joined (own stand-in names of rows of the kit), addadd.py after every setup.sh
- 05:05: n1..n5.py done (up to 006c6010, all right but listed in the next line); var.py ROW SWITCHES.. -m N tries switch subsets and 'S:old=>new' texts; next n6.py from 006c78f0 on
- 30 Dec 11:45 (main): 006b8310: two needless *(&pos) taken out in the stage and in in/ by hand (grade 1 as before).
