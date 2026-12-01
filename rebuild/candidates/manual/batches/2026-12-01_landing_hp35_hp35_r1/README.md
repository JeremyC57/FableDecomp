# HP35 landing (2026-12-01): ResetLastOpinionReactionFrame inline opt-in, 0x00960760 on the engine headers, 0x006CEAE0 owner form

The hand-back is in `pending/2026-12-01_hp35_handback/`. Rulings RHP35-1..4 are in BRIEF_NF_BATCH.md.
agree_pdb 32,630 -> 32,631 (0x00960760; 0x006C5630 / 0x006FEAE0 narrow 3 -> 2).

## Header (add-only opt-in)
engine/CTCCreatureOpinionOfHero.h `FABLE_RETAIL_CTCCREATUREOPINIONOFHERO_RESETREACTIONFRAME_INLINE` (F564-1): the member with its body, which
retail expands in 0x00960760.

## Rows
- 0x00960760 CAIStateGroup_DeedReactionRoot::OnReplace (NF561-2 / RN564-1 reissue): onto engine/CThing.h (GetTC / PeekTC, IsDead) and
  the flattened CWorld +0x74 member, every other kept model equal to HEAD's; no helper or `?A0x` symbol in its object; NF564's two table
  deletes (0x006FEAE0, 0x006C5630 stand-ins); T3 nf303 0x006FEAE0 closed.
- 0x006CEAE0 CTCCreatureOpinionOfHero::ResetLastOpinionReactionFrame: the out-of-line owner on the header's inline body in nf88's owner
  form (RHP35-1), so the new pick-any copies in 0x00960760's object have one definer (definer link +0).

## Held
0x00932990 + 0x00933250 (engine CThing form failed twice: CCharString collision, then DIFFER 407 v 435; HP36 with FABLE_RETAIL_CCHARSTRING),
with the CIntelligentPointer.h opt-in; the AnyGroup unit (RHP35-3). See HOLDS.tsv.
