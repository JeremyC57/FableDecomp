# ESCALATE 0x0070E2A0 CAnimateThing::CalcCachedAnims (B13B run 2, 2026-12-09)

## Grades used
count_grades.py: 1 fg grade (b0). Plus 105 off-book compiles counted by the coordinator ruling (2026-12-09): 103 r2/toy sources
(90 header-define combinations, 9 source forms, 4 debug-block forms) and 2 frame-packer probe compiles (r2/pk b0, b0i). Total 106 > 50.
(r2/pk also holds hand885's wsearch.py / sim.py etc., copied with pk.py; they were not run.)

## Best source and grade
differ/0070e2a0.cpp (= r2/b0.cpp, codex pass24 / egod e06 port on shared headers; all opt-ins exist at HEAD, no overlay):
DIFFER(618v618) hunks=7.

## Remaining diff (frame offsets only; R = retail, O = ours)
  R 0070e327 lea edx,[esp+20h]    O lea edx,[esp+18h]      (2nd CalcInterpolatedMeshAnim return temp)
  R 0070e35f mov eax,[esp+18h]    O mov eax,[esp+10h]      (its release)
  R 0070e37d mov [esp+18h],ebp    O mov [esp+10h],ebp
  R 0070e381 lea ecx,[esp+14h]    O lea ecx,[esp+0Ch]      (~CBaseClass on it)
  R 0070e3c6 lea ecx,[esp+18h]    O lea ecx,[esp+10h]      (GetPSkeletalMorph temp for the IsNull test)
  R 0070e3d4/e3e3/e3f1 [esp+1Ch]  O [esp+14h]              (its release)

## What the probes showed (read-only c2 hooks, see NOTES.md)
- Temps: blend1 5620, blend2 5621, has 5623, c1 5624 (w8), s1 5625, c2 5626 (w8), s2 5627, key 6025 (size 4, w2); the size-8 temps all
  weigh 4. Interference: c1~s1, c2~s2 only.
- Ours: A = {key, blend1, blend2, has, c1, c2}, B = {s1, s2}. Retail: A = {key, blend1, c1, c2}, B = {blend2, has, s1, s2}.
- Packer rules (playbook + a hook on c2 0x10788642): nodes sorted size asc / weight desc, weights +1 per IL reference in a forward walk,
  a node that reaches a weight moves ahead of strictly lower weights only (ties keep reach order); each node joins the LATEST slot it does
  not conflict with. Under these rules retail's partition needs blend2 placed after a slot opener and blend1 before it. The two
  CalcInterpolatedMeshAnim statements are byte-identical, so weights cannot separate blend1 / blend2: retail's IL must give blend2 a
  CONFLICT with an A member (key / blend1 / c1 / c2) or carry an extra or different node.

## What was tried (no change of partition)
- 90 header forms (CIVCountedPointer RELEASE_* x DTOR_* x RELEASE_COUNT x CCountedPointer RELEASEDATA / ORIGINAL_COMPLETE_MEMBERS):
  3 partitions, none retail.
- Source: IsNull()==false, explicit const conversion temp, late ptc declaration, *begin() for front(), early returns, scope blocks,
  integer literals, an empty `for (c1 ...)` block in place of the FableWin / Ego_d debug check.
- egod e06 earlier: IsNull v Get()!=NULL, &&, ParentThing direct, CalcMeshAnims plain / forceinline, RELEASEDATA dtor.

## Hypotheses for what retail did
1. FableWin 0x01E98340 shows a debug check between the assignments and the PeekTC (size compare of StartAnimState / EndAnimState, then a
   `for (long c1 ...)` loop comparing elements, Ego_d block {long c1}). If the retail-era release macro kept part of that (e.g. an
   accessor call on EndAnimState whose result is discarded, or a check that reads the second temp's members), blend2's lifetime / the
   node set would change without leaving code. The retail-era blend state is 8 bytes (FableWin's is 12), so the accessors differ.
2. A second CalcCachedAnims path (Ego_d CalcMeshAnims(anim, delayed, mesh_anim1, mesh_anim2), 216 debug bytes, no retail copy) that
   inlines with the second temp bound to a reference parameter, which would make blend2 interfere; e06 measured front() hoisted when
   forced inline, but not the IL interference of other inline forms.

## Next experiment
Read Ego_d.pdb's CalcCachedAnims line table (statement lines inside the c1 block) and the retail-era C3DAnimationBlendState accessors
(Ego_r class record) to spell the debug check as retail-era source with release macros, then grade that one form through fg.py.
