# Agent B (PLAN5 round 20): state at the pause (2026-12-17)
S = /tmp/claude-0/s/998039617953/scratchpad. Lane `$S/p4b/`; round-20 work in `$S/p4b/r20/` (a = R20A, b = R20B, c = R20C). Earlier notes:
PAUSE_STATE_round19.md .. _round1. Round-20 scripts: gate20.sh / dry20.sh / reset20.sh / dry_check20.sh (worktree wt_p4b20, removed at the
pause; recreate with `git -C /home/user/FableDecomp worktree add --detach $S/wt_p4b20 origin/FullDecomp`). Agents never commit or push.
Coordinator rule: before picking records run `python3 tools/decomp_pipeline/naming_status.py --out $S/p4b/open_now` in the worktree and
skip records not in open_now/OPEN.tsv. Skip 0x006E1F80 / 0x00B0F670 (agent C's).

## This round: three kits handed to main (none committed by me)
- **P4B_R20A** (gated d7291dd596; landed 0e60746c94): 24 D5b ~CCountedPointer<T> copies (primitive-renderer TUs), standin -> agree_pdb.
- **P4B_R20B** (gated 00eca3837c): 22 more: 4 single-T count-equal + 4 pinned -> agree_pdb, 14 count-equal-gap placement guesses ->
  agree_descriptive (placement_guesses.tsv staged). FINDINGS.md holds the D5b scope numbers.
- **P4B_R20C** (gated a2740af5b8): STL-R2 truth fix, 0x006F5C10 + DECREMENT_SIZE_BODY define, 31 owners, 0 moves (18 NEQ copies -> EQ).

## D5b CCountedPointer dtors: STOPPED (coordinator ruling round 20)
- Caller route empty (5/660 called). FableWin lists 419 dtor Ts vs 683 retail copies: ~520 placeholders have no two-source T and stay
  documented stand-ins; never guess a T for them. Tools: r20/scope20.py (scope20.tsv, pin20.tsv, gaps20.tsv), r20/adj.py, gen20.py/gen20b.py.
- LEFT: 0x00641E70 (CTCLight.h >150 s), 0x00834DA0 (CRelationshipsInit undeclared in default branch), 0x0071EE70 / 0x004D76B8 (RESERVED
  Codex), 0x009D19A0 / 0x009D1F50 (conflict), 0x007E7130 (6b: landed 0x00CBFB7D has a different dtor of that T; likely a different T).
- Not scoped: the ~90 non-dtor CCountedPointer members (ShareData ...) and D5b's other groups (_Rb_tree 104, swap 15, vector 12,
  CIVCountedPointer 12): only if a quick scope shows a pinned route (ruling).

## Lessons
- Run mk*.py (CATALOG_EDITS / ORACLE_EDITS old values) only on a CLEAN worktree: a gate leaves the kit applied, and an "old" read then
  equals "new" (R20B run 2 stopped at catalog_edits).
- A single-T count-equal name can be wrong (0x007E7130): the gate's 6b caught it.
- Truth-fix kits for an Option S owner: hand-built (FILES replace + OWNERS = all includers + LEAFEQ own-leaf lines for objects that
  differ); r20/c/meas.py + cmp.py measure it.

## Exact next steps (brief item 3, then C5, D7, B8)
1. `_M_create_node` route 0x005F9E60 / 0x005F9EA5 (T3 P4B_R7FIX2): the STL4 port (lane `$S/p4b/stl4/port/005f9e60.cpp`, `005f9ea5.cpp`) is LEAFEQ PASS
   but each TU's pick-any `_M_create_node` copy (0x005F8C1F, 0x005F8C41) grades NEQ; needs that copy EQ (likely a fable_map.h opt-in:
   a header kit, tell the coordinator which header first).
2. AddRef opt-in follow-on rows 0x006B0780 / 0x00780D20 / 0x007A0630.
3. Then C5 (568), D7 (376), B8 (141). 0x00ACA830 / 0x00AD6740 stay T3; K6O waits on N1_K6O; 0x006E1F80 / 0x00B0F670 are C's.
