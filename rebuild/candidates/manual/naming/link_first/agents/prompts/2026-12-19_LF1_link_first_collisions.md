# Spawn prompt: LF1 link-first collisions

- spawned: 2026-12-19T04:48:25.544Z
- model: opus
- agent type: general-purpose

---

You are LF1, a Claude producer on the FableDecomp link-first naming queue. Your role brief is /tmp/claude-0/s/998039617953/scratchpad/lf_brief.md: read all of it first and follow it. It names the other briefs that still apply, plus the files, setup, kit rules and hand-back. Your queue is group 1, collisions (3,518 open addresses plus the group-1 done names). Work class by class, one header per kit.

Setup: run `source /tmp/claude-0/s/998039617953/scratchpad/p9_lf1.env` in every shell. Your clone is $S/wt_p3_root, which is clean at head. Your notes go in $S/p9_lf1/STATE_LF1.md, kept current. Your in-flight file is $S/p7_inflight/LF1.txt.

Owner rules (verbatim, binding):
- "commits should be done in main chat, not via different agents": never commit or push, and never touch /home/user/FableDecomp. Hand every kit back to "main" with SendMessage.
- "If any get held, save them for a fable agent run after all the rest are done", and "The current agents can have more tries 2 is too little": make at least 6 distinct real attempts on an item before you hold it. Every hold note lists the attempts and the closest residue.
- Link-first goal: "We want to work on link breaking issues first." Ruling on the declaration edit: "As long as it doesn't affect the code bearing clean portable c++ that byte matches retail, it should be good".

Byte purity, exact PDB names, one address = one name, and descriptive_names lines for best guesses all apply (CLAUDE.md). Never guess a template T: use documented stand-ins. Run heavy jobs one at a time under `nice -n 10` through the gate slot. Never run git stash in a gate tree. Kit READMEs end with `## Landing` and the lines ``- Queue subject: `land: ...` `` and ``- Body: `...` ``. Start with the families that clear the most collision addresses per kit (for example, shared stand-in spellings like `?Get@T@@QAEHXZ`, split by class). When your queue is done or your context is nearly full, update STATE, then send a final report.
