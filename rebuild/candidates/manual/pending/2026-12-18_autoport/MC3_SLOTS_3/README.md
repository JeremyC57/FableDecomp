# MC3_SLOTS_3

Five virtuals that only vtables reference get manifest rows and byte-matching sources: the player creature's bullet-time world update, the spell container list's AddChild, and three CDraggable mouse-cursor handlers. Each name is the class's RTTI vtable slot, checked against both PDB name sets.

| Address | Function | Grade | Name evidence |
|---|---|---|---|
| 0x006A9510 | CThingPlayerCreature::WorldUpdateBulletTime | MATCH | slot 20 of 0x012457FC; Ego_r + FableWin |
| 0x00545370 | NUISystem::CSpellContainerList::AddChild | RELOCATION_MATCH | slot 59 of 0x012475C4; Ego_r + FableWin vtable slot names (neighbours agree) |
| 0x0055A740 | NUISystem::CDraggable::OnUnhovered | RELOCATION_MATCH | slot 144 of 0x0124BA94; Ego_r + FableWin |
| 0x0055A7C0 | NUISystem::CDraggable::UpdateMouseCursor | RELOCATION_MATCH | slot 153 of 0x0124BA94 / CScrollBar 0x0124B7E4; Ego_r + FableWin |
| 0x0055A660 | NUISystem::CDraggable::OnLeftUnclicked | RELOCATION_MATCH | slot 147 of 0x0124BA94; Ego_r + FableWin |

0x006A9510's name comes from its vtable slot after aligning the debug tables: Ego_r / FableWin carry three editor-only virtuals that retail lacks (CThingPhysical GetPropertiesStruct / SetFromPropertiesStruct, CThingPlayerCreature::EditWorldUpdate). With those removed, retail slot 20 is the debug tables' WorldUpdateBulletTime, and slots 18, 19, 21 and 22 all agree (4/4). The unshifted lookup (debug slot 20 = CThing::ValidateThing) is off by the 93 v 96 table lengths.

PK_DEBT: 0x00545370's push_back pulls in two NEQ STLport copies of `vector<CComponent*>` that the build already has: `_M_insert_overflow` (0x00485DBC; leaf-reached) and `push_back` (0x00486024). comdat_cmp shows both are object-identical to the copies the landed 0x005E5F30 emits (also 0x0055FEC0), so this is existing debt and the row adds no new body.

Headers (guarded, add-only opt-ins; no layout change):
- `CThingPlayerCreature.h`: `FABLE_RETAIL_CTHINGPLAYERCREATURE_WORLDUPDATEBULLETTIME` (the declaration; the header's asserts are `FABLE_STATIC_ASSERT_AT`).
- `NUISystem_CSpellContainerList.h`: `FABLE_RETAIL_CSPELLCONTAINERLIST_ADDCHILD` (the declaration), as the `#elif` branch of a three-way block at the tail member. The `#if` branch, `FABLE_RETAIL_CSPELLCONTAINERLIST_VTABLE`, is for the coming owner port MC3_SPELLLIST_1 of the constructor 0x00544B70: InputDelay at +0x1a4, the overrides, and the new protected slots 151 / 152 ScrollUp / ScrollDown. A local compile of that owner matches the retail constructor, and all 153 + 8 + 1 vftable slots name the right functions. The `#else` keeps the HEAD pad line verbatim. The header uses `FABLE_STATIC_ASSERT`, so its seven comment-only lines were merged into one to keep the line count.
- `NUISystem_CMouseCursor.h`: `FABLE_RETAIL_CMOUSECURSOR_TURNTO`, CMouseCursor's three new virtuals at slots 149 / 150 / 151 of 0x0124C22C (TurnToHand 0x0055C810, TurnToClosedHand 0x0055C860, TurnToPointer 0x0055C5B0, all landed under these names; body sizes 0x50 / 0x70 / 0x20 agree with the Ego_r.pdb bodies).
- `NUISystem_CManager.h`: `FABLE_RETAIL_CMANAGER_DROPCOMPONENT`, FableWin.pdb `?DropComponent@CManager@NUISystem@@QAEXPAVCComponent@2@@Z` / `?GetDroppedComponent@CManager@NUISystem@@QAEPAVCComponent@2@XZ` (one PDB), inline over PDropped +0xBC.

Table add (TABLE_CHANGES.tsv). The tracker moves 0x0055AEF0 from standin to split_fixable. The shared-header spelling of the hovered list, `?GAlreadyHovered@CHoverable@NUISystem@@1V?$list@PAVCHoverable@NUISystem@@V?$allocator@PAVCHoverable@NUISystem@@@std@@@std@@A`, is left unbound: 0x013B8AD4 already carries seven stand-in spellings and has no status move, so a table add would be an untracked gain. Binding it belongs with the port of its first binder, 0x0055BB40.
- `?OnUnhovered@CClickable@NUISystem@@MAEXXZ` -> 0x0055AEF0, the base call of 0x0055A740. The landed self there is still the placeholder `?OnUnhovered@CClickable_Retail@@QAEXXZ`; its respell is a class (kind) change, so it goes back in NAME_FIXES.tsv instead of this kit.

## Landing
Queue subject: land: MC3_SLOTS_3, five vtable-only virtuals (player bullet-time update, spell list AddChild, CDraggable cursor handlers) get rows (missing code, 5 rows)
Body: Each address is named from its RTTI vtable slot, checked against the Ego_r / FableWin name sets, and compiled to the retail bytes. Four guarded add-only header opt-ins and one table add (CClickable::OnUnhovered's real name) are added.
