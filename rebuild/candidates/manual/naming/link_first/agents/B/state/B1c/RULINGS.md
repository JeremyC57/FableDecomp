# Rulings asked by B1c (group-1 audit under A batch-3 rulings 1+2)

## R-B1c-1 (2026-12-20) clear pair with a tree-side member-run witness only: may the container clear take the remaining slot?
B_RTREECLEAR_8_2 (0x00A61210 / 0x00A61400): 0x00A61400 directly follows ?insert_unique@?$_Rb_tree<CWideString, pair<const CWideString,
CChecksumCacheFile::CEntry>,...> 0x00A61360 (agree_std), a positive member-run witness for _Rb_tree::clear; only one container (map) over the
tree. 0x00A61210 has no witness of its own (neighbours: stand-in _Rb_tree ctor 0x00A611D0, unrowed lower_bound wrapper 0x00A61250; this tree's
_M_insert 0x00A61270 is two away). This mirrors the destructor rule exactly the other way round: there the container side had its own witness
(ctor adjacency) and the twin needed a member-run witness; here the twin has its member-run witness and the container side is the remaining
slot. A's log 2657 said "~map side decided alone is not enough"; it did not say the tree side alone is not enough. Options: (a) accept: the
member run decides the pair (ruling (1) "member-run-decided pairs land with the neighbours in the basis") -> ship B_RTREECLEAR_8_2;
(b) hold: a clear pair needs a witness on both sides -> withdraw 8_2 too. Recommendation (a); the 8_2 descriptive line for 0x00A61210 says
in plain words that it has no witness of its own. Caveat for A: both bodies sit inside the same template-instantiation block of the
CChecksumCacheFile unit (0x00A61210 is two functions from this tree's _M_insert, 0x00A61400 one from insert_unique), so the direct-adjacency
test is a thin signal; it is the test the rule states.

## R-B1c-2 (2026-12-20) container-side descriptive lines of landed RTREEDTOR 1, 3-13, 15
Every container-side destructor of these kits (00b44320, 009ef8b0, 00ad39a0, 009effa0, 00a2d290, 00bce5e0, 009f1400, 009c2b40, 00b2f520,
00b97170, 00ad7300, 00ad5e00, 00ad6650) is spelt exactly in fablewin_pdb_names (checked with grep -F), so by A's log 2643 it is one-PDB and
should carry no descriptive_names line (tracker agree_pdb). Those lines are still at HEAD 8943a6176a; A said A fixes them after landing.
B_RTREEBASIS_1 does NOT touch them (only the ~_Rb_tree twins). Option: B adds `delete` lines for them to B_RTREEBASIS_1 (13 tracker moves
agree_descriptive -> agree_pdb) if A prefers B to do it. Not needed for 00a54e50: B_RTREEDTOR_14_FIX handles it (its ~map spelling is in NO
PDB set; the container is the multimap, see SAMECONTAINER.md).

## R-B1c-3 (2026-12-20) B_RTREEDTOR_19's witness does not hold (committed, not landed)
WITNESS_17_18_20.md and the 19 README place the twin 0x00A2E1B0 by "directly after insert_unique 0x00A2DEF0". In retail order there is an
unrowed function between them, 0x00A2E190 (a 0x20-byte wrapper calling 0x00A2DEF0), and 0x00A2DEF0's status is split_unknown, which
EXTRA_RULES ("split_unknown is not a member-run witness") rules out anyway. So 0x00A2E1B0 has no positive witness: by the same rule as
17 / 18 / 20, B_RTREEDTOR_19's pair should be withdrawn (its clear 0x00A2DEB0 and the 0x00A2DC20 callee respell could ship alone in a
rebuilt kit if wanted). B1c has not rebuilt it; main decides. Also B1b's witness file counted 0x00A61460 as "directly after 0x00A61400";
0x00A61440 (unrowed) sits between (18 is withdrawn anyway).
