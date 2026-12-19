# MC3_SPELLLIST_1

CSpellContainerList's two this-adjusting deleting-destructor thunks get rows: 0x005455D0 for the CObserver sub-object at +4 and 0x005455E0 for the CActionParam sub-object at +0x18. VC7.1 emits them only beside the vftables, in the translation unit that stores the vptr. So the owning constructor 0x00544B70 moves from its local partial models to the shared header, and the thunks become Option S thin rows that include it. The class's ??_G 0x005455F0, landed under the placeholder `?ScalarDeletingDestructor@CSpellContainerList@@QAEPAXI@Z`, becomes a thin row of the same unit under its real name `??_GCSpellContainerList@NUISystem@@UAEPAXI@Z`. This is a class respell, so it is done in place here.

| Address | Function | Grade | Name evidence |
|---|---|---|---|
| 0x00544B70 | NUISystem::CSpellContainerList::CSpellContainerList(long) (owner, in place) | RELOCATION_MATCH | landed; now on engine/NUISystem_CSpellContainerList.h |
| 0x005455F0 | NUISystem::CSpellContainerList `scalar deleting destructor' (thin, respelled in place) | RELOCATION_MATCH | slot 0 of 0x012475C4; FableWin ??_ECSpellContainerList@NUISystem@@UAEPAXI@Z (its alias) |
| 0x005455D0 | `vector deleting destructor' adjustor{4} | RELOCATION_MATCH | slot 0 of 0x012475A0; VC7.1 thunk mangling |
| 0x005455E0 | `vector deleting destructor' adjustor{24} | RELOCATION_MATCH | slot 0 of 0x01247598; VC7.1 thunk mangling |

Header: `NUISystem_CSpellContainerList.h` (the `FABLE_RETAIL_CSPELLCONTAINERLIST_VTABLE` branch MC3_SLOTS_3 landed: InputDelay, the virtual destructor, Initialise, ChangeState, ProcessEvent, AddChild and the protected new slots 151 / 152 ScrollUp / ScrollDown) is tidied per main's ruling. The five-line VIRTUALS evidence comment, the five-line class comment and the OFFSETS comment line, which UISLOTS_1 / SLOTS_3 merged or dropped to hold __LINE__, are restored from git history (57fb51a78e^). The size assert is pinned with `FABLE_STATIC_ASSERT_AT(49, ...)` (rebuild_abi.h), and the VTABLE and ADDCHILD branch members are on separate lines. Layout and declarations are unchanged; only lines move.

vftables: vtgate2 does not handle multiple-inheritance vftables, so VT_ACCEPT.tsv records its verdict. A hand check of all 153 + 8 + 1 slots against retail finds every relocation names the function at the retail entry. Three slots name addresses that have no row yet: AddSpellSelectionChild 0x00544310, AddSpellIndicationChild 0x00544330 and SetSpellToAssign 0x00544100 (FableWin names, the header's VIRTUALS opt-in).

Tables: the shared ??_7 spellings for +0 and +0x18 and the ??_E alias of the ??_G are added. The three local-model ??_7 spellings of the old owner and the old ??_G source's `?Dtor@CSpellContainerList@@QAEXXZ` are deleted. So 0x012475C4 holds two spellings for now (agree_unverified → split_fixable in EXPECTED_MOVES), and NAME_FIXES.tsv asks for the 0x00544C10 respell that brings it back to one. Other moves: the thunks and the ??_G reach agree_pdb / agree_std, 0x00544C10 and 0x012475A0 go to agree_pdb, and 0x01247598 goes split_unknown → split_fixable.

Table note: the old primary spelling `??_7CSpellContainerList@NUISystem@@6BCComponentRoot@1@@` (0x012475C4) stays bound, because the landed destructor row 0x00544C10 still defines it from its local model (orphan census). The IComponentA / IComponentB spellings, which nothing else names, are deleted.

## Landing
- Queue subject: `land: MC3_SPELLLIST_1, CSpellContainerList's two deleting-destructor adjustor thunks get rows; its constructor and ??_G move to the shared header (missing code, 2 rows + 2 in-place ports)`
- Body: `The constructor 0x00544B70 now builds on engine/NUISystem_CSpellContainerList.h (opt-in _VTABLE), so its translation unit emits retail's vftables, the ??_G and the two this-adjusting thunks 0x005455D0 / 0x005455E0. The thunks land as Option S thin rows of it, and the ??_G 0x005455F0 becomes one too, respelled from its placeholder to ??_GCSpellContainerList@NUISystem@@UAEPAXI@Z.`
