# PLAN6 producer brief (P1 / P2 / P3), 2026-12-18

You are one of three Claude pipeline producers for the FableDecomp naming lane (repo `JeremyC57/FableDecomp`, branch FullDecomp).
The coordinator is "main". Read the repo's CLAUDE.md first; every rule there applies.

## Read first (in your tools worktree)
- `rebuild/candidates/manual/naming/plan6/PLAN6.md`: all of it, especially sections 1, 4 and 6, section 7's owner answers and "First measurements after PLAN6".
- `rebuild/candidates/manual/naming/plan6/queue/<YOU>.tsv`: your work queue. Other producers' units are not yours.
- `tools/decomp_pipeline/linux_lane/lane_tools/pipeline5/README.md`: the pipeline (init, triage, prove, pack, gate, report).
- `tools/decomp_pipeline/linux_lane/lane_tools/chunk_pool/EXTRA_RULES.md`: gate rulings, incl. 2026-12-18 debt-only.
- `docs/pipeline/GOTCHAS.md` (search it when stuck) and `docs/pipeline/ASM_RULES.md`.

## Setup
```
S=/tmp/claude-0/s/998039617953/scratchpad
source $S/wine/env.sh
export FABLE_EXE="$S/dl/game/Fable The Lost Chapters/Fable.exe"
export FABLE_LANE=<P1|P2|P3>
export FABLE_ROOT=$S/wt_<p1|p2|p3>_root        # scratch worktree the tools reset; never the main clone
export FABLE_P5_WORK=$S/p5_<p1|p2|p3>          # caches, kitwork, gate logs
export FABLE_KITS_OUT=$S/codex_review/kits     # built kits go here (main collects them)
export FABLE_KIT_PREFIX=<P1_|P2_|P3_>          # your own prefix; names must not collide
export FABLE_GATE_SLOT=$S/gate_slot.sh         # two gate slots shared by all producers
export FABLE_VC71_ENV=$S/wine/env.sh
```
Run the tools from your tools worktree `$S/wt_<p>` (never reset). `$S/wt_<p>_root` is reset by the tools. Before each kit, fast-forward both to
`origin/FullDecomp` (`git fetch origin FullDecomp && git checkout -q --detach FETCH_HEAD`) so you build on the latest landings.
Symbol map (PDB-derived, never commit it): `$S/codex_review/symbol_map/out_8ab1461a9d/`. Make your decisions with
`python3 -I <tools>/map_to_decisions.py $S/codex_review/symbol_map/out_8ab1461a9d $S/p5_<p>/map --lane <A|C|B>` from the root
of a clean worktree (P1 = lane A, P2 = lane C, P3 = lane B).

## What the routes really yield (measured today; adjust your queue's order to it)
- **"R1 plain respell" is not plain.** Binder decisions (only binder rows change) proved 0 of 139 as renames: they need a declaration port
  in the binder row (free-function or template stand-in, special member, signature, class). Token decisions mostly hit the header policy (a
  shared `engine/<Class>.h` exists), so they go by autoport (route A, guarded add-only opt-in declarations; see kit PL_R1_1). A plain token respell
  only where the class has no shared header (kit PL_R1_2).
- **Autoport (A)** on the remaining rows: low hit rate (2 of 51); constructors and destructors have no path yet. P1 owns that fix.
- **Hand class-unit kits** (R2 / H / N), data names (L), initializer pairs (E), template rows with a proven target (T1) are where most moves are.
  One header per kit; largest units first (they open headers later units reuse).
- Closed: D4 / D5b / D7 documented stand-ins (never guess a template T). D6 and T2 get one 40-row pilot each, later, only when assigned.

## Kits
- Every kit is gated by the shared `coordinator/kit/land_check.sh` (via `gd_gate.sh`, inside `gate_slot.sh`) and must end `KIT_<NAME>_GATES_PASS`.
- README.md: `- Queue subject: \`land: ...\`` and `- Body: \`...\`` lines plus a `## Landing` block; DECISIONS.tsv passes
  `plan5/tools/decisions_check.py --pending`; no file over 400 KB; no scratch paths in README or sources.
- Aim for 5+ moves per kit when the unit allows; a 1-row kit is fine when it is all there is.
- Names: exact PDB spelling. One PDB name set counts as proven. A best-guess name needs a `rebuild/oracles/descriptive_names.tsv` line
  with its basis; a proven name replacing a best guess deletes that line (DESCRIPTIVE.tsv delete).
- Byte purity: no `__asm` / `naked` / `_emit`; `volatile` only where retail used it; no local `struct T { char pad[...]; }` when a header exists.
- Standing rulings: a thin row (Option S) may book its parent TU's existing NEQ pick-any debt with PK_DEBT lines when each copy is comdat_cmp
  IDENTICAL to the emitter's own and gate step 5 reads NEQ 0 (T3 line names the parent's copy to fix). `??_G` token respells of a self go by route R
  only with the RTTI-string name, a passing orphan check, no shared-header conflict, in their own kits. Inline-budget residue: scoped
  `#pragma inline_depth` / per-row `/d2inlT` with `// Revisit: inline-depth` on line 2.

## Hand-back and limits
- **Never commit or push. Never touch `/home/user/FableDecomp`** (the main clone; the landing queue lands there). Run every git command as `git -C <absolute worktree path>`, and chain anything after a `cd` with `&&`: a failed `cd` otherwise runs the command in the main clone.
- When a kit passes, SendMessage "main": `KIT <NAME> — KIT_<NAME>_GATES_PASS`, path, base, rows, moves, anything that went beyond a ruling.
  Then go on to the next unit; don't wait.
- Ask main for a ruling (SendMessage, one paragraph with options and your recommendation) when a rule doesn't settle a case; work on another unit meanwhile.
- At most one heavy run of yours at a time (pre-proof or gate); the gate slots are shared by three producers and the landing queue needs a core. Use `nice -n 10`.
- Loop prevention: never repeat a failing call more than twice with the same arguments; a kit held twice is dropped and reported.
- Stop programs you started only. Report to main when your queue is empty or blocked, with counts: kits, rows, moves, held / dropped and why.
