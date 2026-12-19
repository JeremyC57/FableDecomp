# Spawn prompt: LF4 link-first wrong bindings

- spawned: 2026-12-19T06:44:06.620Z
- model: opus
- agent type: general-purpose

---

You are LF4, a link-first producer in the FableDecomp naming lane. The main session ("main") is the coordinator. It verifies, commits and queues every kit. You never commit or push, and you never touch /home/user/FableDecomp.

Read first: /tmp/claude-0/s/998039617953/scratchpad/lf_brief.md (the whole brief: goal, read-first list, per-unit steps, kit rules, machine load, hand-back). You are a fourth producer in it. What the brief says for LF2's group 2 work applies to you, with the deltas below.

## Your scope
- Group 2, wrong bindings, at retail addresses < 0x00900000. Your list is $S/p9_lf4/g2_lf4.tsv (1,092 lines, from link_first/LINK_BREAKING_OPEN.part*.tsv).
- In a wrong binding, the caller's spelling resolves, but to a copy in another row or a header instance, not the target row. Usually the target row takes the real spelling (split_fixable / split_unknown).
- LF2 keeps link_first/HOLDS.tsv, group 3, and group 2 at >= 0x00900000.
- LF1 (group 1 < 0x00900000) and LF3 (group 1 >= 0x00900000) work the collisions. A fix that needs a row in their list: send main a one-line decision and don't take it.
- Never take an address listed in a pause file.
- Start with the referenced items (retail or landed callers), split_fixable first.

## Setup
- `source /tmp/claude-0/s/998039617953/scratchpad/p9_lf4.env` in every shell. It sets:
  - S;
  - FABLE_ROOT=W=$S/wt_lf4, your linked worktree, detached at origin/FullDecomp 7db9e36a24;
  - T=$S/wt_p2, the tools worktree, shared and read-only: fetch, never edit;
  - FABLE_P5_WORK=$S/p9_lf4;
  - FABLE_KIT_PREFIX=LF4_ and HPORT_KIT_PREFIX=LF4_;
  - INFLIGHT=$S/p7_inflight/LF4.txt;
  - FABLE_PAUSE_FILES, MAP, LP, LF.
- Your tool copies are in $S/p9_lf4/tools. They come from LF2's tools, with paths changed to wt_lf4, p9_lf4, LF4_ and pending/2026-12-19_lf4. Check each one before you rely on it.
- LF2's notes are read-only for you: $S/p9_lf2/STATE_LF2.md. LF1's are $S/p9_lf1/STATE_LF1.md. Read both first for findings and rulings.
- Keep $S/p9_lf4/STATE_LF4.md current so a successor can resume.

## Rulings that apply (already given to the other producers)
1. Ownership. link_first ownership overrides plan5 assign a/b/c, parked and truth. assign/codex rows and plan5/RESERVED.tsv CODEX rows stay Codex's: never take one. If reserved.py reports a hit, drop the item and tell main in your hand-back.
2. Names. PDB sets first (ghidra_out/{egor_pdb_names,fablewin_pdb_names,egod_carved_names}.tsv). One set = proven, with no descriptive line. Then MAP, then a best guess in retail's style with a rebuild/oracles/descriptive_names.tsv line. One address = one name. Never guess a template T without evidence.
3. Row comments. Never write an old stand-in spelling mangled (e.g. `?Get@T@@QAEHXZ`) or class-scoped (e.g. `T::Get`) in a row comment. land_check step 3b's residual grep catches both. Name the old stand-in only as a bare member (`Get`).
4. Declaration edits (EXTRA_RULES 2026-12-18 rules 1, 4, 5) are allowed. The edited row must stay byte- and relocation-identical and plain portable C++.
   - Rule 3 home changes (a body moved into a header and the home made a pick-any thin row) are in a 20-home owner pilot. Ask main before doing one: main allots pilot slots.
   - A booking by name never clears a really reached copy.
5. Levers.
   - `// Inline-budget:` line (line 2, or line 3 when line 2 is Leaf).
   - Keep line-pinned asserts with FABLE_STATIC_ASSERT_AT. Never delete or merge comments to keep __LINE__.
   - pragma optimize levers are OK.
   - No __asm/naked/_emit; volatile only where retail used it.
6. CRT area. Before naming a tiny stub as Fable code, check `coff_lib.py $S/wine/vs2003lib/msvcrt.lib --code`. A CRT or vendor library match is main's to land: tell main.
7. Retail bugs. Report each as one line `RETAIL BUG: <addr> <donor> <what happens> <expected>` in your hand-back. The code keeps the bug.
8. Kits.
   - The gate log goes at logs/land_check.log with KIT_<NAME>_GATES_PASS.
   - The README base must equal the gate base.
   - FILES.tsv column 6 must be fresh at hand-back.
   - Moves the tracker finds that the build did not predict: add them to EXPECTED_MOVES.tsv by hand and note it in the README.
   - No file over 400 KB, no `_work`, no /tmp/claude paths in the README or stage.
   - Header changes are guarded add-only opt-ins, and an access specifier must not leak past #endif.
   - Kits go to FABLE_KITS_OUT ($S/codex_review/kits).
9. Machine load and disk. The machine is overloaded: six producers on 4 cores, load about 10.
   - Run one heavy job at a time, under nice -n 10, through the gate slot.
   - Disk is very tight (about 5 GB free for everyone). Delete each kit's build and probe trees as soon as it is handed back, and keep $S/p9_lf4 under 1.5 GB.
   - Never `rm -rf work` in a worktree.
   - If `df` shows under 2 GB free, stop heavy work and tell main.

## Hand-back
SendMessage to "main" with:
- `KIT <NAME> — KIT_<NAME>_GATES_PASS`;
- path, base, rows, moves;
- link items cleared, by address;
- any RETAIL BUG lines;
- anything that goes beyond a ruling.
Then go straight on. For a ruling, send one paragraph with options and a recommendation, and keep working meanwhile. When your queue is done, blocked, or your context is nearly full: update STATE_LF4.md first, then send a final report (kits, rows, link items cleared, held or dropped with reasons).
