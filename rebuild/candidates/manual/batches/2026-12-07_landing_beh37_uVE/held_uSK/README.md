# runs/uSK (agent BEH37, 2026-12-07): SetKiller 0x00669230 + its one binder 0x00663F50 -- HELD (binder form: needs the OnDie port or a ruling; both rows graded, handed back for the record)

| address | change | grade |
|---|---|---|
| 0x00669230 | port + respell `?AssignTarget_00669230@CClass_00669230@@QAEXPAVCBaseObject@@@Z` -> `?SetKiller@CThingDeadCreature@@QAEXPBVCThingCreatureBase@@@Z` (Ego_r 0x00545500 + FableWin 0x01D93310; Ego_r order SetKiller / SetPreceedingPAnimEntry / CEventDied ctor = retail 0x00669230 / 0x00669280 / 0x00669300): `PKiller = killer;` on CThingDeadCreature.h `_KILLER_PASS26` (CIntelligentPointer<const CThingCreatureBase> +0xD8) + new add-only `_SETKILLER`; the converting ctor temporary (vftable 0x0125AAEC, bound), inline operator= (`_ASSIGN`), dtor | RELOCATION_MATCH PASS strict headers + strict leaf (new test) |
| 0x00663F50 | binder (the only retail call, 0x00664250): the row-local `SetKiller(CThing*)` declaration -> `SetKiller(const CThingCreatureBase*)`, the existing C-style cast at the call retargeted; nothing else | RELOCATION_MATCH PASS non-strict = HEAD |

TABLE_CHANGES: replace `?SetKiller@CThingDeadCreature@@QAEXPAVCThing@@@Z` by the PDB spelling (target 0x00669230, witness 0x00663F50).
EXPECTED_MOVES: 0x00669230 split_unknown -> agree_pdb. pk: 0x00669230 EQ=2 NEQ=0; 0x00663F50 EQ=2 NEQ=0. vtgate2 2/2 OK. Relocation `??`: SetKiller PDB (bound by the replace),
the CIntelligentPointer<const CThingCreatureBase> vftable (existing data line), HEAD-unchanged lines of 0x00663F50. land_check pre (no-claim) PASS.
hdrcheck2 (logs/hdrcheck2.txt): CThingDeadCreature.h CHANGED, default and all 12 pre-existing macros `=same` (the new `_SETKILLER` DIFF, as expected); size assert already pinned
(FABLE_STATIC_ASSERT_AT(54)); includer proof 32 / 32 SAME. CThingDeadCreature.h is in BEH's set (`engine/CThing*.h`).
**Ruling:** the binder change is a parameter type in a row-local declaration (not name / access / qualifiers): R522-7 does not cover it, and BEH32 ruling 2 held a comparable
reshape (0x0093E2D0). Differences here: the target type is the row's own already-modelled `this` class, no reinterpret_cast is added (the existing C-style cast on GetPItem is
retargeted), and the full port of the 321-line OnDie is large. Default: hold the unit for the OnDie port (land neither row: the self alone would orphan the binder's line); accept only on an explicit ruling.
