# runs/uCG (agent BEH33, 2026-12-07): 0x0074BAA0 CTCCreatureGenerator::UpdateCreatureTrigger ported onto the shared headers -- READY (HEAD alone)

| address | change | grade |
|---|---|---|
| 0x0074BAA0 | `?UpdateCreatureTrigger@CTCCreatureGenerator@@IAEXJ@Z` (self unchanged) full port: the row-local CTCCreatureGenerator (retail offsets), CThingCreatureBase, CListNode and unused C2DVector models -> engine/CTCCreatureGenerator.h retail branch + engine/CThingCreatureBase.h | RELOCATION_MATCH PASS strict headers + strict leaf (HEAD test); 134 / 134 instructions vs retail |

Headers: none changed. Existing opt-ins only: CTCCreatureGenerator.h `FABLE_RETAIL_CTCCREATUREGENERATOR` + `_UNDEAD` (std::list CreatedCreatures +0x18:
`CreatedCreatures.empty()` = retail `mov eax,[esi+18h] ; cmp [eax],eax`) + `_TRIGGERERS` (std::vector CreatureTriggerers +0x1c) + `FABLE_RETAIL_GENERATOR_FRAME_PASS29`
(the protected `UpdateCreatureTrigger(long)` declaration; the same set as the landed caller FrameUpdate 0x0074C130), CThingCreatureBase.h retail branch,
CMainGameComponent.h `_CONVERTWFTOSECONDS` (0x00415FD3), CEnginePersistentPrimitiveBase retail (the header's DebugPrimitives vector needs it).
Members by Ego_r name: GenParams.SelfTriggerRadius (+0x2c), GenParams.SelfTriggerResetInterval (+0x34), the parent through CTCBase::GetParentThing() (+0x04 in place).
Checks: pk EQ=0 NEQ=0 NOADDR=6; GATE2 OK 1/1; relocation symbols: GetPItem / GetPos / ConvertWFToSeconds / CreateCreatures DEF at their landed rows,
`__ftol2` the landed CRT row 0x00BFEA70 (as HEAD). No table change (reloc_bindings has no line witnessed by 0x0074BAA0), no relabel, no move
(EXPECTED_MOVES empty: header-only). land_check pre (no-claim copy): PASS.
