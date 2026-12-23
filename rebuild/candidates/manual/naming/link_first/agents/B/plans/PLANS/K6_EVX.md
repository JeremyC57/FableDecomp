# K6_EVX GETDEF OF THE EXPRESSION DEFINITION (00593666): READY, 2 rows; graded and tested 2026-12-23 (SR24)

READY TO BUILD. engine/NEntityEvents_CEventExpressionPerformedTo.h is released to B by account A (passed on by "main", 2026-12-23), opt-in name as below. The row 0084b010 also stands in name_risk/research/editors/ROWS.tsv ("claim B"); see that B holds the claim before the build.

00593666 is `CDefinitionManager::GetDef<CExpressionDef>`. Its one wrong binder is 008954a0 (CGameScriptInterface::EntityFollowThing); 00846dd0 and 00847470 bind the right name already. 008954a0 takes the shared CDefPointer and the shared event class, and so its call of the event constructor 0084b010 gets the PDB name as well; 0084b010 follows with its own name.

Header (add-only): engine/NEntityEvents_CEventExpressionPerformedTo.h, new switch FABLE_RETAIL_CEVENTEXPRESSIONPERFORMEDTO_GETLIFETIME_DECL: `virtual long GetLifeTime() const;` 0x00810EE0, so that the fifth slot of table 01274240 keeps its retail target. Text: ORIG_OPEN/newh_K6/engine/. With the switch undefined the text is HEAD's byte for byte, and no landed file names the switch.

Closes by OPEN.tsv: 00593666 (1).

## Rows (2)

- 0084b010 `<plans>/src_K6_EVX/0084b010.cpp`: RELOCATION_MATCH; test PASS (text unchanged); self becomes `??0CEventExpressionPerformedTo@NEntityEvents@@QAE@PAVCThingCreatureBase@@JABV?$CDefPointer@$$CBVCExpressionDef@@@@JJ@Z`
  - call 0123e7d8: `??_7CIntelligentPointer@@6B@` becomes `??_7?$CIntelligentPointer@VCThingCreatureBase@@@@6B@`
  - call 00a01b90: `?SetPItem@CBaseIntelligentPointer@@QAEXPAX@Z` becomes `?SetPItem@CBaseIntelligentPointer@@QAEXPAVCBaseObject@@@Z`
  - strong becomes pick-any: the constructor is the inline member of the shared header now, written out through a helper in an anonymous namespace. The only other definer of the name, 009041a0, holds the same 89 bytes with the same references (compared), and so does 008954a0.
- 008954a0 `<plans>/src_K6_EVX/008954a0.cpp`: RELOCATION_MATCH; test PASS (text unchanged); self stays
  - call 00593666: `?GetDef@CGameDefinitionManager@@QAE_NABVCCharString@@PAUCDefPointerExpressionDef@@@Z` becomes `??$GetDef@VCExpressionDef@@@CDefinitionManager@@QBE_NABVCCharString@@PAV?$CDefPointer@$$CBVCExpressionDef@@@@@Z`
  - call 0084b010: `??0CEventExpressionPerformedTo@NEntityEvents@@QAE@PAVCThingCreatureBase@@JABUCDefPointerExpressionDef@@JJ@Z` becomes `??0CEventExpressionPerformedTo@NEntityEvents@@QAE@PAVCThingCreatureBase@@JABV?$CDefPointer@$$CBVCExpressionDef@@@@JJ@Z`
  - the text is the one that B7 had made for kit k7ab and dropped there (of_k4s); all local models are gone.

Lines table: `<plans>/K6_EVX_lines.tsv` (2 self, 2 source, 2 test, 4 call, 2 kind, 4 binding, 2 move, 2 stays_open).

## Names that stay open after this kit

- 00a01b90: stays: 008110a0 binds ?SetPItem@CBaseIntelligentPointer@@QAEXPAX@Z 0084ae00 binds ?SetPItem@CBaseIntelligentPointer@@QAEXPAX@Z 00982320 binds ?SetPItem@CBaseIntelligentPointer@@QAEXPAX@Z 00883180 binds ?SetPItem@CBaseIntelligentPointer@@QAEXPBVCThing@@@Z
- 0123e7d8: stays: 00666090 binds ??_7CCreaturePointer@@6B@ 00693c70 binds ??_7CCreaturePointer@@6B@ 007a09b0 binds ??_7CCreaturePointer@@6B@ 006624f0 binds ??_7CIntelligentPointer@@6B@

## Checks

- Class tables (vt.sh, vtpre): 0123e7d8, 0124f2c4 and 01274240 with all slots right in both rows.
- Copies: no copy of a function with a home differs from its home. New unused copies without a retail address: the small members of CDefPointer, CIntelligentPointer and CEventBase from the shared headers.
- lmpre: 0 new models, OK. selpick: 0 STOP, 0 LOOK. split.py: no name that is right today becomes split.
- Left out: 0084b670, the deleting destructor of the same class. Its own name is a made-up `__fastcall` function; the pick-any `??_GCEventExpressionPerformedTo` of both rows is not bound to it by this kit. It stands in editors/ROWS.tsv too, with 0084b690 (the destructor).
