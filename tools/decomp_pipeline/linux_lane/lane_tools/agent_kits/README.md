# Agent tool kits (saved 2026-12-08 when the two-lane run stopped)

Each lane agent of the 2026-12-06 tier-1 / naming run kept its scripts in its scratch workspace and the next agent copied them
(`$S/w23/agent<X>/tools`, briefs step 3). The scratchpad is not durable, so the last kit of each lane is kept here:
- `beh66/`: the BEH lane's kit as BEH66 left it (grading, census, link-census, vtable and witness simulators: `witsim*`, `trksim2`,
  `comdatcmp.py`, `land_check_noclaim.py` for a no-claim pre). `AGENT_NOTES.md` is BEH66's running notes.
- `def56/`: the DEF lane's kit (`gen/`) and `shim/git`, the read-only git stand-in land_check's stale stage needs inside an agent (agents run no
  git). `AGENT_NOTES.md` is DEF56's running notes.
- `earlier/`: the latest copy of every other script an earlier BEH / DEF agent wrote (139; `ORIGIN.tsv` names the agent folder),
  e.g. `relocsym2.py` and the DEF census scripts.

They are working scripts, not maintained tools: many hard-code the old scratchpad (`/tmp/claude-0/.../scratchpad/w23/...`). Before use, set
`S` to the new scratchpad and fix the paths a script names. Coordinator-side helpers are in `../coordinator/session_kit/`; the shared gates (`s_unit_check.py`, `hdrcheck2.py`,
`objcheck9.py`, `vtgate2.py`, `symeq.py`) are in `../coordinator/`. To brief the next
agents (BRIEF_BEH67 / BRIEF_DEF57), point step 3 at these folders instead of `$S/w23/agentBEH65` / `agentDEF55`.
