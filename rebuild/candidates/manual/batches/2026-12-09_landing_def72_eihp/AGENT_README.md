# run eihp (agent DEF72, 2026-12-09): header port of 0x0091D930 CAIStateGroup_EnemyCreatureBase::IsInRangeOfHiddenPosition (brief scope 3)

One row, one header (HEADERS/engine/CAIStateGroup_EnemyCreatureBase.h, add-only), no table / self / test / catalog / descriptive change, no tracker move,
no T3 pull, relabel.tsv empty. Base wt_T1B2 at 0f5fed3ff6. Independent of every other DEF72 run.
Row (rowchk 2026-12-09: UNMATCHED 0, B pools 0, acctB rows.txt 0, no T3 line, no claim line): 0091d930.

## What changed
- Row: the row-local CAIBrain / CAIStateGroupBase / CAIStateGroup_EnemyCreatureBase / CThingCreatureBase models and the row-local NCreatureHiding
  declaration are gone. It now includes engine/CAIStateGroup_EnemyCreatureBase.h (VIRTUAL_MODEL branch, TYPED_PTARGETTHING), engine/CAIStateGroupBase.h
  (PeekWorldMap via AIACTIONS + SPEECH, PeekThingSearchTools via PEEK + PEEK_PROTECTED, inline GetCreature), engine/CAIBrain.h, engine/CThingAICreature.h
  and engine/NCreatureHiding.h. Body text: `GetCreature()->GetPos()` -> `GetCreature().GetPos()` (the header GetCreature returns a reference). Self
  `?IsInRangeOfHiddenPosition@CAIStateGroup_EnemyCreatureBase@@IBE_NAAVC3DVector@@_N@Z` unchanged (Ego_r + FableWin).
- Header: new default-off macro **FABLE_RETAIL_CAISTATEGROUP_ENEMYCREATUREBASE_ISINRANGEOFHIDDENPOSITION**, inside the VIRTUAL_MODEL class after slot 21:
  `bool IsInRangeOfHiddenPosition(class C3DVector&, bool) const;` (protected, non-virtual: no slot, no layout change). The asserts below it are already
  `FABLE_STATIC_ASSERT_AT`, so the added lines move no `__LINE__` token. The opt-in exists only in the VIRTUAL_MODEL branch (not in the FABLE_RETAIL_CAISTATEGROUP_ENEMYCREATUREBASE
  branch or the flat struct).
- logs/ppid.txt: 141 landed includers same, 0 DIFF; controls: the run row DIFF (positive control).

## Evidence / inference
- Nothing new is inferred: the declaration is the row's own both-PDB self; the row now reads PTargetThing through its Ego_r type CIntelligentPointer<CThingCreatureBase>
  (was a row-local CIntelligentPointer<CThing>).
- Test unchanged (not shipped in the run).

## Gates (evidence/)
- Non-strict: RELOCATION_MATCH PASS at head, new and after. Strict: head fails (4 x SHARED_HEADER_AVAILABLE); new and after RELOCATION_MATCH PASS.
- relsym 0 problems head / new / after. pk: new 1 EQ 22 NOADDR (head 1 EQ 21 NOADDR; the gained NOADDR are the header inlines CAIBrain::GetCreature,
  CAIStateGroupBase::GetCreature, CIntelligentPointer<CThingCreatureBase>::Get, all inlined in retail, no table address); 0 NEQ, same against main.
- postsim 0 holds; purity genuine; passchk 0 bad; ppcheck same; vtgate2 / vtmi OK; witness 0 missing pairs.
- land_check pre PASS, rest PASS (after the claim check). Tracker: no move.
