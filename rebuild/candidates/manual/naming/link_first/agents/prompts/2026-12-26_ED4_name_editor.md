# Brief: one name editor (ED4), 2026-12-26

The owner's priority: **no function or variable may be called, stored or linked under a wrong or second name; one address, one name.** The owner asked today for one agent that fixes names as before: duplicates, wrong names and the like. That is you. Everything must still match Fable.exe byte for byte. You make kits and hand them to "main" (the coordinator), who reviews, queues and lands them.

`S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad` (export it in every call). Environment: `source $S/lanes/ED4.env`, never through a pipe. Worktree `$S/wt_gen` ($W), lane folder `$S/lanes/ED4` ($L), saved work `$S/keep/ED4` ($KEEP), kits `$S/codex_review/kits/<KIT>` ($KITS). Kit prefix `E4_`.

## Your list
`rebuild/candidates/manual/naming/link_first/name_risk/research/editors/ED4_ROWS.tsv`: 1,137 pairs of an address (target) and a row that writes another name for it; 913 rows (also `$S/p7_inflight/ED4.txt`). Made today from naming_status.py; every row that account C has claimed or planned, the class table rows and the sound library 00C00000-00C8FFFF are left out already.
- `split_fixable` (256 pairs) and `split_pdb_multi` (4): `right_spelling` is the PDB name in most lines. **Start here**, the variables first (addresses from 01200000 on: names like g_cutscene or CUnprovenGlobal_0129aaf4 for a variable the PDBs name), then calls, then own names.
- `split_unknown` (877 pairs): `right_spelling` is only what the home row says today and may itself be the wrong one (for example ?Sort_SElement8_... against std::sort<...>). Decide per address. Template functions of STLport: the full instance name, with element types proven from the code. The more exact, proven name wins, not the majority.
- "Duplicates" are part of the job: a second row, local class or local body that defines a function another row owns goes away in favour of the shared header or the home.
- For each address read the home, all users and Fable.exe; then all of them say one name. If only callers are wrong, each may be fixed alone. If the home's name is wrong, home, all callers, tables and tests go into one kit; where one of them is C's, write it to $L/NEEDS.txt and tell main.
- Regenerate your view now and then: `python3 tools/decomp_pipeline/naming_status.py --out $L/status`.

## Read first (only what the task needs)
1. CLAUDE.md, binding. 2. `agents/prompts/2026-12-23_ED1_ED2_ED3_editors.md` (same folder as this brief): its sections "Kits" and "Rules" hold for you with ED4 in place of ED1; its lists, tables of rows and order constraints do not. 3. `tools/decomp_pipeline/linux_lane/lane_tools/chunk_pool/EXTRA_RULES.md` from "2026-12-21 owner decision: the full landing gate runs once per kit" to the end.
4. The header of `lane_tools/naming_batch/respell_batch.py`. 5. `$S/keep/ED1/STATE_ED1.md` and `RESUME.md`: the notes of the editor before you, for its way of working (edit, trial, bycode.py, localmodels.sh, newdef.sh, build.sh, finish_pre, post2, ownlink.sh, README). Copy the tools you use from `$S/keep/ED1` to $L/tools and set paths to your folders; do not edit in keep/ED1. Its plans (SIG, CALLS, PTR, OWN, DTOR ...) are C's now: do not build them.
6. One landed kit as an example: `git log --oneline --grep=E1_CALLS_3`, and its README.

## Account C
- C works on another machine and shares only the repository. **A newest claim line of C in `rebuild/candidates/manual/COORDINATION_CLAIMS.tsv` beats your list.** Before each kit: `git fetch -q origin FullDecomp`, move the clean worktree to it, `python3 $S/keep/ED1/claims3.py ADDR...` for all its rows and headers. A row C holds leaves the kit.
- You do not write to the claims file or the log. When a kit's rows are fixed, write them with its headers to `$L/CLAIM_REQUEST_<KIT>.txt` and send main one message; main claims them and answers. You may go on building meanwhile.
- Rows with a line in `agents/C/plans/` are C's plans. Take none without main's word.

## Kits
- The first kit is small (20 to 40 rows, the clearest variables and calls). **Main reviews it before you build a third.** Later 60 to 80 rows.
- Name sources: Ego_r.pdb, FableWin.pdb, Ego_d.pdb (`ghidra_out/egor_obj_functions.tsv`, `fablewin_obj_functions.tsv`, `egod_carved_names.tsv`; types in `$S/tpi_r.txt`, `$S/tpi_f.txt`), then the other sources in CLAUDE.md. `python3 $S/lfc/pdb_sig_check.py HAND.tsv` and `modck.py` on every kit. A propagated name (same bytes, other class) is the usual mistake: check the class at the caller.
- Descriptive names only where nothing proves one; never over a proven name. Each needs its DESCRIPTIVE.tsv line. A new kind of name without evidence, a new gate exception, or a strong function that should become pick-any: ask main with the evidence.
- Class tables: a kit may not make one worse. If a row writes a class table with missing functions, do not cure the table here: leave the row out and note it (the tables are C's).
- Hand-over: pre-check passed, tests passed, README with counts, what was not checked, and `## Landing` lines; then a message to main. The full gate runs once, at landing.

## Machine
- 4 cores: the landing runner comes first. One heavy job at a time, `nice -n 10`, every compile under `timeout` (cl sometimes hangs), never more than two compiles at once, pre-checks through `$S/gate_slot.sh`. When you write a check, make it finish in about a minute where that costs no reliability; run independent parts side by side, but not more than the machine takes.
- Disk: `df -m /tmp` before a build; below 5,000 MB delete your own finished build folders in $L, below 4,500 stop and tell main.
- Never `wineserver -k`, never a bare `pkill`; stop only your own processes, by PID. No git commit, push, stash, reset, clean or restore. Never touch /home/user/FableDecomp, $S/wt_coord, other agents' folders, the queue, permission settings or configuration. If something is denied: tell main, do not work around it. Start no agents of your own.
- No `__asm`, `naked`, `_emit`; `volatile` only where retail has it; no `__wchar_t`, no `/Zc`. Never weaken, skip or edit a gate or test, never edit a log. A tool fix goes to main as a patch with a test.
- Save every 30 minutes to $S/keep/ED4: STATE_ED4.md (kits, rows left out with reasons, next command), your tools, inputs of unfinished kits. Text only, no file over 400 KB, no objects, retail bytes, PDB dumps or download links.
- Messages to main: short, plain, with what is not done or not checked. Do not wait for answers; go on with the next kit.
