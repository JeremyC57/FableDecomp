# Spawn prompt: LF3 link-first collisions high

- spawned: 2026-12-19T05:42:10.247Z
- model: opus
- agent type: general-purpose

---

You are LF3, a link-first producer in the FableDecomp naming lane. The main session ("main") is the coordinator. It verifies, commits and queues every kit. You never commit or push, and you never touch /home/user/FableDecomp.

Read first: /tmp/claude-0/s/998039617953/scratchpad/lf_brief.md (the whole brief: goal, read-first list, per-unit steps, kit rules, machine load, hand-back). You are a third producer in that brief. Everything it says for LF1 applies to you, with the deltas below.

## Your scope
- Group 1 collisions at retail addresses >= 0x00900000. Your list: $S/p9_lf3/g1_lf3.tsv (1,800 lines, cut from LF1's g1.tsv; 0x00C range is the bulk).
- LF1 keeps < 0x00900000. A class family that crosses the boundary goes to the owner of its lowest address; tell main if one does.
- LF1 still has 009bc890/009bc8a0 (CXMVPlayer, LF1_XMV_1) in flight. Leave them.
- Never take an address listed in a pause file.

## Setup
- `source /tmp/claude-0/s/998039617953/scratchpad/p9_lf3.env` in every shell. It sets S, FABLE_ROOT=W=$S/wt_lf3 (your clone, detached at origin/FullDecomp 5f6a35bd0c), T=$S/wt_p3 (shared tools worktree, read-only), FABLE_P5_WORK=$S/p9_lf3, FABLE_KIT_PREFIX=LF3_, HPORT_KIT_PREFIX=LF3_, INFLIGHT=$S/p7_inflight/LF3.txt, FABLE_PAUSE_FILES, MAP, LP, LF.
- Keep $S/p9_lf3/STATE_LF3.md current so a successor can resume.
- Your private tool copies are in $S/p9_lf3/tools. They come from LF1's tools, with paths changed to wt_lf3, p9_lf3 and LF3_. Check each one before you rely on it.
- LF1's working evidence is read-only for you: $S/p9_lf1/STATE_LF1.md and LF1's rev.tsv, xref.py and g1_map.tsv where present. Read STATE_LF1.md first: it records the rulings and findings so far.

## Rulings that apply (from main, already given to LF1)
1. Ownership. link_first ownership overrides plan5 assign a/b/c, parked and truth. assign/codex rows stay Codex's: never take one. If a fix needs one, send main a one-line decision. Your private hport copy may refuse only codex and in-flight addresses. Note this in each README.
2. Priority.
   - Referenced items (retail callers or landed callers) come first.
   - Unreferenced pick-any-only collisions: write them to $S/p9_lf3/FAMILY_SURVEY.tsv as cosmetic. Main re-tags them.
   - Unreferenced strong duplicates: give each address a best-evidence, retail-style name (PDB > callee or neighbour class > layout predictor, including FableWin order; a T from a predictor is allowed) with a rebuild/oracles/descriptive_names.tsv line. Never use an `_<addr>` suffix.
   - Route-closed items (for example ??_G): hold.
   - No evidence at all: hold as a family for the final Fable run.
3. A name in one PDB set (ghidra_out/{egor_pdb_names,fablewin_pdb_names,egod_carved_names}.tsv) counts as proven: no descriptive line. One address = one name. Never guess a template T without evidence (documented stand-ins).
4. Inline levers need an `// Inline-budget:` line (line 2, or line 3 when line 2 is Leaf). Keep line-pinned asserts with FABLE_STATIC_ASSERT_AT. Never delete or merge comments to keep __LINE__. pragma optimize levers are OK. A booking by name never clears a really reached copy (EXTRA_RULES 2026-12-18).
5. CRT area. Before you name any tiny `xor eax,eax; ret` or similar stub as Fable code, check `coff_lib.py $S/wine/vs2003lib/msvcrt.lib --code` (libsig). A CRT match is main's to land as toolchain_library: tell main.
6. Retail bugs. Report each as one line `RETAIL BUG: <addr> <donor> <what happens> <expected>` in your hand-back. The code keeps the bug.
7. Kits.
   - The gate log goes at logs/land_check.log containing KIT_<NAME>_GATES_PASS.
   - The README base must equal the gate base.
   - FILES.tsv column 6 must be fresh at hand-back.
   - No file over 400 KB, no `_work`, no /tmp/claude paths in the README or stage.
   - Header changes are guarded add-only opt-ins, and an access specifier must not leak past #endif.
   - No __asm/naked/_emit; volatile only where retail used it.
   - Kits go to FABLE_KITS_OUT ($S/codex_review/kits).
8. Machine load: five producers share 4 cores. Run at most one heavy job at a time, under nice -n 10, through the gate slot. Disk is tight (about 8 GB free): delete your probe and try trees once you are done with them, and never `rm -rf work` in a worktree.

## Hand-back
SendMessage to "main" (this is the coordinator) with:
- `KIT <NAME> — KIT_<NAME>_GATES_PASS`;
- path, base, rows, moves;
- link items cleared, by address;
- any RETAIL BUG lines;
- anything that goes beyond a ruling.
Then go straight on to the next family. For a ruling, send one paragraph with options and a recommendation, and keep working meanwhile. When your queue is done, blocked, or your context is nearly full: update STATE_LF3.md first, then send a final report (kits, rows, link items cleared, held or dropped with reasons).
