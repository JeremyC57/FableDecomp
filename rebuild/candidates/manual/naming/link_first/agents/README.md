# Link-first agents: hand-back of 2026-12-19 08:00

Owner order (2026-12-19 08:00): "ask agents to stop and push all in progress work to repo. including the prompts for each agent", "and any tools".
Every agent stopped and wrote a state file and a tools list. The coordinator (Account A, main chat) collected them here. Agents never commit; main made this commit.

Agents at the stop:

| Agent | Model | Work | State |
|---|---|---|---|
| LF1 | opus | group 1 collisions below 0x00900000 | `state/LF1/STATE_LF1.md` |
| LF2 | opus | HOLDS, group 3, group 2 from 0x00900000 | `state/LF2/STATE_LF2.md` |
| LF3 | opus | group 1 collisions from 0x00900000 | `state/LF3/STATE_LF3.md` |
| LF4 | opus | group 2 wrong bindings below 0x00900000 | `state/LF4/STATE_LF4.md` |
| MC2b | fable | huge quest-script `Main` functions (missing code) | `state/MC2/STATE_MC2.md` (MC2b section at the end) |
| CX1 | fable | the 952 Codex-released link-first items (`state/CX1/cx1_list.tsv`) | `state/CX1/STATE_CX1.md` |

## Layout
- `prompts/`: the spawn prompt of every agent started for PLAN6/PLAN7, missing code and link-first. That is 14 prompts, taken verbatim from the coordinator's Agent calls, with model and date.
- `briefs/`: the briefs those prompts point to:
  - `lf_brief.md` (link-first rules and rulings);
  - `cx1_brief.md`;
  - `mc_brief.md` (missing code);
  - `plan6_producer_brief.md` and `plan7_brief.md` (kit format, gate, names);
  - `link_chunk_REPORT.md` (the earlier prove-only pass);
  - `stop_msg.txt` (the stop order).
- `env/`: each agent's environment file. Paths are the Linux lane's scratch layout (`$S` = the session scratch dir; see `docs/BUILDING.md`).
- `state/<AGENT>/`: STATE, TOOLS and notes files, as each agent left them.
  - Large work lists (copies of `LINK_BREAKING_OPEN` rows with HEAD spellings) are left out. They regenerate from the queue files; the names are in `coordinator/dropped_lists.txt`.
  - `state/FABLE_HOLDS.tsv` and `state/SUMMARY.md` are the missing-code holds and summary.
- `coordinator/`:
  - `rule3_pilot.tsv`: the 20-home EXTRA_RULES rule 3 pilot (slots, homes, kits, status).
  - `rule3_followups.txt`: items held for the owner's decision after the pilot, and tool fixes to make.
  - `codex_notes.txt`: the Codex-held kits, released at 07:30.
  - `holds_cleared.txt`: HOLDS.tsv lines cleared since the 2026-12-19 refresh.
  - `inflight/`: each agent's in-flight addresses at the stop. These are the rows of its unfinished kits; `CX1_owned.txt` is CX1's whole list.

Unfinished kits (built or planned, never gated) are under `rebuild/candidates/manual/wip/2026-12-19/<AGENT>/`, text sources only (no objects, logs or sandboxes).
Tools are under `tools/decomp_pipeline/linux_lane/lane_tools/link_first/`:
- `coordinator/`: kit checker, kit commit and queue helpers, the landing runner, the gate slot;
- `agent_tools/<AGENT>/`: the private scripts, header patches and edited tool copies of each agent. Files identical to the repo's own lane tools are left out.

## Resume
1. Read the agent's STATE file. Each kit section gives the next step, usually a rebuild at a fresh head and then a gate.
2. Re-gate every wip kit on current HEAD before queueing it. None of them has a valid GATES_PASS.
3. Keep the rulings in `briefs/lf_brief.md` and `docs/HANDOFF.md` (2026-12-19 entries):
   - rule 3 home changes stay inside the 20-home pilot until the owner decides;
   - only naming work that blocks or breaks linking is in scope;
   - Codex is unavailable, and its reservations are released (`p5cfg.py` takes `CODEX` in `FABLE_LANE_ALSO`).

## Resuming after the 2026-12-19 stop (all agents stopped, queue empty)

- Coordinator scripts: `tools/decomp_pipeline/linux_lane/lane_tools/link_first/coordinator/`. These are `landq3.sh` (landing runner), `commit_kit_wt.sh` (queue a kit), `kitcheck.sh`, `wine_env.sh` and `handback/collect.py` (agent hand-back collector). They expect a scratch dir `$S` with linked worktrees (`wt_coord` for coordinator edits, one per agent) and the Wine VC7.1 setup from `docs/BUILDING.md`.
- Landing queue state: `coordinator/landq/landq.txt` (queue) and `landq.done` (landed kits). Every queued kit has landed.
- In-flight claims: `coordinator/inflight/*.txt`. `CX1.txt` still claims the addresses of CX1's 10 unfinished kits; clear or reassign it before starting a new producer.
- Missing code: `coordinator/missing_code/FABLE_HOLDS.tsv`. Every hold is SOLVED (0x007A4660 landed `96c388c7ff`).
- Link-first: continue from `state/CX1/STATE_CX1.md` ("CX1c wind-down") and `docs/HANDOFF.md`. Prompts for every agent run, including CX1c and MCHb-d plus the rulings sent to CX1c, are in `prompts/`.
