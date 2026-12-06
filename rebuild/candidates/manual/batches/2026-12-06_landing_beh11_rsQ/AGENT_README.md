# runs/rsQ -- 12 of BEH10's R522-7 holds, as header ports (agent BEH11, worktree wt_BEH11 = HEAD 000d368a5e)

land_scripted run dir. **Landing order: the headers in `HEADERS/engine/` first** -- NEW CAIStateGroup_Clean.h, NEW CAIStateGroup_EatAtTable.h,
and add-only opt-ins in CAIStateGroup_ThrowLogsOnFire.h (`_VIRTUAL_MODEL`), CAIStateGroup_CleanHouse.h (`_VIRTUAL_MODEL`), CAIStateGroup_EatAtHome.h
(`_VIRTUAL_MODEL`), CAIStateGroup_GazeAtWork.h (nested `_GETOWNER` in `_RUNNABLE`), CAIStateGroup_WorkAtSchool.h (nested `_INITSTATEGROUP` in `_MOVE`)
-- then this run, with TABLE_CHANGES.tsv (BEH10 rsB's two deletes, witness 0x00917110) and `--release-t3 nf324` for exactly the four lines in
T3_CLOSED.tsv (0x00917110, 0x008FDB67, 0x009425E0, 0x00902134: each row's own-port line, closed on the shared header as 0x009340F0's was).
Every row's respelling is BEH10's (RESULTS.tsv old -> new, PDB Ego_r + FableWin at the retail vftable slot); what changed is the class model.

| row | orig/ -> rows/ | kind |
|---|---|---|
| 0x00902134 MinionSitOnSeat::GetPOwnerObject | free stand-in + local class -> member on CAIStateGroup_MinionSitOnSeat.h's landed `_VIRTUAL_MODEL` (slot 16 already declared; no header change) | rename + **port** |
| 0x00917110 ThrowLogsOnFire::IsRunnable | free stand-in -> member on new `_THROWLOGSONFIRE_VIRTUAL_MODEL` (: MoveGoodsBase retail branch); callees subA / subB -> the landed PDB selfs | rename + **port** |
| 0x009174D0 Clean::InitStateGroup | QAEXHH pad struct -> NEW CAIStateGroup_Clean.h (Ego_r members) | rename + **port** |
| 0x008FDB67 CleanHouse::AllowPriorityOverlap | free stand-in -> new `_CLEANHOUSE_VIRTUAL_MODEL` (: Clean) | rename + **port** |
| 0x00917AD0 CleanHouse::GetBuilding | `?M@S@@` pad struct -> `_CLEANHOUSE_VIRTUAL_MODEL`; PBrain->Creature->GetHomeBuilding() through CAIBrain.h / CThingAICreature `_HOMEBUILDING` (inline body as landed 0x00946400) | rename + **port** |
| 0x00919000 GazeAtHome::GetOwner | `?M@S@@` -> GazeAtHome.h's landed `_VIRTUAL_MODEL` (slot 14 already declared) | rename + **port** |
| 0x00919020 GazeAtWork::GetOwner | `?M@S@@` -> GazeAtWork.h `_RUNNABLE` + new `_GETOWNER`; GetWorkBuilding (`_HOMEBUILDING` + `_SAVE` + `_WORKBUILDING`, the nesting) | rename + **port** |
| 0x00946650 LightHomeCandle::GetBuilding | `?M@S@@` -> LightHomeCandle.h's landed `_VIRTUAL_MODEL` | rename + **port** |
| 0x00946670 LightWorkCandle::GetBuilding | `?M@S@@` -> LightWorkCandle.h's landed `_VIRTUAL_MODEL`; GetWorkBuilding | rename + **port** |
| 0x0096C870 EatAtTable::InitStateGroup | QAEXHH pad struct -> NEW CAIStateGroup_EatAtTable.h (`Duration = 0.0f`) | rename + **port** |
| 0x0096CB20 EatAtHome::GetBuilding | `?M@S@@` -> new `_EATATHOME_VIRTUAL_MODEL` (: EatAtTable; const MBE) | rename + **port** |
| 0x009425E0 WorkAtSchool::InitStateGroup | free stand-in -> WorkAtSchool.h `_MOVE` + new `_INITSTATEGROUP` | rename + **port** |

## Gates
| gate | result |
|---|---|
| vland --recheck-landed new_payload.json, STRICT_HEADERS=1 + STRICT_LEAF=1 (logs/vland_new.log) | 5 MATCH + 7 RELOCATION_MATCH, test PASS x12, 0 WARN; no RELOC_IDENTITY / RELOC_CONFLICT (grep count 0) |
| objsec HEAD v new under self old -> new (+ subA / subB -> PDB for 0x00917110) | ALL_EQ x7. The six getters (0x00917AD0, 0x00919000, 0x00919020, 0x00946650, 0x00946670, 0x0096CB20): leaf section + relocation identical to HEAD (symsec sha d80c7a321b78 home / a0d2ef88b409 work); each object gains two NOADDR inline COMDATs (CIntelligentPointer<CThingBuilding>::Get, CThingAICreature::GetHome/WorkBuilding) |
| pk_all --leaf=<new self> (PK_new.tsv) | 0 NEQ x12; NOADDR only the inline helpers above, not reached |
| vtgate2 | no row emits a ??_7 |
| hdrcheck2 | NEW Clean.h / EatAtTable.h; CHANGED x5 default=same, every pre-existing macro =same (only the new macros DIFF). ppsub over the 14 landed includers: 3 differ by a blank line only (diff -B equal: the opt-in's #else / #endif) |
| tracker (trksim) | exactly the 12 moves in EXPECTED_MOVES.tsv (rtti_identified -> agree_pdb); apply_table: multi-target 22 -> 22 |
| land_check pre | screen OK; stops at the claim check. Holds by hand: the only T3 hits are the four nf324 own-port lines in T3_CLOSED.tsv. Stale by hand: orig/ == repo x12; the base headers used unchanged at the repo |

Held out (same R522-7 family): 0x00970610 CreatureUseCoverBase::OnActivate and 0x0095B280 HoverHornetQueenTakeDamage::Update. The GetCreature
opt-in ruling 6 asks for already exists (CAIStateGroupBase.h `FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE` + CAIBrain.h `_GETCREATURE`), but it
returns CThingAICreature& through engine/CAIBrain.h, while both rows keep HEAD's row-local CAIBrain (PCreature typed CThingCreatureBase* / CThing*),
CWorld, CThingCreatureBase (and 0x0095B280 CThing, CAIStateGroupBase chain) models: using it means porting those local models onto their engine
headers too (RULINGS_NEEDED.tsv).

Also checked: no landed row `#include`s any row of this run (land_scripted's includer re-grade has nothing to do); the worktree's rebuild/include
is identical to the repo's (diff -rq clean after DEF8's landing).
