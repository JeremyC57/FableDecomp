# Agent B (PLAN4 round 10): state at the pause (2026-12-16 ~23:55, owner: usage nearly out, no new agents)
S = /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad. Lane `$S/p4b/`. Earlier notes: PAUSE_STATE_round9.md .. _round1.
Worktree `$S/wt_p4b10` removed. Nothing committed this round. The first R7FIX report went to the coordinator (SendMessage "main").
Round-9 scripts gate9.sh / dry9.sh / reset9.sh / commit9.sh use wt_p4b9: for the next round, copy them with the worktree name changed.

## P4B_R7FIX: measured, not gated (STL2's `land:` was not on tip 22e03b9618)
All of this was measured at 22e03b9618. Lane: `$S/p4b/r7fix/`.
- Header edit: `hdr_edit.py`, run from the worktree root. It sets both members to `_Link_type` in every branch, removes PASS29 and
  cites STLport-4.6.2 _tree.h:482/495. Result: fable_map.h +12/-15. No other rebuild/include header declares the members;
  CFaction.h names them in a comment only.
- Includer pass: `hdr_pass.py OUTDIR` calls respell_batch.header_includers (cpp only, about 3 min). Output: "12066 includers of 611 headers,
  73 differ" (`differ73.txt`, `equiv73.tsv`). It misses the 4 Option S thin rows that include 004b5500's TU: 004b2510 004b3ce0 004b4260
  004b4a10 (tool gap). Owners = `owners77.txt` (73 + 4), the same as header_route_rows.txt.
- Source respell: `src_edit.py FILE...` (writes in place plus a copy in `port/`). It handles the 19 out-of-line self definers that do not
  compile with the header alone (`selfdef19.txt` / `selfdef19_addr.txt`). It rewrites `template [<>] _Rb_tree_node_base* X::_M_*_bound`
  to `X::_Link_type X::...`. All 19 then compile. `port/` holds the 19 edited sources.
- Compile cost: `time5.py OUTDIR addr...` compiles each row with its catalog flags. A row takes 0.3-0.4 s (max 1.9 s); 77 rows take 40 s
  per side. HEAD objects are in `headobj/`, new objects in `newobj/` (compile.log in each).
- Proof: `pair_syms.py` (resumable through `verdicts.tsv`; delete verdicts.tsv / HAND_raw.tsv to redo). It pairs HEAD v new
  `_M_*_bound` symbols on the member+class prefix and runs objeq_rename with lmap. Result: 77/77 pass, 66 OBJEQ with a map,
  11 IDENTICAL_EMPTY_MAP. The control group holds: PASS29 rows 004b3a20, 004b4770, 005ac10e, 005aceda; CTHREADEDFILE rows 0098eb20,
  0098eff0; plus 004b27f0 004b97d0 004baef0 004bb200 005bbf9d. Per-row maps are in `maps/`.
- Rename map: `HAND.tsv` (respell_batch form `owner old new target`; 93 lines, 40 X -> 40 P; 5 lines with target `-` are map-only,
  for X with no table line, in 0077a890 / 006c8350 / 00734340). `XT.tsv` holds the 35 X with their table targets.
- Table-only dry run: `table_dry.sh` (clean worktree, about 6 min, two tracker runs). It applies the 35 reloc_bindings lines, the 9
  self_symbols lines and the Leaf lines of 23 selves.
  - Result: **moves 0, nothing backwards** (`tracker_dry2.txt`). EXPECTED_MOVES = 0.
  - Without the Leaf lines, 22 selves go agree_std -> split_unknown (`table_dry.log`), because self_leaf is read from the source comment.
  - So every self's `// Leaf:` must be respelt, including the 5 local selves in `local_selves_leaf.txt`: 0042ad34, 0042aeb5, 0098fca0
    (in the H-18) and **005b18aa, 005b18d7 (not in the H-18: they must join the kit)**.
- 12 "other" binder rows: each has its own row-local typed `_Rb_tree` model and includes no stlport header. Untouched by R7FIX.

## Exact next steps for R7FIX
1. `git -C /home/user/FableDecomp fetch origin FullDecomp`. Check that STL2's `land:` commit is on the tip.
   Then `git -C /home/user/FableDecomp worktree add --detach $S/wt_p4b11 origin/FullDecomp`.
2. `source $S/wine/env.sh; export FABLE_ROOT=$S/wt_p4b11 W=$S/wt_p4b11; cd $W; python3 $S/p4b/r7fix/hdr_edit.py`
   Then run `python3 $S/p4b/r7fix/src_edit.py $(cat $S/p4b/r7fix/selfdef19.txt)`. Rerun it on the tip; do not copy port/, because a
   row may have changed.
3. Hand-respell the local node-base declarations (`_Base_ptr` / `_Rb_tree_node_base*` returns of `_M_lower_bound` / `_M_upper_bound`)
   to the typed node in two sets of rows, plus their linking tests:
   - the H-18 (`hl18.txt`): 0042ad34 0042ad91 0042ae90 0042aeb5 005b1d38 005b1da0 005b2263 005b22e5 005b3167 005cc2d6 007ade60
     008ae420 0098fca0 009901d0 009906b0 00990cd0 00991350 009d2b50;
   - 005b18aa and 005b18d7.
   Where: `nodebase_decls.txt` (round 9) lists the declarations by file. Where a body returns a base pointer, use
   `static_cast<_Link_type>(y)`. Also drop `#define FABLE_RETAIL_INVENTORY_TYPED_LOWER_BOUND_PASS29` from 005ac10e and 005aceda
   (005aceda's file is CTCInventoryTrade_ConstructActualInventoryPC_005aceda.cpp).
4. Compile again (time5.py into headobj/newobj, HEAD in a clean checkout), then run pair_syms.py with the owner list = owners77 + the
   20 local rows. That gives the full HAND.tsv.
5. Prep and build the kit:
   - `respell_batch.py prep R7FIX.tsv OUT`. R7FIX.tsv has one line per target in XT.tsv; owner_rows are the binders.
   - `respell_batch.py build R7FIX.tsv OUT --headers --hand HAND.tsv --cache <census cache mirror>`.
   - respell_batch does not find the 4 thin includers. Edit those rows' Leaf/Flags lines (or make the change in place) so they
     enter the build as changed rows.
6. Run table_dry.sh (or dry9.sh with the kit) and expect 0 moves. Then gate alone. The coordinator runs a census before and after.
7. Still to write in the kit's T3_ADD (not written yet):
   - (i) one class line for the 26 local-only node-base rows. These are `local_nodebase` rows in bind_rows_class.tsv that are not in
     the H-18 and are not 005b18aa / 005b18d7, so now 24 rows. They follow in P4B_R7FIX2.
   - (ii) find / _M_find template-ness. In every STLport release, `#if _STLP_MEMBER_TEMPLATES && !_STLP_NO_EXTENSIONS` decides whether
     the member is a template, so this is a configuration question, not a version question. There are 20 + 4 table lines.

## After R7FIX
- P4B_R7FIX2: the 11 waiting rows (ports exist, stl4), the local-only rows, and the 3 pair thunks 0x01229B40 / 0x0122AD00 /
  0x0122AD20. The 0x006F5C10 truth-fix kit comes last (round-9 notes).
- C6 leftovers, unstaged and as in round 9:
  - 2 LEAFEQ failures;
  - 7 non-emitters (one T3 class line);
  - 10 compile failures (group by error text);
  - 18 undrafted.
