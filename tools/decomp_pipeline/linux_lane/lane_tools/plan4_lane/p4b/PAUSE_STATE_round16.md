# Agent B (PLAN5 round 16): state at the pause (2026-12-17)
S = /tmp/claude-0/s/998039617953/scratchpad. Lane `$S/p4b/`; round-16 work in `$S/p4b/r16/`. Earlier notes: PAUSE_STATE_round15.md .. _round1.
Round-16 scripts: gate16.sh / dry16.sh / reset16.sh / dry_check16.sh (worktree wt_p4b16, removed at the pause; recreate with
`git -C /home/user/FableDecomp worktree add --detach $S/wt_p4b16 origin/FullDecomp`). Agents never commit or push (owner rule).

## This round
- P4B_R14A is landed (its placement_guesses lines are at the tip).
- **P4B_R16A gated** at 2112f5f022 (KIT_P4B_R16A_GATES_PASS, 8 moves: 5 agree_pdb, 3 agree_descriptive). Kit at `$S/p4b/kits/P4B_R16A/`,
  handed to main. It adds the CDefPointer.h opt-in FABLE_RETAIL_CDEFPOINTER_RESET_ADOPT (patch r16/cdefpointer.patch). Build: r16/build16.sh
  (reset, prep, git apply patch, gen16.py plan.tsv, respell_batch build --headers); tables: r16/mk16.py; probe: r16/probe16.py SPEC
  (cols addr T macros headers; needs `source $S/wine/env.sh; export FABLE_ROOT=$S/wt_p4b16 S`). Placement_guesses staged = landed file + r16/PG.tsv.
- 0x005D9FF0 T3: the Release copy is in opt mode (retail 0x004D69BC `and` form). 0x007A31D0 needs the full define block of 0x007A09B0, or cl runs past 500 s.
- Explicit instantiation of the CDefPointer Reset also emits the ?Release@ COMDAT; it must EQ retail's picked copy (pk_all).

## Exact next steps
1. Brief item 3, the Assign groups (ruling 5). PDB search done: no void const& member in any of the three sets (R16A FINDINGS.md item 3), so take the best-guess route
   (P4A_TR1 precedent: descriptive_names line, basis best-evidence). Rows: 16 `?Assign@CIVCP@@QAEXPBU1@@Z` (47 B, #pragma optimize s, e.g.
   0x0042A6C3..0x0042A7D0 GetMeshEffect family; assign/b/D5_shared_counted_pointer.tsv col group) + 26 `?Assign@AutoTinyCountedHandle@@QAEXPAU1@@Z`.
   For each: TU (r16/tu16.py ADDRFILE PATTERN) -> the class (CIVCountedPointer vs CDefPointer vs CCountedPointer) and T, then a header member
   behind an opt-in (CDefPointer.h already has a private made-up Assign(CDefPointeeBase*)). One-name-one-address applies.
2. Brief item 4 (C6 by container class etc.).
3. 0x0054E4F0 verdict sent: not blocked by B; the route is agent A's respell (CCountedPointer.h is included inside namespace NUISystem -> `@2@` mangling).

## Coordinator after R16A (2e4e89ee26, queued): do the Assign groups on the P4A_TR1 best-guess route
Ruling: one retail-style member name per class, taken from what the body does (Release, then store and AddRef from a const&). Use it for every T,
with descriptive lines (basis best-evidence) noting that no PDB set names a void const& member. Never operator=. Then C6.
Scoping done (no build): r16/assign_rows.tsv (42 rows: 16 ?Assign@CIVCP@@QAEXPBU1@@Z, 26 ?Assign@AutoTinyCountedHandle@@QAEXPAU1@@Z) and
r16/assign_tu.tsv (tu16ro.py with anchor bracketing, reading ghidra_out from /home/user/FableDecomp). The TU resolves for 15 rows: tc_village 4,
tc_shot_definition 4, tc_inventory_base 2, tc_in_game_menu 2, dene_scripting_tools 2, tc_trap 1. The other 27 bracket to `?` (e.g. the 0x0042A6C3..
GetMeshEffect run of 47-byte /Os copies at odd addresses). For those, find the class and T from the callers (r14/callers.py) or from the
landed neighbours before naming. Only the tc_village module lists operator= names (36), so T is not settled by the module list.
