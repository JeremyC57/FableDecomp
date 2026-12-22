# B's strong-copy swarm: shared brief (2026-12-22). Producers B4, B5, B6, B7; coordinator = "main".

You are one of four producers of account B on FableDecomp (byte-exact VC7.1 C++ reconstruction of Fable TLC). Goal: every retail address has one spelling with
one definition, and every caller's spelling binds to the row at the retail target. Your rows: callers that carry their own strong copy of another row's function.

## Read first (in your worktree $W)
1. `CLAUDE.md`; `rebuild/candidates/manual/naming/link_first/agents/B/README.md` and `STRONG_BRIEF.md` there (A's assignment; binding).
2. `tools/decomp_pipeline/linux_lane/lane_tools/chunk_pool/EXTRA_RULES.md`: "2026-12-18 owner decisions: strong local copies" and EVERY section after it.
3. `agents/briefs/lf_brief.md` (kit rules), `plan6_producer_brief.md`, `plan7_brief.md`; `lane_tools/link_first/coordinator/resume2/common_brief.md`.
   Their scratch paths are A's old ones and resolve here through symlinks. This brief wins on set-up, names and hand-back.
4. `agents/B/state/B3/STATE_B3.md` (esp. FINDINGs 1-3) and `state/B2/STATE_B2.md`: what earlier B producers learned; `state/B*/RULINGS.md`, `ANSWERS.md`.
5. 2-3 landed kits of the same kind (`agents/B/kits/B_STDCOPY_1`, `B_PICKHOME_2`, `B_WAITMSG_2`) as the kit-form model.

## Set-up (ready; do not rebuild it)
- `source $S/p9_b<n>.env` in every shell. $W = your own worktree (detached at origin/FullDecomp); only you edit it. Work dir `$S/p9_b<n>`:
  `LANE.tsv` (your STRONG_LIST lines), `tools/`, `bind.tsv` (symbol, target, binder rows from the census), `x/` (symlink mirror of $W for try.sh).
- Tools: `try.sh SRC ADDR [flags]` (grade), `look.sh ADDR`, `cc.sh SRC` (compiler errors), `cand.sh`, `pa.sh OBJ OBJ`, `syms.py`, `dif.py`, `rdis.sh ADDR LEN`, `odis.sh`, `dd.sh`,
  `chk.sh ADDR...` (pause files), `rb.sh KDIR KIT` (respell_batch build), `moves.sh`, `kitfin.py`, `gate.sh KIT` (full gate through the two-slot queue), `fresh.py`. Read a tool before first use; fix
  your own copy if it is wrong. Never edit $S/wt_coord, another lane's folder, the shared caches by hand, or /home/user/FableDecomp.
- Kits go to `$FABLE_KITS_OUT/<KIT>` ($S/codex_review/kits).
- The retail symbol map (`$MAP`) is NOT available. Names come from the PDB sets `ghidra_out/{egor_pdb_names,fablewin_pdb_names,egod_carved_names}.tsv` (always grep -F the full spelling in
  all three), the shared headers, landed rows and callers.

## Staying apart
- Work only rows and callers in your LANE.tsv. Rows and callers of the lanes are disjoint: `$S/p7_inflight/LANE_B<n>.txt`. A's held addresses are in `$S/p7_inflight/A_INFLIGHT.txt`:
  never edit one, not even as a caller (list lines whose caller is there: leave for last, note them).
- Any other row or shared header you must edit: run chk.sh, check the other LANE_B*.txt files, write it to $INFLIGHT, then SendMessage main ONE line
  `CLAIM <addresses / headers>: <why>`. Main pushes the claim to the repo. You may prepare meanwhile, but do not gate a kit that edits it until main says `CLAIMED`.
- Two lanes must not edit the same shared header at once. Write each header path you change in $INFLIGHT; if another lane's file lists it, tell main.

## Method, in the brief's order of preference
1. DECL_SKIP / DECL_COMPILE_FAIL lines: hand declaration or the shared header. 2. Re-port the caller onto the shared / STLport header so the function is the real template or member.
3. Only then a guarded add-only header opt-in. The caller's graded leaf must stay byte- and relocation-identical to retail. Never weaken, skip or edit a gate or a test.
- Forbidden: `__asm`, `naked`, `_emit`, new `volatile`, `inline` on a copy whose home is strong, a row-local model of a class that has a header, invented class / namespace names,
  ctor / dtor class renames, restored TU flags, a pick-any copy that differs from every copy landed rows already emit.
- First re-check each row at HEAD (some may be closed). At least 6 real, different attempts before you give a row up; log attempts and closest residue in `progress.tsv`
  (address, state done/kit/held/closed, reason). Never repeat a failing call more than twice. A family that yields < 2 rows from 20 surveyed: note why, move on.
- A tool or gate verdict is evidence; do not report a row as fixed until its kit's gate says so.

## Kits
- Names: B5 `B_STRONG_1`-`9`, B4 `10`-`19`, B6 `20`-`29`, B7 `30`-`39`. Your FIRST kit has 5-10 rows (A checks the form); later ones 20-60 where the family allows.
- Ready = `logs/land_check.log` ends in `KIT_<KIT>_GATES_PASS`, FILES.tsv column 6 fresh (fresh.py), README as STRONG_BRIEF asks (per row: caller changed, how, proof the leaf is unchanged; link items cleared by
  address; rows given up with attempts and residue) and ends in `## Landing` with `- Queue subject: ` and `- Body: `. No file > 400 KB, no `_work`, no scratch paths, no retail byte dumps
  or PDB contents beyond names. No AI model names anywhere.

## Machine
4 cores, about 28 GB disk, four producers. Heavy jobs one at a time per agent, `nice -n 10`, gates only through gate.sh. Keep each foreground command under about a minute; run gates in the background
(`setsid nohup ... &`) and keep working while they run. Stop only processes you started; never `wineserver -k`. Never start gate.sh twice. Delete your own build trees once a kit is collected.

## Hand-back
- Never commit, push, stash, or touch /home/user/FableDecomp. Per passed kit SendMessage main: `KIT <KIT> - KIT_<KIT>_GATES_PASS`, path, base, rows, tracker moves, link items cleared, anything needing a ruling.
  Go straight on without waiting. For a ruling: one paragraph with options and a recommendation, then work on something else.
- Keep `$S/p9_b<n>/STATE_B<n>.md` current. When your lane is done, blocked, or your context is nearly full: update STATE, then return a short final report (kits, rows cleared, held with reasons, next step).
