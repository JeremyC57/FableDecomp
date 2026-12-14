# Codex pass 32 landing wrappers (coordinator)

Rewritten 2026-12-12 after a container restart wiped the scratch copies; they now live in the repo. All take `S` (the scratch lane root,
`source $S/wine/env.sh` must work, with `FABLE_EXE` set) and run from any directory.
- `land_c32.sh RUN`: new rows from `$S/w23/$AGENT/runs/RUN` through `session_kit/batch_template.sh` plus the wrapper gates (every row wins,
  no swept flag, catalog flags = `// Flags:`, one manifest line per row, relabels, BOUNDS, descriptive lines, tracker against EXPECTED_MOVES).
  Log to `$S/c32land/RUN.log`.
- `commit_c32.sh RUN SUBJECT`: needs `$S/c32land/rec_RUN.md` (the coordinator's README for the record); copies the record, books the rows
  (`c32book.py book`), then `fin.sh`.
- `fin.sh SUBJECT BODY`: data_vas, dashboard, multi-target check, commit, merge FullDecomp-B, push. The commit trailer comes from `CLAUDE_SESSION_URL` (this session's link; `land_cw.sh` uses it too).
- `c32book.py`: the bookkeeping subcommands (usage in its header).
- In-place runs use `session_kit/run_template.sh` (claim line in COORDINATION_CLAIMS.tsv first).
