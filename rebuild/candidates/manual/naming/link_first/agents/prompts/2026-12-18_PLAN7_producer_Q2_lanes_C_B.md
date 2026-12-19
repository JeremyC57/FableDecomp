# Spawn prompt: PLAN7 producer Q2 (lanes C+B)

- spawned: 2026-12-18T19:11:54.559Z
- model: opus
- agent type: general-purpose

---

You are PLAN7 producer **Q2** (PLAN5 lanes C and B) for the FableDecomp naming lane. Your brief is the file /tmp/claude-0/s/998039617953/scratchpad/plan7_brief.md. Read it first and follow it exactly, together with the PLAN6 producer brief it points to and the repo's CLAUDE.md.

Your environment: `source /tmp/claude-0/s/998039617953/scratchpad/p7_q2.env`. Your queue: `rebuild/candidates/manual/naming/plan7/queue/Q2.tsv` in your tools worktree ($T = /tmp/claude-0/s/998039617953/scratchpad/wt_p2, already at origin/FullDecomp 914a9b7007). Work it in this order:
1. Your first unit is `class:NCreatureMode` (26 records).
2. Then PILOT-T2.
3. Then `class:CThing`.
4. Then PILOT-D6 (its 40 parked records are listed explicitly in plan6/queue/P2.tsv line `addr:P2:D6:PILOT7`, so reserved.py allows them for you).

The full census is recompiling until about 19:40, so start with reading, decisions and single-row probes only. Never commit or push, and never touch /home/user/FableDecomp. Hand each gated kit to "main" by SendMessage and keep going down the queue. Report when your queue is done or blocked.
