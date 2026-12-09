# 0x0070E2A0 CAnimateThing::CalcCachedAnims -- B13B run 2 notes (2026-12-09)

## Lessons that apply (read first)
1. MATCHING_PLAYBOOK "Frame packer": nodes by size asc, then weight desc; each node joins the LATEST slot it does not conflict with,
   else opens a new slot.
2. Measured here (r2/pk/pkg_ins.py hook on c2 0x10788642): weights grow +1 per IL reference in a FORWARD walk; on each increment a node
   moves ahead of strictly lower weights only, so ties keep the order in which nodes REACHED that weight.
3. egod e06 (prior/): release form of the CIVCountedPointer closed with RELEASE_ISNULL + RELEASE_COUNT; IsNull / Get, early returns, &&,
   ParentThing direct, late ptc declaration, CalcMeshAnims (plain / forceinline) all measured; do not repeat.
4. FableWin 0x01E98340 (mod 364 animate_thing.obj; locals: this, ptc_appearance_morph, block {long c1}) has the draft's statements in the
   draft's order: two CalcInterpolatedMeshAnim assignments, a debug size check + `for c1` assert loop (no retail code), PeekTC on the
   parent, `!GetPSkeletalMorph().IsNull()` (temp destroyed before the branch), two SetSkeletalMorph(converted temp).

## Residue: DIFFER(618v618) 7 hunks, frame offsets only
Temps (tnum order): blend1 5620, blend2 5621, has 5623 (IsNull temp), c1 5624 (const conversion, w8), s1 5625, c2 5626 (w8), s2 5627,
key 6025 (PeekTC, size 4, w2). All size-8 temps w4 except c1/c2 w8. iset: c1~s1, c2~s2 only.
Ours: A = {key, blend1, blend2, has, c1, c2}, B = {s1, s2}. Retail: A = {key, blend1, c1, c2}, B = {blend2, has, s1, s2}.
Under the packer model retail's partition needs blend2 to be placed AFTER a slot opener and blend1 BEFORE it. With the forward
reach-order tie rule, no weight change that keeps blend1 == blend2 (the two statements are byte-identical) can do that, so retail's IL
must differ by a CONFLICT (blend2 interfering with key / blend1 / c1 / c2) or by an extra / different node. Not found yet.

## Toy sweeps this run (r2/toy, no grade; ts.py prints the $T frame table, cls.py classifies; target signature ABBABABA)
- 90 header-form combinations (CIVCountedPointer RELEASE_ISNULL / MEMBER / INNER / FORCEINLINE / default x DTOR_DIRECT /
  DTOR_DIRECT_CLEAR / none x RELEASE_COUNT on/off x CCountedPointer default / RELEASEDATA / ORIGINAL_COMPLETE_MEMBERS_PASS22):
  60 compile, 3 partitions (AAAABABA ours, AABBABAB, AAABABAB), none retail.
- Source forms: IsNull()==false, explicit const CCountedPointer conversion, ptc declared late, *begin() for front(), early returns,
  scope blocks around the Set calls / the two assignments, integer 0 / 1 literals, an empty `for (c1 ...)` block (Ego_d / FableWin debug
  block) between the statements: all AAAABABA.

## Grades: 1 (b0 baseline DIFFER(618v618) hunks=7)
