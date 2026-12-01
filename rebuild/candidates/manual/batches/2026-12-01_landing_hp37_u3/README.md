# HP37 landing (2026-12-01): F567-1 / F567-1b, ProcessCoverThingList on two header opt-ins (0x00979260, 0x0097AAE0)

Hand-back: `pending/2026-12-01_hp37_handback/` (unit hp37_u3; HP37 continues). Rulings RN567-1..3 (NF567 section), RHP37-1 / -2.
agree_pdb 32,650 -> 32,652, agree_std 5,340 -> 5,342 (0x00979260 / 0x0097AAE0 rtti_identified -> agree_pdb; the sort instances 0x00979870 /
0x0097B660 split_unknown -> agree_std, closing, not split_pdb_multi, as the "Sort unit, required check" asked).

## Headers (add-only opt-ins)
- engine/CThingCompare_InDirectionOfAndNearestToHeuristicBitch.h `FABLE_RETAIL_CTHINGCOMPARE_INDIRECTIONOFANDNEARESTTOHEURISTICBITCH_CTOR`:
  the FableWin ctor `(const C3DVector& pos, const C3DVector& dir) : Pos(pos), Dir(dir) { Dir.Normalise(); }`.
- engine/CAIStateGroup_EnemyCreatureBase.h `FABLE_RETAIL_CAISTATEGROUP_ENEMYCREATUREBASE_TYPED_PTARGETTHING`: PTargetThing as its Ego_r type
  CIntelligentPointer<CThingCreatureBase> (+0x14; RN567-1, no cast); the two asserts below pinned FABLE_STATIC_ASSERT_AT(97 / 98).

## Rows
Both selves -> the Ego_r + FableWin `...AAV?$vector@PAVCThing@@...` spellings; the sort callee moves from the SortCoverThings stand-ins to the
tokened `??$sort` instance (one compiler `/alternatename`, NF531-1 checked by HP37). Table: the two SortCoverThings deletes only (RN567-2);
the witness stage derived no missing pair, so no tokened add was needed.

## Coordinator checks
- Includers: HP37's equiv over the 97-row closure (real 0, token 76, 21 through unselected #if branches). Coordinator sample: 19 of the 76
  flagged rows graded with HEAD's headers and with the overlay, 19 / 19 wins both sides, all 38 objects equal (symbols and every non-debug
  section) once `?A0x` anon-namespace hashes (compile-path dependent) are normalised.
- Layout: 22 / 22 reproduced with the committed `lane_tools/layout/laymove.py` (RHP37-2).
- land_all: pre, lander 2 landed / 0 held (self_symbols lines added), multi-target 21 -> 21, tracker exactly the 4 expected moves, pk clean,
  witness 0 missing pairs. T3: nf303 0x00A01B50 / 0x004C73D0 pulled and restored.
