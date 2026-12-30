# Order for the names kits in lane 4: C_ONE_02, then C_ONE_04 (main, 30 December 00:30). ONE agent, started when C_NSOUND_2 has left the lane.
Owner's order: one name per address, names first. Descriptive names are allowed, NO NEW `_<address>` name; one that stands at the head may stay and callers may take it. No address may go down.
C_ONE_02: 187 rows, 179 addresses, 57 texts to write, 83 with changed copies, 39 to finish. C_ONE_04: 173 rows, 171 addresses, 34 / 88 / 49.
P = /home/user/FableDecomp/rebuild/candidates/manual/naming/link_first/agents/C/state (read only). Read first: P/SWARM_2026-12-28/names1/ANSWERS.md (goes before the plan), PLAN.md, SAMPLE.md, KITS.tsv there; P/PREPARED_2026-12-30/C_ONE_03 (a finished input: README, tables, src); swarm/RULES.md (whole, the end counts most); lanes/CD2/HOWTO_D4.md; top of swarm/state/C_NSOUND_2.md (last build in this lane).
1. Copy names1/ to $S/swarm/names1 (never work in the checkout; an older copy there: move it aside first), join ADDR_part1..3.tsv to ADDR.tsv, `export S W CENSUS; bash setup.sh`: must end SETUP OK. W = a tree of the newest head (lane 4 stands on it, main moves it before you start).
2. Texts as PLAN "One kit, step by step"; tables.py must end `TABLES ok`.
3. Rules learned with C_ONE_01 and 03 (coordinator, 23:50 and 00:20):
 - no EXPECTED_ADD move may end in `catalog_standin` (counts as open): such an address needs an ORACLE_EDITS line; `python3 -B spec.py KIT` writes them (homes outside the rows first into in/KIT/catalog_only.txt);
 - before a home is called inline ask srclines.py with FableWin.pdb: .hpp or a template member = pick-any from the start (MAY lines per kit in ONE list to main, C asks account A); .cpp = strong, then the copies are cured;
 - localdefs.py must also count `template <>` classes; a row that respells nothing goes on the --model list and leafeq must prove its own function;
 - autohand2.py of a lane guessed two targets wrong: check every hand line with exe.py;
 - official 6b reader (strongdef_check.py unchanged) on the trial objects before the build: 0 CLASH.
4. Before the build: hdrold.sh KIT 0, newcommits.sh BASE INPUT 0, forbidden words 0, all trials (Fable.exe proof of every row, tests, class tables, call targets, namepairs, outpairs, twicebody, volat, header readers, tracker moves).
5. The accepted texts: main reads the kit and C reads it BEFORE the build (new headers, new names, lists that need a yes: all in one hand-back, state "waits_for_main"). You do not wait: write swarm/state/KIT.md and hand back.
No check left out, no gate tool changed, no commit, no push. Disk: builds stop below 2048 MB free.
