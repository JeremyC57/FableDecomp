# Agent DEF74 (2026-12-09): the naming queue after the PRIORITY blocks, then the large leftovers (resume after DEF73)

Read `BRIEF_DEF73.md` in this folder first (and the briefs it names): environment, rules, gates and hand-back form apply to you unchanged, with
these differences.

- Your dirs: `A=$S/w23/agentDEF74`; `W=$S/w23/wt_T1B2` (read-only, NO git at all, not even read-only commands; at the main HEAD named in
  your start message).
- Resume point: `pending/2026-12-09_def73_held/` (README.md, AGENT_NOTES.md, AGENT_DEBT / FLAGS / HELD / NAME_FIXES) and the batch READMEs
  `batches/2026-12-09_landing_def73_*`. The work dir `$S/w23/agentDEF73` (tools, runs) is read-only for you; copy its tools and repoint them.
- **Agent NFB31 runs at the same time** in `$S/w23/wt_BEH69` / `$S/w23/agentNFB31` on the GameCODA sound rows: do not touch either, and take
  no queue line on a `CSal*` / `CCoda*` row.
- Keep your reading short: DEF73 spent most of its context on orientation and closed only four runs. Read the brief chain for rules, copy the
  tools, then start; open older notes only when a run needs them.
- Disk is tight (under 2 GB free): delete every sandbox when its gate pass ends; keep your dir under 300 MB.
- Budget: hand each closed run back by message at once; stop starting runs at about two thirds of your context. Small runs first.

## Scope, in order (one run each)
1. The next open lines of `rebuild/candidates/manual/naming/NAME_FIXES_QUEUE.tsv` after the PRIORITY blocks, cheapest first, A rows only
   (a line is open when it has no `landed` / `done` annotation; rowchk every row; skip lines blocked by an open T3 line and list them).
   This is the main scope: aim for as many closed queue lines as the context allows.
2. Small flagged fixes from DEF73: 0x009F0240 and its binder 0x009F02C0 (non-PDB GetSectionDesc spellings); 0x009F0E30 / 0x009F0D90 (stand-in
   map instances); T3 nf303 0x009F7250 (looks stale: prove it and say so; the coordinator removes the line).
3. The full re-port of 0x0070A570 (plan in `pending/2026-12-09_def72_held/AGENT_HELD.tsv`; mind T3 nf311 on 0x006CB010).
4. A shared header for CTCFineDialogue only if a PDB layout exists; then 0x0093D580's two declarations.

Not yours: 0x0055F710 and the duplicate SetConnectionDetails line (asked of B), run lstpb 0x007C5080 (held behind B's T3 line), RN71-2 / RN71-3
holds, 0x00698840 (T3 nf300), 0x00C46860 (R-NFB16-2, owner), and every owner question listed in BRIEF_DEF64.
