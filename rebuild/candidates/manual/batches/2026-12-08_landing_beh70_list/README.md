# Landing beh70_list (2026-12-08): BEH69 NAME_FIXES, 0x0094CB40 onto list<CThingObject*> and 0x0080FAD0's PTarget

Agent BEH70 (brief `pending/2026-12-06_alloc_factories/BRIEF_BEH70.md`, queue `PRIORITY beh70`), coordinator account A. Agent README: AGENT_README.md.
- 0x0094CB40 CAIStateGroup_GameMaster::GetSeat is ported off its local CStlList<CThing*> model onto the STLport list<CThingObject*> (FableWin GetSeat uses
  list<CThingObject*>). Its binding of 0x00792240 becomes the real `_List_base<CThingObject*>` destructor. The CStlList line is deleted (TABLE_CHANGES.tsv).
- 0x0080FAD0's PTarget is CIntelligentPointer<CThingCreatureBase> (binder-only, R-NFB11-3).
- Both RELOCATION_MATCH + PASS; strict and vtgate2 as at HEAD.
- reloc_bindings: 1 delete. 1 hand rewitness (HAND_TABLE_CHANGES.tsv), applied by hook: the made-up `??0CIntelligentPointerConstThing@@QAE@PBVCThing@@@Z 00668b60` line
  moves its witness from 0x0080FAD0 to 0x0078E820, because 4 other rows still use it (agent NAME_FIXES).
- Lander: 2 landed, 0 held. Multi-target lines 21 -> 21. Tracker: exactly 1 move (0x00792240 split_unknown -> agree_std).
- pk: 1 NEQ debt line, also NEQ in HEAD's object (logs/UNEXPECTED.txt). Witness: 0 of 2 rows miss a pair, control 4 of 4.
- Derived: 3 slot adds, all other_spelling `?v00@` placeholders; skipped (DERIVED_skipped.tsv).
- RN69-4 (0x00743250 / 0x00743B10, the CHoverAnim pair) stays held: no second source found.
