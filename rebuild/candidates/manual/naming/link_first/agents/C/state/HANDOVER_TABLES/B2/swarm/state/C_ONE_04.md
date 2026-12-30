# C_ONE_04 state (30 Dec, 07:29): PREPARED but for gate step 6b on the trial objects; nothing built, no commit
- Kit input: swarm/names1b/in/C_ONE_04 (173 rows + thin 00bed440 00c6be60, 14 changed headers, 2 new, 5 tests, README.md), header diffs swarm/hdr/C_ONE_04, laid on head 6e57aed113.
- After a new head: `bash move.sh` (whole chain to the pre-check and pk5, log w/move.log), hdrproof.sh, vt.sh, sel.sh, 6bs.sh, readme.py, swarm/drypass.sh. After a text change: steps.sh, two4.sh, 6bs.sh.
- Text scripts n1..n6.py, own switches ownhdr.py, new headers newhdr/. Overlay mount ov/t: umount at the end, then rm -rf ov.
- 6b waits for swarm/sixb.lock: ahead/6bs.sh, result ahead/log/6bout.txt, end word ahead/log/6bdone.

Older entries (oldest first):
# C_ONE_04 (30 Dec, 04:27): preparation started, folder swarm/names1b (copy of the pack), W = wt_census (read only, flock -s lanes/census.lock)
- 04:29 setup OK at f691d7344b3c32cc7c0f28eef8bcde0a588685bb; 137 of 171 texts right (88 grade 1, 49 grade 2) in w/C_ONE_04, 34 to write (lk1.sh = run under the census lock; chk.py for grades)
- 04:32 hand texts: n1.py (order n1, n2 ..), own switches ownhdr.py; bash go.sh ROWS compiles and grades; 12 of 34 right
- 04:36 all 34 written texts right; running g1.sh (one try for grade 1 of the 49, w/C_ONE_04.g1)
- 04:38 n3.py = whole stage w/C_ONE_04 again from texts/ and the hand texts (python3 n3.py; then leaf.py); g1 try: 0 of 49 to grade 1. Now: real tries with shared headers for 27 local definitions that stood at HEAD under other names (n4.py)
- 04:40 `python3 n4.py` (runs n1..n3) then `python3 leaf.py w/C_ONE_04 @kits/C_ONE_04.rows` = the stage from nothing. 34 hand texts and 24 more texts with shared headers in place of local classes; own switches in ownhdr.py. Next: redo.sh (grades, trial objects, tests, tables, copies, input folder)
- 04:47 own tree for sim/pre-check/6b: names1b/ov/t = OVERLAY MOUNT over wt_census (mount -t overlay, lowerdir wt_census, upperdir ov/up, workdir ov/wk; own .git with alternates, shallow, index copied). Writes go to ov/up only; hold census.lock shared while using it; umount ov/t at the end, then remove ov. Scripts ahead/*.sh as in names1/ahead
- 04:49 all 171 rows grade 1 (112) or 2 (59); tables.py TABLES ok; copyhome 59 of 59 hold; tests 171 pass (166 alone, 5 with the object, respelt by fixtests.py). steps.sh = all of that again
- 05:03 first pre-check ran (only the tracker list was missing). Joined: 00ed4420 (inline member respelt), 00becba0 (switch of a copy out) in n5.py; dead table lines w/TABLE_ADD.keep; steps.sh now ends with the input folder in/C_ONE_04 and the Fable.exe proof
- 05:05 message of C (04:47): localm.sh + eqdry.py before hand-back; n6.py = local_models STOPs (two NEW headers in newhdr/: engine/CWaterSeaGenerator.h, libpk/CRACBuffer.h; go.sh copies them after hdrmin)
- 05:07 RULING of C: local_models.py must end OK, no exception: shared header with switch; twice needed = once in the header; else the file leaves the kit (HEAD text, home and callers together, note row, flags, lengths)
- 05:16 localm OK (3 REVIEW), eqdry: 7 rows leafonly (w/leafonly.keep). next: two4.sh pre-check
- 05:57 PRECHECK_PASS (206 moves, EXPECTED_ADD 163, RESIDUAL_ADD 1); equiv_check on 3584 readers: 0 differ. next: run6b, pk5, class tables, drypass, README
- 06:22 6b run 1 held the shared census lock 23 min (cold symbol cache): stopped by me; cache seeded from lanes/CD2/orphan_cache, now in slices of at most 9 min (6bs.sh)
- 06:39 read swarm/for_agents.txt (one real try per new local class incl. 'also in' and full specialisations; 6b one at a time under swarm/sixb.lock)
- 06:43 00cb72a0 (vector, pair) and 00d87cb0 (CQ_HeroSoulsNostroScript.h, new switch .._ENTITIES_ONE) on shared headers too; left: CClock 00c2d0f0, CRegistryKey 00c73820 (no header). now steps.sh, eqdry, two4, then ahead/6bs.sh (takes swarm/sixb.lock)
- 06:44 wt_census moved to c2554414ac (C_NCURE_6 landed, C_ONE_03 handed over): no common row, test or header; base moved, all steps run again
- 06:55 C: no newly made unused copy that differs from its home (compare with HEAD's object); C_ONE_01 and C_ONE_03 land first: check common rows/headers/old names (kit folders agents/C/kits/..)
- 06:58 wt_census moved again (6e57aed113); move.sh lays the kit on the present head and repeats all steps (w/move.log)
- 07:25 move.sh done at 6e57aed113: PRECHECK_PASS, pk5 0 findings with the kit's table deletes (pk5t.sh); 6bs.sh started (sixb.lock); next hdrproof.sh, readme.py, drypass.sh
