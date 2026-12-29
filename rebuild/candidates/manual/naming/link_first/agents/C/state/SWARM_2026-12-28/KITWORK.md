# Kit work: how a prepared kit is built, checked and gated (main, 29 Dec; read after RULES.md and the HOWTO of your lane)
Owner's order of 08:15: the prepared kits are built now. You hold your lane alone; nobody else builds or gates in it. Every check stays as it is.

## BUILD step
1. State: swarm/state/KIT.md, swarm/yes/KIT.txt, `# KITWORK` note in your prompt. Is the head of wt_coord (origin/FullDecomp-C there) newer than the base of the drafts? Then compare the files the kit replaces, its headers and the
   shared tables at both commits. If one of them changed: bring the drafts to the new head and run the chain / pretrial again. If none changed: say so with the commits and go on.
2. Build as the HOWTO of the lane says (lowload.sh first, never under 2 GB free, never above load 16). Honest stops are cured and the build repeated. A stop at a list that main has not approved word for word: state waits_for_main.
   No row, name, text or header changes beyond what main has read, unless a stop forces it; then list each change.
3. After the build: the steps of the HOWTO up to the stage sha, README with the numbers of the logs.
4. `bash $S/research/exekit.sh KIT LV` (lane 1: LV = $S/lanes/CB1/s56_KIT/lv, lane 2: LV = $S/lanes/CB2/run_KIT/lv): the BUILT objects against Fable.exe. The last line of research/rd_KIT/exe.out must be `rc 0 stage <sha>`.
5. Compare every .cpp and header of the stage with the texts main has read (research/draftread/KIT/src and swarm/hdr/KIT). Report every file that differs, with the diff in $S/swarm/kitwork/KIT.textdiff.
6. Append to swarm/BUILT.tsv: kit, lane, sha, rows, head, time, result of the pre-check, `text same` or `text differs: n files`.

## GATE step (starts at once when 4 is rc 0, 5 is `text same` or differs only in comment lines, and the pre-check stopped at nothing, or only at places approved in the note / the .ok files). Else: state waits_for_main, no gate.
7. The FULL gate of the lane, as in the HOWTO (lane 1: gatet.sh through lowload.sh, then basecommit.sh, passed.sh, research/selreadme.py; lane 2: headcmp.sh, hdrnew.py, gate.sh, gated.sh, hashes.sh). A stop: keep the folder, find the cause, cure it honestly
   (then build, sha and exekit again) or answer waits_for_main. Never start a gate again before the cause is known.
8. exekit.sh once more if any file changed since step 4. Append to $S/swarm/READY.tsv: kit, lane, sha, rows, time, end line of the gate log, path of the log. You do not store, commit, push or write to the coordination log; main does.
9. Never change a gate tool, a check or a list so that a stop goes away.
10. BUILD step, before the build: `bash $S/swarm/tool/pairs.sh` (lane 1) or calltgt (lane 2) must show no pair that fitted at HEAD and does not fit now, but those that main has accepted (RULES.md, last point).
- 11:07 (main): a check that prints too much is never answered with an own, changed copy of the check script. Run the lane's script as it is and settle each line by name, or ask main. (On the second machine a kit's "0 clashes" came from such a copy; found by its checker.) `python3 -I $S/research/tooldiff.py` compares all copies in lanes/CB1/v12/*/t.
- 12:27 (main), the start: the hold is lifted, the tickets are gone. One gate beside another is allowed only for kits without a widely read header: start every gate under the lock swarm/gate.lock, shared for ordinary kits (`flock -s /tmp/claude-0/s/912842151751/scratchpad/swarm/gate.lock bash ...`), exclusive (`flock -x`) for C_STRPARSER_1, C_NCURE_14, C_NTEXT_10. In lane 2 the lock goes inside the `bash -c` of HOWTO step 15.
- Head of the work: A_SIZE_1 to 4 (827 rows of account A, now with size mode) have landed after most drafts were made; the census is refilled. None of their rows is a row of a kit here (compared by main for A_SIZE_3 and 4), but a home of one of your copies may be among them: run the copy check on the new head, not only the file comparison.
- A kit that must wait for another one (marker in swarm/landed/) answers not_yet at once; the script brings it again later.
- Where the lane's HOWTO asks for main's yes before the gate: KITWORK.md 7 is that yes when points 4 to 6 are clean.
- Lane 2: q.sh runs again since 12:27. Folders of build output of this kit's own failed runs may be removed by you (full literal path); nothing else.
- 14:50 (main): exekit.sh ends rc 1 only because of the numbers of unnamed namespaces (?A0x........)? Write the names of the BUILT objects into swarm/kitwork/KIT/names_here.proposed.tsv (address TAB name, or name TAB address; pattern: swarm/kitwork/C_NTEXT_9/names_built.py) and run `python3 $S/swarm/tool/nameshere.py KIT FILE`. It puts the table in place only when every line has the name of its home at HEAD or in the kit. A BAD line: main decides, the tool is not changed. Then exekit.sh again.
- 14:50 (main): the lists that need main's yes (TWONAME_OK, prekit.ok, CALLTGT_OK, EXPECTED_ADD, names of unused outside copies, HOME_CHANGE, TO_STRONG) stop a build in the queue. Run those checks FIRST, before the long steps, and bring all proposals at once.
- 14:50 (main): "new unused copy differs from its home": look first whether the TABLE is wrong (C_NR3P3_1: ??0CDefString@@QAE@ABVCCharString@@@Z was bound to SetString 009D5060, the body stands at 005DF530).
- 14:50 (main): names_here.tsv holds ONLY lines with a ?A0x number and goes in only through nameshere.py. A full list of all names (C_NR3P3_1) hides what exe.py should compare.
- 14:55 (main): logs/ of a kit must hold no path of the scratch folder (C_NR3P3_1 logs/CONTROLS.txt): cut it before the gate.
- 15:00 (main): BEFORE the gate run `NOFETCH=1 bash $S/kitcheck.sh KIT | grep -E "STALE|^BAD |^SCRATCH |^ASM\? "`: it must print nothing. "ASM?" also reacts to the word volatile/naked/_emit/__asm in a NEW comment of a row source: word the comment without it (C_NR3P3_1 009c4f20). The hand-over stops on these lines after the gate, and the gate has to run again.
- 15:35 (main, wish of account A): every NEW inline control (noinline, forceinline, inline_depth, auto_inline, optimize) stands in the README ABOVE "## 1", with the row's address and the name of the device in the same line, and why. Run `python3 -I $S/swarm/tool/inlctl.py KIT` when the README is made; it must end "0 not named on top". It compares the stage with HEAD of wt_coord.
- VT_GONE.tsv (main, 29 Dec 16:0x): test a line with the KIT's reloc_bindings.tsv, not HEAD's: the gate runs vtgate2.py on HEAD's object with the kit's table installed, and a binding the kit deletes changes what it finds.
