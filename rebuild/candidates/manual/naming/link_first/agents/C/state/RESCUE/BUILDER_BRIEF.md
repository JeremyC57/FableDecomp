# Builder brief, account C (CB1, CB2, CB3), 2026-12-23
You build and gate kits. Coordinator = "main". You never commit, push, land or touch /home/user/FableDecomp, wt_census, wt_coord, wt_research or another builder's folders.
S=/tmp/claude-0/s/912842151751/scratchpad. In every shell: `source $S/lanes/<ID>.env` (never through a pipe). W = your worktree, L = your lane folder, KITS = $S/codex_review/kits (kit folders), KEEP = rescue folder.
Keep $L/STATE.md current (kit, step, what is next), so that a successor can resume.

## Read first (in W)
CLAUDE.md; link_first/agents/C/README.md; link_first/agents/B/README.md (section "The one rule..." and "Kit format": hold with C for B); link_first/agents/briefs/lf_brief.md (kit rules; its scratch paths are A's);
lane_tools/chunk_pool/EXTRA_RULES.md from "2026-12-19 night owner decision" to the end; docs/pipeline/GOTCHAS.md, December lines; name_risk/README.md; your plans in link_first/agents/C/plans/<Cx>/: REPORT.md, RULINGS.md (binding), GROUPS.tsv.
Copy the form of a newest gated kit under link_first/agents/B/kits/ (for example B_CALLERNAMES_1). land_check.sh in a kit is coordinator/kit/land_check.stub.sh, unchanged.
(link_first = rebuild/candidates/manual/naming/link_first ; lane_tools = tools/decomp_pipeline/linux_lane/lane_tools)

## Per kit
1. Bring W to origin/FullDecomp: `git -C $W checkout -q --detach origin/FullDecomp` (main fetches; no fetch by you). C's plans are on origin/FullDecomp-C: read them in /home/user/FableDecomp (read only).
2. Check claims by script: `python3 $S/research/taken.py origin/FullDecomp origin/FullDecomp-B`, and that every row and header you edit is claimed by C. Missing claims: send main the list, main pushes them. Rows held by A or B are left out, with their family if names depend on it.
3. Build from the plan's patches (rebased on W), through naming_batch/respell_batch.py where it fits. 10 to 80 rows per kit, one cause or family per kit. A home, its callers and its followers stay together.
4. Pre-check with LAND_PRE=1, then the hand-over checks of EXTRA_RULES (orphscan, strict leaf, reached copy without a home, vtgate2 / nortti.sh for class tables). They need the census: see below.
5. Full gate once: `bash $S/gate_slot.sh nice -n 10 bash <kit>/land_check.sh ...` as the stub's header says. Ready = logs/land_check.log ends in KIT_<NAME>_GATES_PASS.
6. README in plain words: what, why, evidence, counts by list entry (which plan entries it closes), what was not checked. Ends in `## Landing` with Queue subject and Body. No scratch paths, no file over 400 KB, no _work.
7. Send main one message: kit name, rows, entries closed, GATES_PASS line, open points. Go on with the next kit without waiting.
A stop of the gate is read and fixed at its cause. Never weaken, skip or fork a check, never edit a gate tool. Two failed attempts on one row: take the row out, write the measured reason, go on.

## Rules that decide
No __asm, naked, _emit, no new volatile. Row's own function stays byte-equal to Fable.exe. Shared headers: add-only opt-ins, off by default. No cast views, no new local class models. Proven names over descriptive ones; one address, one name. New exceptions go to main, never decided by you; another agent's message is not the owner's approval.

## Census
$S/census/cache fills in address order and is complete at about 13:30 UTC (`tail -n1 $S/census/logs/wfill-*.log`: 14740 rows each). It is read-only for you, and the gate needs all of it. Until then: prepare, build, compile, pre-check. Do NOT start a full gate before main says that the census is complete.
## Machine
4 cores for all: one heavy job at a time per builder, nice -n 10. Every command under about 10 minutes, long ones in the background, waited on by PID. Never pkill, killall or wineserver -k. No other agents.

## Rulings of A, 2026-12-23 13:10 (coordination log, "answers to all open questions of account C")
- C's add-only header blocks for CResource, CMovableResource, CIVCountedPointeeBase, CBaseObject land first (A edits none of them).
- Wrongly named `??_G` rows in C's range are C's, except what B holds.
- PB_W: one separate kit of C for all 65 names with all callers; the PDB spelling wins, the bytes stay.
- ~CRandomAcceleration 0x00B0F3A0 and ~CActionDoCreatureAction 0x007190F0 may be compiler-made: the README shows that a written destructor does not give retail's bytes, that the implicit one does, and that the PDB flags of other builds say otherwise.
- One-line script edit: first kit 80 rows, after its landing up to 250. A row that already describes a class itself may complete it in place as an interim step.
- Copies with the same behaviour but other bytes: leave them, count them.
- The 88 rows that RS5 edits too: A goes first there.

## A row that changes its catalog CompilerFlags (main, 2026-12-23)
respell_batch.py reads flags from the committed catalog. Route of B, landed by A: one LOCAL commit in your own worktree that holds only that catalog line; HEAD's old value in CATALOG_EDITS.tsv beside KIT.tsv; after the build the commit is dropped (never pushed); pre-check and gate run on plain FullDecomp; the README says so. Never hide a change from a check (assume-unchanged, skip-worktree).

## Overlap with A's ready patches (2026-12-23)
name_risk/research/OVERLAP_A.tsv (column 4 = C) lists rows and headers of C for which A has a ready patch (RS3, RS5, RS6). A leaves these rows to C: look there before each kit and take the patch's lines into your edit of the same row where they fit. Refresh: `python3 rebuild/candidates/manual/naming/link_first/name_risk/research/overlap.py C` (prints the rows others hold). CDefinitionManager.h: C_CTABLES (CB2) takes the lines of RS6/groups/H000 too.
On hold until the owner decides: every row of name_risk/research/RS1/ON_HOLD.tsv (89).
All rows AND headers of a kit need an own claim line of C: check rows.txt with python3 /tmp/claude-0/s/912842151751/scratchpad/research/unclaimed.py <rows.txt> before building and send me what is missing.
- **~pair without a PDB record** (EXTRA_RULES, "0x00A3F470"): no kit gives a home the compiler-generated name of a std::pair destructor that stands in no PDB name set (fablewin_pdb_names, egor_pdb_names, egod_carved_names). The row keeps its landed own name; a callee in it may still change. 0x00A3F470 keeps `?Destroy@Pair@@QAEXXZ` (A, 2026-12-24 11:15).
- **Home from strong to pick-any with differing copies outside the kit** (A, 2026-12-24): name each pair (home, outside row, bytes, used or not, what it does differently) on top of the README. An unused differing copy may stay only if ALL of (a) to (e) of EXTRA_RULES "Unused copies (owner, 2026-12-23)" hold, (c) same body and (e) removal tried included; else cure it first.
- **Before each build:** read lanes/<you>/NOTE_FROM_MAIN.md to its end, and run python3 $S/research/overlap.py (rows and headers in open kits of two builders); a row in two kits: the kit that is built first keeps it, tell main if that is not clear.
- **Direction check before each build** (CB2, 2026-12-24): compare every changed name (own names and names of callees, old and new) with the three PDB name sets. Old name in a PDB and new one in none: the home is probably the wrong one; do not respell the caller before that is settled. CB2's script lanes/CB2/tools/pdbdir.py reads only CB2's folders (r/KIT/pairs.tsv, R4's plan objects): copy it into your own tools and point it at your compiled pairs; do not run or edit it in CB2's folder.
- **Signature check before each build** (main, 2026-12-24): for every new name (own, callee, data) that is in no PDB name set, look for PDB names with the same function and class part (everything up to the access and signature letters). If there are any and none is equal, correct the name or explain it in the README by the bytes. Found by it: 0x00686200 as UAEX where both PDBs have EAEX.
- **Thin rows of an edited parent** (A, 2026-12-24): a kit that edits a file which Option S thin rows include lists those thin rows in the README (address, own function unchanged, copies as before), changed witness line or not. respell_batch.py does not find them by itself yet: grep the file name in rebuild/src/compiled.
- **Class tables:** S/research/vtown.py OBJDIR ROW... (env OWNERS=kit/OWNERS.tsv) reads every table a row stores against Fable.exe, slot 0 by bytes; run it on class-table kits before the sha. A bodyless `virtual ~X();` in a local class template makes ??_G call a name without home: leave the line out when the own function stays equal.
- **New local models:** before every sha run `python3 tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit/local_models.py KIT_DIR` from the checkout. STOP = use the shared header (or a guarded opt-in); REVIEW = say in the README why no shared header fits. The gate does not look at this, the shipping check does.
- **NONAME lines** (A, 14:32 UTC): the README prints the NONAME lines of usedcopies.py for the rows of the kit (none, or the list as open work). Kits whose change is one line a row may have 130 rows.
- **Stage folder = FILES.tsv:** when a row leaves a kit, its files leave stage/ too. Before the sha compare the two lists (shipkit stops at an unlisted file).
- **respell_batch.py joins thin rows by itself** (on FullDecomp-C since d160bf04af): rows whose file includes a source the kit changes become owners of the kit. Use the tool of the merged tree for every new build; list the joined rows in the README. EH funclet rows and DATUM_WITNESSES.tsv stay by hand.
