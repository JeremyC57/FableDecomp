# STATE ED5 (kit C_NCURE_14, continuing account C)
- ORDER (coordinator, 31 Dec): C_ONE_16 (account C, 148 rows, do not edit its rows) lands BEFORE this kit. Now only: lay on the present head, join headers, compile, tests, copy checks, 3d/6/6b on trial objects.
  HOLD the final build and the full gate until the coordinator says C_ONE_16 landed; then move to that head and take engine/CEngineSceneMap.h from it (its text + this kit's additions).
- 2026-12-31 06:05 base head bc50a4b7e3. Work folder $S/lanes/ED2/nc (cmp.py: kit texts against base 355139f4fb and head; result: no row or test of the kit changed at the head; headers CEngineScene.h and CPersistContext.h did).
- next: lay.py -> /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/lanes/ED2/nc/a (head) b (kit) -> edits.patch; trial compile
- laid (nc/lay.py; overrides in nc/ov; CEngineScene.h = C's text, verified against the head: -3/+14; CPersistContext.h joined, head's InitClearMode kept). No switch, include or HAND line of the kit needs C_ONE_16's headers/rows.
- running: nc/hdrproof.sh -> nc/EQUIV.tsv; nc/trial.sh -> nc/one/ROW.txt
- QUESTION for the coordinator: the builder wants the 3 new compiler flags (00afe9b0 00c3d7b0 00c754a0) already in the tree's catalog, but stops when build_candidates.ps1 is changed; C made a local commit for it (flagcommit.sh). I may not commit.
- header proof (nc/EQUIV.tsv, 58,980 rows, all landed rows, head bc50a4b7e3, CEngineSceneMap.h without C_ONE_16's change): 22 rows differ, see report whether all in the kit. one.py: 126 of 126 non-unwind rows MATCH/RELOCATION_MATCH (one.py cannot judge the 5 unwind rows).
- ov/e/00c754a0.cpp: comment line "// Flags: /EHsc" (C's text said none, the catalog gets /EHsc).
- next: nc/tbuild.sh = TRIAL build with the builder, without the 3 flag rows -> nc/kits/C_NCURE_14 ; log nc/tbuild.log
- ANSWER coordinator (flags): dangling local commit as in rebuild/candidates/manual/naming/link_first/agents/C/state/WINDDOWN_2026-12-31/C_ONE_16/laying/one03/t/flagcommit.sh (separate GIT_INDEX_FILE + commit-tree, on the head built on, ONLY the 3 CompilerFlags lines of rebuild/build_candidates.ps1; no ref, no push; worktree may be detached on it). Stage and patch must not hold build_candidates.ps1; change goes in through CATALOG_EDITS.tsv; before hand-over show base = real origin/FullDecomp head and pre-check/full gate run from that head; README: each flag needed, with measurement. Same again on the head after C_ONE_16.
- header proof: 22 differing rows, ALL in the kit, 0 outside.
- FINDING: 00bb1760 needs its line in rebuild/oracles/pad_align.tsv (list of A) with the new symbol ??_GCEngineSubPrimitive2DSprite@@UAEPAXI@Z (places unchanged); leafeq refuses it until then -> question to the coordinator; left out of the trial build.
- census entries missing for 22 rows -> nc/census.sh (drv.py on wt_ed2 at HEAD text, as lfc/census_rows.sh)
- census entries filled (24). nc/flagcommit.sh [head] makes the dangling flag commit (checked: 3 added lines, nothing else); trial base 210652c497 on bc50a4b7e3.
- 06:39 C_ONE_16 landing started. Trial build 2 running (nc/tbuild.sh; without 00bb1760): log nc/tbuild.log. After it: git checkout --detach to the real head.
- FLAGS measured (nc/flag/*.txt, own function RELOCATION_MATCH with AND without each flag; the flag is for copies): 00afe9b0 /Gr: copies 00440f00 276 bytes = home, without 279; 00afe6f0 203 / 216; 00afe7c0 308 / 321 (all three reached by the row's own function). 00c3d7b0 /EHsc: 00c3d9a0 84 / 124. 00c754a0 /EHsc: 00c75410 36 / 38.
- nc/view = tree of links with the kit's headers (for one.py while the builder uses the worktree)
- 06:55 C_ONE_16 LANDED (27b5211bbe). Move to origin/FullDecomp; final build and full gate free. A_SHADERCTOR_1 (00a5d870 0098b860 00a5ebe0) may land soon: move base if before the gate; at most 2 compiles meanwhile.
- pad_align.tsv line of 00bb1760 changed by the coordinator (on origin/FullDecomp): the row STAYS in the kit, name the point in the README.
- trial build 2 (old head): 125 rows proven, 0122a20a tracker mismatch only (stale datum witness), 5 unwind rows needed MODEL.tsv (added).
- 07:12 REAL build running: worktree on the flag commit bb241193ee (parent = real head f3747b4b8a; nc/base.txt), 'bash build.sh C_NCURE_14 kit_C_NCURE_14/edits.patch --headers --kit-id C_NCURE_14', log lanes/ED2/build_C_NCURE_14.log. After it: strict.sh needs the edits standing; then checkout --detach f3747b4b8a (or newer) before pre-check/gate.
- kit_C_NCURE_14/extra holds the hand files (ORACLE_EDITS etc.); still missing: DATUM_WITNESSES.tsv, README, EXPECTED_MOVES.
- A_SHADERCTOR_1 landed 71faf05b48: gate from the newest head; queue empty, 3 compiles allowed. nc/steer.py = switches measured again (nc/steer.tsv)
- nc/pieces.tsv: every steering piece of text taken out once, measured again (22, all needed). nc/steer.tsv: 125 (row, switch) pairs; only CCODALISTENER_LIFETIME and CCODAOBJECT_CTOR in 00c3d7b0 change nothing in the object (declarations of the class's constructor).
- 07:26 REAL build done: 131 proven, 0 left, 7 predicted moves (0122a20a mismatch = datum witness). Kit folder $S/codex_review/kits/C_NCURE_14. Next: strict.sh, DATUM_WITNESSES, restore, checkout newest head, finish.sh, README, full gate
- strict 138/138 (on flag commit fc8cc27daa over real head b97ff61249, stage files). Worktree is back on the real head. Running nc/finish2.sh = finish.sh without strict; log lanes/ED2/finish_C_NCURE_14.log. NEVER run finish.sh again after restore: it overwrites logs/strict_leaf.log
- MODEL_TESTS: removed 0121a7ca 0121f86f 01228ed8 (their tests link the row object); 28 left. finish2 running (pk step at 07:48)
- 07:55 finish2: tests 131 PASS, 7b gained 2 = thin rows with own parent, 6b 0 clash, 4c 0 BAD, vthead 0 refused, orph 0. STOPS: pk NEQ 4 (lanes/ED2/pk.txt), self_multi_check (out_C_NCURE_14/SELF_MULTI.txt)
- 08:05 added by hand: 4 RENAME lines (~CBaseObject->~CMyBaseObject 0x00CACAF0, copy ??1CDeferredCommand only; builder's file = nc/RENAME.builder.tsv), 2 SELF_MULTI_OK lines (00caf230, 0122adb0). Rerunning pkgate + pre-check (log finish3.log)
- 08:12 tracker of the pre-check: 00cdbdc0 = agree_descriptive (DESCRIPTIVE line stays; EXPECTED_MOVES changed), 0122a20a = 4w not in pre-check. FULL GATE started from real head b97ff61249: log lanes/ED2/fullgate_C_NCURE_14.log out lanes/ED2/full_C_NCURE_14. Then README, tidy, hand-back
- 08:17 README generator nc/readme.py + readme.in (fill gate.tsv with gate lines). Gate in step 5+, 4b and 4w passed
- 08:32 gate run 1: steps 0-8 all passed, stop at step 9 book: RESERVED.tsv not in my sparse worktree (log fullgate_..run1.log). Put HEAD's file there, run 2 started -> same log name; out full_C_NCURE_14
- 08:58 FULL GATE GATES_PASS on b97ff61249, stage 9f3ab57868. Next: README fill, tidy, advisor, hand-back
- 09:08 KIT COMPLETE: README filled, logs in, _work moved to lanes/ED2/work_C_NCURE_14, tree clean on b97ff61249. Left: advisor, final base check, SubagentHandback
- 09:25 ALL DONE, handing back

# ORDER 2 (after C_NCURE_14, accepted, landing 09:11 UTC): C_ONE_06 (split 50-70 rows: 06A, 06B..), then C_ONE_12, then leftovers. 1) table of all split names ($S/oc/split.tsv) in keep/ED2. LAND_PRE=1 enough, full gate only for datum witness. Send row list per kit + MAY list early via SendMessage to main. Hand back when first part ready.
