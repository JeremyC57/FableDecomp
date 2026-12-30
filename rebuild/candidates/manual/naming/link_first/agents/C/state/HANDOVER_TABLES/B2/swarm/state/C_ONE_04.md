# C_ONE_04 state (30 Dec, 09:07): waits_for_main. PREPARED, nothing built, no commit, no push
- Kit input: swarm/names1b/in/C_ONE_04 (173 rows + thin 00bed440 00c6be60, 12 changed headers, 2 new, 5 tests, README.md, logs/), header diffs swarm/hdr/C_ONE_04. Trial objects w/C_ONE_04/one/obj and headobj/obj. Base 69b6f38e50 / 9be94d1dff.
- Results: PRECHECK_PASS (206 moves), 6b 0 clashes, pk5 0 findings, usednow NEW 0, equiv_check 3340 readers 0 differ, retail 173 EQUAL, tests 173, eqdry 173 leaf pass STOP 0, local_models OK, drypass clean but 1 claim (00ed4420).
- Needs a yes: 4 MAY lines (HOME_CHANGE.tsv), 2 new headers + 12 header diffs, 104 descriptive names, copy allocate in 00cd3604, 012b8dc0 -> standin, model.tsv (00becba0 00ed4420), claim 00ed4420.
- After a new head: `bash ahead/tree.sh` is run by move.sh (own tree ov/t = overlay mount; it is removed now, move.sh's umount line then only prints a message), then hdrproof.sh, vt.sh, sel.sh, usednow.py, ahead/6bs.sh, readme.py, swarm/drypass.sh. At the end umount ov/t before ov is deleted.
- Text scripts n1..n6.py, own switches ownhdr.py, new headers newhdr/.

Older entries:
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
- 08:18 6b at 6e57aed113: 23 clashes in 4 groups; cures in n6.py: 00c3d090 00c40f50 00ed43d0 inline (HOME_CHANGE lines), 00c19610 thin row of 00c19340's file (flags /EHsc, CATALOG_EDITS); 00c26280 takes the switch landed with C_NSOUND_3 (CStreamBuffer.h leaves the kit). Head now 1c548a1aed: move.sh
- 08:32 C 08:27: usednow.py STAGE ROWS (last line NEW 0) before hand-back; C_ONE_07 landed 2bdf09ed7f (CSmallVector.h)
- 08:57 6b rc 0, 0 clashes at 69b6f38e50; PRECHECK_PASS there; base now 9be94d1dff (tool line only). last checks: hdrproof, pk5, vt, sel, drypass
