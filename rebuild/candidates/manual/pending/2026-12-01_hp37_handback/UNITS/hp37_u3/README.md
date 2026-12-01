# Unit hp37_u3 = unit 00979260 (F567-1 + F567-1b; RN567-1..3; HEAD 9e5f3ba28b)

Rows (2): 0x00979260 CAIStateGroup_CreatureAdvanceInCover::ProcessCoverThingList, 0x0097AAE0 CAIStateGroup_CreatureTakeCover::ProcessCoverThingList
(HP36's rows/fA drafts, unchanged). Selves -> the Ego_r + FableWin `...AAV?$vector@PAVCThing@@V?$allocator@PAVCThing@@@std@@@std@@@Z` spellings.
0x00979870 / 0x0097B660 (the two sort instances) are not edited; they close through the two table deletes (the "Sort unit, required check").

Headers (HEADERS/, HEADERS.diff; both add-only under new opt-ins, re-applied on the 9e5f3ba28b copies):
- engine/CThingCompare_InDirectionOfAndNearestToHeuristicBitch.h: `FABLE_RETAIL_CTHINGCOMPARE_INDIRECTIONOFANDNEARESTTOHEURISTICBITCH_CTOR`, the FableWin
  ctor `(const C3DVector& pos, const C3DVector& dir) : Pos(pos), Dir(dir) { Dir.Normalise(); }`. Includers: 2 rows (the unit's).
- engine/CAIStateGroup_EnemyCreatureBase.h: `FABLE_RETAIL_CAISTATEGROUP_ENEMYCREATUREBASE_TYPED_PTARGETTHING`, PTargetThing as its Ego_r type
  CIntelligentPointer<CThingCreatureBase> (+0x14, same offset; RN567-1: no cast of the opaque member). The two asserts below it are pinned
  FABLE_STATIC_ASSERT_AT(97 / 98) (their old lines). Includers: 95 rows (hclosure superset).

Gates (evidence/):
- vland HEAD v new (overlay on the new side): non-strict RELOCATION_MATCH both rows both sides; strict HEADER_POLICY (warns 4) -> RELOCATION_MATCH
  (warns 0) on both rows. objcmp: leaf raw-equal 130 / 130 each; only the self, the sort callee and the model copies change.
- .drectve: DIFF by one compiler-emitted `/alternatename:??$sort@...?A0x<tok>@@...=?sort@std@@YIX...` (FABLE_RETAIL_STLP_SORT_FASTCALL, the 101
  landed rows' declaration). NF531-1 met (nf531_1.txt): declared in stlport/fable_containers.h; the right-hand side is in no table line and no
  rebuild/src file; no `drectve` T3 line names 0x00979870 / 0x0097B660.
- pk (--merge-anon --fold-eg --leaf=<self>): no NEQ; every gained copy NOADDR leaf=n reach=n (comparator ctor, CIntelligentPointer<CThingCreatureBase>::Get,
  the two GetCreature, vector begin / end). The typed member's vftable / dtor are not emitted by these objects (no ??_7, no dtor copy: nm/).
- Layout (tools/laymove_hp37.py; LAY_FORCE=1 LAY_FLAG=-fdump-record-layouts, since -complete crashes clang 18 on these TUs and plain mode lays out
  only what Sema needs; forcing appends `sizeof` lines to a COPY of each source; control re-run in that mode: same verdicts, layout/): 22 pairs
  SAME_OFFSET (PBrain +4, PThreat -> PTargetThing +0x14, CAIBrain::Creature +0x18, CCoverThingCompare -> comparator Pos / Dir + sizeof 16,
  CThingVector -> vector _M_start / _M_finish + sizeof 12, C2DVector X / Y).
- Definer link (EXPECT.txt first): 0 added; control +1 exactly the new 0x00979260 self.
- Equiv (equiv_check.py, a token planted in each edited header): closure 97 rows; real 0; token 76 rows flag; the 21 others reach the headers
  only through #if branches they do not select (noflag.txt: cpp of the token tree, token absent). pin_asserts: 0 to pin (the hunk pins its own two).
- name_gate: FAIL(7) / FAIL(8) -> FAIL(1) each; the one FAIL is the sort target's HEAD split (`[landed: ?SortCoverThings...]`). RN567-3 run:
  name_gate (NF489 NG_ROOT copy) against the tracker sandbox table with the two deletes: PASS both, the sort target reads agree_std. So the FAIL
  is the target's HEAD status (like for like), not a missing token merge.
- Table: differential: only the sort callee changes (stand-in -> tokened ??$sort, same target). TABLE_CHANGES: the two SortCoverThings deletes
  only (RN567-2); the tokened adds are left to the landing witness stage. apply_table --dry: misses 0, multi-target 21 = 21.
- Census: SortCoverThings / CCoverThingCompare only in the two rows; the old CThingVector ProcessCoverThingList selves are in no table line.
- Tracker (sandbox base = coordinator base): 0x00979260 / 0x0097AAE0 rtti_identified -> agree_pdb; 0x00979870 / 0x0097B660 split_unknown ->
  agree_std (closing, not split_pdb_multi); agree_pdb +2; 0 NEW_SPLIT. Note: self_symbols.tsv has no line for either row (SELF_SYMBOLS applied 0
  of 2 in the sandbox; the tracker read the Leaf lines): the lander adds them.
- T3: no line names the unit or sort rows; 2 pull_and_restore (relocation targets 0x00A01B50 / 0x004C73D0). Hash-keyed lists: 0.
