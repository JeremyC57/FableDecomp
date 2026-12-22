# SR2: STLport range helpers carried by vector growth (25 rows, 29 routes)
Counts: 25 PROVEN (kind std), 0 OPEN. 29 of 29 routes HEADER / TRIED_OK (all 15 callers of ROUTE_ROWS, plus 00a55500). No row needed inline, asm, volatile or a local model.
"TRIED_OK" = try.sh in my private tree only: no gate, no test run, no kit, no re-check of other includers of the three edited headers.
AGREE.tsv: for each (home, caller), the home port's COMDAT v the caller's copy (comdat_cmp): IDENTICAL for all, plus the pa.sh count of the other shared copies.

## Recipe that generalises
Caller: explicit instantiation of the shared-header member (`_M_insert_overflow`, `_M_fill_insert`, `push_back`, `reserve`) with the real T, plus
FABLE_STLP_OUTOFLINE_UNINIT_COPY / _FILL_N. Home: explicit instantiation of the helper itself with the caller's same prologue (recipes/homes/).
- Size mode (CFadeInFadeOutBase, CTCInventory TU): `#pragma optimize("s", on)` before the includes, no "y" off.
- reserve: FABLE_RETAIL_STLP_VECTOR + _VECTOR_RESERVE + _RESERVE_ALLOCATE_AND_COPY + _VECTOR_C + _ALLOCATE_COPY_ORIGINAL_SCOPE_PASS22.
- The caller also emits the element's copy ctor. Where that home is strong it must be re-ported in the same kit: 00592d97, 005ba48a, 009f69b0,
  00f28ba0 (and 007701c0 _M_clear). Sources are in recipes/homes/, all grade MATCH / RELOCATION_MATCH and agree with the caller.
  Emit helper: `#pragma inline_depth(0)` only for 005ba48a (user-written ctor); for implicit ctors it changes the body, so leave it out.
- Generated classes with `_pad_` members: an implicit copy ctor copies the pads (105 v 84 bytes). Natural padding fixes it.

## Clash settled: three element types, no shared spelling
- 006d3770 / 006d37b0 = pair<CCharString,long> (CTCWife::OnSerialise).
- 006fb1c0 / 006fb200 = pair<CCharString,float> (C3DAnimationStats::GetAllEvents, CFillEvents::Events).
- 0086ab10 / 0086ab50 = CRandomAppearanceMorph::CMorphSet::CMorphSetSkeletalMorph (CMorphSet::SkeletalMorphs).
The bodies are byte-identical, so only callers and PDB types tell them apart; pair<CCharString,int> is right for none.

## Kits (kit_group) and order
1. weapontrail_points, gametext_tag: no outside row needed. Start here.
2. weapontrail_strings, skeletal_morph, gametext_group, composite_blend, input_package.
3. pair_long_float: one kit. 006d4680's right name is today the self of 00a55500, and 00a55500 binds the old self of 006fb1c0.
4. inventory_fade, souls_wave: need recipes/headers.patch.
5. genericvar: blocked, 009efa50 is in A_INFLIGHT.

## Weakest points
- souls_wave uses two new opt-ins (noinline _Construct, declaration-only __copy_ptrs) chosen because they reproduce the bytes, not from other evidence.
- Outside binders that need only a respell (ROUTES.tsv other_binders) were not compiled, except 00a55500 which grades RELOCATION_MATCH.
- 009f6fe0 and 00f26e60 in NAME_FIXES.tsv are name evidence only, not re-ported.
- tools/try.sh and tools/cc.sh in this folder have a 45 s stop (was longer).

## Rulings needed
- 18 of the 25 homes are strong today and become pick-any by explicit instantiation of the shared template (the form 006d45c0 and 006cac20 already use). Please confirm that
  this meets rule 3, whose text asks for "real header body plus address helper".
- Copy ctor homes 00592d97, 009f69b0, 00f28ba0: strong user-written body becomes the implicit one, emitted by an anonymous helper. Please confirm.
- Claims for the rows marked "outside the lanes, needs a claim".
