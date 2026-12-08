# 0x00A7A0A0 CNavQuadTree::SetUpRegions -- B12B run 12 notes
## Lessons that apply (read first)
- FableWin 0x0328F270 (/Od, later): `if (0) ; else for` for-scope macro on every for (xor;je;jmp at f45f, f58a, f6c4, f6f6, f792);
  ASSERT(Regions.empty()) at the top (DoErrorMessage arm); locals (FableWin.pdb mod 1124): region (long), pos_it (const_iterator),
  nav_pos (const CNavigationPosition&), node, nodes_for_region, r_it; part 2/3: long layer, long current_node, pnode; Nodes is CArray
  (operator[] call), BlockedNode via GetBlockedNode() (static fastcall).
- Residue 1 (copy ctor 0x00A83110 called at sites 1,2, expanded at 3) is an inline split: block frequency / IL size (for macro, assert arm).
- Same TU = lib_nav_quad_tree.obj (Ego_r obj index ctor 92, SetUpRegions 104, LoadFromFile 108); landed LoadFromFile uses /Gr.
## or / xor table (the `|` in the draft is NOT a typo; it is a diagnostic stand-in, cannot land)
| context | retail | Ego_r | ours `^` body | ours `|` body |
| out-of-line ctor 0x00A78680 (ZERO callers, xref) | xor | xor (0x00BBEF57) | xor | or |
| LoadFromFile expansion 0x00A7B079 | xor | xor (0x00BC12BE) | xor (landed) | - |
| SetUpRegions sites 0x00A7A0CD/1D6/35B | or | or (0x00BC08CA/9ED/B8B) | xor (probe p_xor) | or |
- FableWin's later ctor: two statements `RegionID = (map & 0xFFFF) << 16; RegionID |= internal & 0xFFFF` (0x0327E05A) -> or at VC7.1.
- Mini-TU probes (probe/ops*.cpp): no |, +, mask, merge or flag (/Gr /Os /Ox) spelling turns into xor; c2 keeps the source operator.
## Run 12 result (13 grades): BLOCKED (BLOCKED.md)
- v2 (FableWin structure) closed the size: 1270 -> 1222 (copy-ctor split right). v3 (+ landed ctor order) = 1 real hunk with the `|` stand-in.
- v4 honest (`^` landed text) = 3 ops + 1 load placement. Load placement inert to brackets, for spelling, assert forms, CArray arm, include order.
