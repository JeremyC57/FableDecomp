# MC3_UISLOTS_1

Eight small NUISystem virtuals that only vtables reference get manifest rows and byte-matching sources (6 RELOCATION_MATCH, 2 MATCH):

| Address | Function | Grade |
|---|---|---|
| 0x005498E0 | NUISystem::CTextSlider::AddActionOnBack | RELOCATION_MATCH |
| 0x00549970 | NUISystem::CTextSlider::AddActionOnSelected | RELOCATION_MATCH |
| 0x0054B240 | NUISystem::CSlider::AddActionOnBack | RELOCATION_MATCH |
| 0x0054B2D0 | NUISystem::CSlider::AddActionOnSelected | RELOCATION_MATCH |
| 0x0055BDF0 | NUISystem::CHoverable::AddActionOnHovered | RELOCATION_MATCH |
| 0x0055BE80 | NUISystem::CHoverable::AddActionOnUnhovered | RELOCATION_MATCH |
| 0x005455A0 | NUISystem::CSpellContainerList::SetNextSpellContainerAlpha | MATCH |
| 0x005455B0 | NUISystem::CSpellContainerList::SetNextSpellContainerPosition | MATCH |

Names: each address's RTTI vtable slot, matched to the same class's vtable in ego_r.exe and FableWin.exe, where both PDBs agree and so do the neighbouring slots. 0x005455B0 is named from FableWin.pdb alone, because Ego_r folded that slot into CDraggable::SetPositionBeforeDrag.

The six adders lazily allocate an STLport `std::list<CCountedPointer<CAction> >*` from the shared class header and push_back onto it.

Header: `engine/NUISystem_CSpellContainerList.h` gets a guarded, add-only opt-in `FABLE_RETAIL_CSPELLCONTAINERLIST_NEXT_SETTERS` (slots 149 / 150, nested in the existing OFFSETS opt-in). It has no layout change. To keep the `FABLE_STATIC_ASSERT` __LINE__ (and so step 4b header equivalence) unchanged, four comment lines are merged and one stale comment line is dropped ("Only the constructor is declared"). The line count stays at 51.

PK_DEBT: each list adder emits an unreferenced pick-any copy of `??1?$CCountedPointer@VCAction@NUISystem@@@@QAE@XZ`, whose retail address 0x00429B72 is an incremental-link jmp thunk (always NEQ). It is excused against the landed emitter 0x00549A00 (CTextSlider::~CTextSlider).

Tracker: 8 moves `-` → `agree_pdb` (EXPECTED_MOVES).

## Landing
Queue subject: land: MC3_UISLOTS_1, eight vtable-only NUISystem slider / hoverable / spell-list virtuals get rows under their PDB slot names (missing code, 8 rows)
Body: CTextSlider / CSlider AddActionOnBack and AddActionOnSelected, CHoverable AddActionOnHovered and AddActionOnUnhovered, and CSpellContainerList SetNextSpellContainerAlpha and SetNextSpellContainerPosition. Each name is proven by its RTTI vtable slot in the Ego_r and FableWin debug builds. One guarded opt-in is added to the CSpellContainerList header.
