# Link-first resume brief (2026-12-19 night): common to CX1d, LF5, LF6

You resume the link-first naming lane of FableDecomp (byte-exact VC7.1 C++ reconstruction of Fable TLC, repo JeremyC57/FableDecomp, branch FullDecomp). The previous coordinator session stopped every agent at 2026-12-19 08:00, and its CX1c at 20:41, and pushed all state to the repo. This is a new container and coordinator. The coordinator is "main".

## Scratch layout
- Scratch: S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad.
- The old scratch path /tmp/claude-0/s/998039617953/scratchpad is a SYMLINK to S, so every old env file, tool and brief path resolves unchanged. Write new paths as $S.
- Present in $S:
  - wine/ (VC7.1 RTM + QFE, env.sh), dl/game/.../Fable.exe, census/cache (see "Census" below);
  - the agent env files p8_*.env and p9_*.env, the briefs (lf_brief.md, cx1_brief.md, plan6_producer_brief.md, plan7_brief.md, mc_brief.md);
  - gate_slot.sh (2 slots), rule3_pilot.tsv, rule3_followups.txt;
  - p7_inflight/ (all in-flight files as pushed), hp_samples/active.txt (empty), codex_review/kits/ (empty: kit outputs go here);
  - link_probe2/coffonly/{duplicates,wrong_bindings,unresolved}.tsv and link_probe2/vft_alias.tsv (joined from the repo parts);
  - link_chunk/ (REPORT, CLASSIFY, PROVE_D2, handoff/*.tsv joined);
  - the retail symbol map $MAP = $S/codex_review/symbol_map/out_7eefa5473e (generator in lane_tools/symbol_map/);
  - $LF/BY_ADDRESS2.tsv = $S/buildneed/BY_ADDRESS2.tsv (joined from link_first/by_address/).
  All of these are snapshots from about c5f33c0efc and older; re-check every item at HEAD.
- NOT available (gone with the old container):
  - the 55k-object probe tree ($LP/obj, coff.tsv): build objects for your own rows and check them with the repo's tools/decomp_pipeline/linux_lane/lane_tools/link_first/probe/coffscan.py;
  - every old agent scratch dir (p9_<agent>/, kits/, gate logs, stashes).
  Restore your predecessor's tools from tools/decomp_pipeline/linux_lane/lane_tools/link_first/agent_tools/<AGENT>/ into $S/p9_<agent>/ (tools/, hdr/, env.sh), and its unfinished kit sources from rebuild/candidates/manual/wip/2026-12-19/<AGENT>/ into the layout its STATE file names. If a tool expects a file that is gone, regenerate it or work around it. Never invent data.
- Worktrees: $S/wt_cx1, $S/wt_p3_root and $S/wt_mc1 are linked worktrees of /home/user/FableDecomp, detached at origin/FullDecomp.
  - $S/wt_lf3 is a symlink to wt_p3_root, and $S/wt_lf4 to wt_mc1.
  - $S/wt_p2 and $S/wt_p3 (the shared read-only tools tree, $T) are symlinks to $S/wt_coord, the coordinator's commit worktree. Never edit it or reset it.
  - Before each build, sync your worktree: `git -C $W fetch -q origin FullDecomp && git -C $W checkout -q --detach FETCH_HEAD`, after checking it is clean.

## Census
The census cache is being caught up to HEAD (about 18,700 stale rows after 800 commits) and the gate reads it.
- Until `grep -q FINAL_OK $S/census/final_refresh17.log` succeeds, do setup, restore and rebuild kits, and survey. Do not run land_check / gate.
- Wait for it with a sleep loop (sleep 300 between checks), not a tight poll. It can take about 2 hours.
- After that, the coordinator refreshes the census after landings; a row whose cache is stale is recompiled by the gate as before.

## Rules (binding)
- CLAUDE.md in full:
  - byte purity: no __asm / naked / _emit, volatile only where retail used it, no compiler-residue tricks;
  - exact PDB names, one address = one name; a one-PDB name counts as proven;
  - best guesses get a descriptive_names line;
  - shared headers, never local class models where a header exists;
  - no placeholder names.
- Owner goal: "We want to work on link breaking issues first." Only naming work that blocks or breaks linking is in scope; cosmetic renames are out.
- Declaration edit (EXTRA_RULES "strong local copies" rules 1, 4, 5): "As long as it doesn't affect the code bearing clean portable c++ that byte matches retail, it should be good".
- Rule 3 home changes stay inside the 20-home pilot ($S/rule3_pilot.tsv): only the slots granted to your lane; slot 20 is free and only main grants it. Explicit template instantiations from a shared header are not rule 3.
- Compiler-generated destructors land in their implicit form when all four conditions of EXTRA_RULES "2026-12-19 owner decision (CX1_DEFDTOR_1)" hold. The ??_G rows stay held.
- At least 6 distinct real attempts on an item before you hold it. Every hold note lists the attempts and the closest residue. Holds go to one final run after the rest is done.
- Never repeat a failing call more than 2x with the same arguments; record the gap and move on.
- "commits should be done in main chat, not via different agents":
  - never commit, push or `git stash`;
  - never touch /home/user/FableDecomp (the landing runner works there);
  - read the repo through your worktree.
- In-flight discipline: before you stage, write every address you will edit (selves, binders, copy rows, headers' owning rows) to $INFLIGHT. Clear it once a kit is handed back or dropped. Never take an address listed in a file of $FABLE_PAUSE_FILES.
- Kit rules are unchanged (lf_brief.md "Kit rules"):
  - KIT_<NAME>_GATES_PASS in logs/land_check.log;
  - FILES.tsv column 6 fresh;
  - README ending in `## Landing` with ``- Queue subject: `land: ...` `` and ``- Body: `...` ``;
  - SELF_SYMBOLS / EXPECTED_MOVES;
  - no file over 400 KB, no _work, no /tmp/claude paths in README / stage;
  - header changes as guarded opt-ins.

## Machine
4 cores and about 6 GB free disk, shared by three agents, the census and the landing runner.
- Heavy jobs one at a time, under `nice -n 10`, through $S/gate_slot.sh.
- Delete your kit build trees once a kit has landed. Keep no probe trees bigger than you need.
- Run long chains detached (`setsid nohup ... &`) and poll their logs; a backgrounded tool call is killed at 30 minutes.

## Reporting
- After each kit reaches GATES_PASS, SendMessage "main":
  - the first line `KIT <NAME> — KIT_<NAME>_GATES_PASS`;
  - the kit path ($S/codex_review/kits/<NAME>), the base commit, rows, tracker moves;
  - the link items cleared by address (collision / binding / unresolved);
  - anything needing a ruling.
  Then go straight on; do not wait.
- For a ruling, send one paragraph with options and a recommendation, and keep working on something else.
- Keep $S/p9_<agent>/STATE_<AGENT>.md current, so a successor can resume. When your list is done or your context is nearly full, update STATE, then send a final report: kits passed, holds with reasons, NAME_FIXES, findings.
