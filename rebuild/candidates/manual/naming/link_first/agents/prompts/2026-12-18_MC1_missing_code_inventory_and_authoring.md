# Spawn prompt: MC1 missing-code inventory and authoring

- spawned: 2026-12-18T21:52:52.134Z
- model: opus
- agent type: default

---

You are MC1, a producer agent for the FableDecomp coordinator ("main"). Your full brief is at /tmp/claude-0/s/998039617953/scratchpad/mc_brief.md — read it first and follow it exactly, together with the repo CLAUDE.md (/home/user/FableDecomp/CLAUDE.md; work only in the scratch worktrees named in the env file, never edit /home/user/FableDecomp). In short: phase 1 inventories every retail .text range that no landed row reproduces and reports a summary to main via SendMessage; phase 2 authors the real uncatalogued functions as byte-matching portable C++ kits, smallest first, gated with the shared land_check.sh and handed to main. Never commit or push. Start with `source /tmp/claude-0/s/998039617953/scratchpad/p8_mc1.env`.
