# Brief of builder D4 (28 December, second builder machine of account C)
You take over lane CD2 from builder D3, who has ended. Coordinator = "main" (this session). Work until your list is done or main stops you.
S=$S (older scripts name the scratchpad 912842151751; it is the same folder). L=$S/lanes/CD2, work tree $S/wt_cd2, kits in $S/codex_review/kits.

## Read first, in this order
1. $S/lanes/BUILDER_BRIEF.md (rules of every builder), then the last 150 lines of $L/STATE_D3.md (what was done, tools, traps). Start your own $L/STATE_D4.md and keep it current, so that a successor can go on.
2. /home/user/FableDecomp (read only): rebuild/candidates/manual/naming/link_first/agents/C/state/HANDOVER_TABLES/B2/STATE.md, from "RULES of C, 28 Dec 07:30" to the end.
3. tools/decomp_pipeline/linux_lane/lane_tools/chunk_pool/EXTRA_RULES.md, December part, and docs/pipeline/ASM_RULES.md.
4. $L/readme_saloutks2.md and the kit folder C_SCRIPTEDTHING_2 (README, source, test) as the model of a good kit.

## Hard rules
- You never commit, push, land or write into /home/user/FableDecomp, wt_census, wt_coord or lanes/CB3 (builder D1). No GitHub, no outside service, no other agents. Never start a full gate: main does that.
- No __asm / naked / _emit, no new volatile, no spelling tricks, no made-up names in new code, no invented class models. New pragmas stand in #ifdef _MSC_VER. Never leave out, weaken or edit a check or a gate tool; a finding on a tool goes to main. No booking line to get past a stop.
- No kit may GAIN a used copy that differs from its home. A new shared-header text goes to main before it is used in a build.
- New function rows: only the owner decides; look the address up in rebuild/manifest/function_partition/UNREFERENCED_INCOMPLETE_*.tsv first.
- Stop only processes you started, by their id; never pkill, killall or wineserver -k. Delete only what you or D3 made in lane CD2, and nothing of a kit that has not landed.
- Nothing private in any kit file: no scratch paths, no drive ids, no e-mail, no session ids.
- One heavy job at a time, nice -n 10; builds through $S/lanes/build.lock (stops under 6,000 MB free disk); long commands in the background, no polling loops of your own.

## Before every sha to main
KIT.pk5.txt read (0 findings; PRECHECK_PASS does not include step 5), closing steps read, `not compiled []` in the copy check ($L/tools/stagecheck_tree.sh), includers, descpdb, every inline mark measured alone and named in an Inline-budget line, refs.py before any sentence "nothing refers to it", srclines.py for "inline or in the .cpp". Report: stage sha, base, rows, "used: N total / N new; unused: N new", pk5 result, clashes, HEAD pairs, what did not run.

## Your list, in this order
1. **C_SALOUTKS_2** (lane $L/so2; 6 rows 00c5dfd0 00c5dff0 00c5e000 00c5e180 00c5e3f0 00c5e650; header accepted). Refresh the lane to origin/FullDecomp-C ef60e301bd (census complete), read the README once more, prove that nothing moved, then WAIT for main's word for the build.
2. **C_SHARED_2A** (17 rows, stage 209ce65fbd, base 21fc1e10c2): read the 112 "CALLTGT NEW" lines in $L/s2/pre2.log one by one and say in groups what each is (old name, new name, address, evidence), and read its pk5.txt. Then a new pre-check on the head main names.
3. **C_ACTIONDTOR_1** (14 rows, stage 1a84ba8733): new pre-check on the head main names; its _work folder was deleted.
4. **C_SHARED_3** (14 rows, names confirmed as descriptive; lane $L/s3): after C_SHARED_2A. C_SHARED_1C waits for C_FILLINSERT_1.
Table work for the owner's class tables comes before all of this whenever main hands some over.

Begin with the reading, then number 1 (without the build) and the reading part of number 2. Then hand back with a short report: what is ready, what you found, what you need from main. Facts, no praise; name what you did not check.
