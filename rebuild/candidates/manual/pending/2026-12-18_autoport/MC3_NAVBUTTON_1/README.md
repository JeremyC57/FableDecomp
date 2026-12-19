# MC3_NAVBUTTON_1

CNavButton's two this-adjusting deleting-destructor thunks (0x00558D10 for the CObserver sub-object at +4, 0x00558D20 for the CActionParam sub-object at +0x18) get rows. VC7.1 emits them only beside the vftables, in the translation unit that stores the vptr, so the owning constructor row 0x00558B90 moves from its local partial models to the shared header, and the thunks are Option S thin rows that include it.

| Address | Function | Grade | Name evidence |
|---|---|---|---|
| 0x00558B90 | NUISystem::CNavButton::CNavButton(long) (owner, in place) | RELOCATION_MATCH | landed; now on engine/NUISystem_CNavButton.h |
| 0x00558D10 | NUISystem::CNavButton `vector deleting destructor' adjustor{4} | RELOCATION_MATCH | slot 0 of 0x0124B024; Ego_d ??_ECNavButton@NUISystem@@W3AEPAXI@Z, jump target the ??_G 0x00558D30 |
| 0x00558D20 | NUISystem::CNavButton `vector deleting destructor' adjustor{24} | RELOCATION_MATCH | slot 0 of 0x0124B01C; VC7.1 thunk mangling for the retail +0x18 base (Ego_d's twin is WCA@, its debug +0x20) |

Header: `NUISystem_CNavButton.h` gains the guarded opt-in `FABLE_RETAIL_CNAVBUTTON_VTABLE`, which declares the inline empty virtual destructor (Ego_r ??1CNavButton@NUISystem@@UAE@XZ; the ??_G 0x00558D30 stores the three vptrs before ~CClickable, so the destructor is user-declared and inline, not implicit) and the ChangeState override 0x00558C70 (primary slot 48). The size assert is pinned with `FABLE_STATIC_ASSERT_AT(15, ...)` (rebuild_abi.h), so the typedef name stays the same; the evidence comments are untouched.

The owner now emits the class's ??_G as a pick-any copy. objdump shows it is byte- and relocation-identical to the copy the landed ??_G row 0x00558D30 emits (md5 of the disassembly with relocations matches).

vftables: vtgate2 does not handle multiple-inheritance vftables (GATE2 BAD for the owner and both thin rows, VT_ACCEPT.tsv). A hand check of all 159 slots against retail 0x0124B04C / 0x0124B024 / 0x0124B01C (relocation symbol against self_symbols / reloc_bindings at the retail entry) finds every slot right except three CClickable overrides whose landed selves are still placeholder spellings. Those are slot 141 0x0055AF30, slot 144 0x0055AEF0 and slot 149 0x0055AD30; the proven names go back in NAME_FIXES.tsv. Slot 48 (0x00558C70) names the landed ChangeState row's leaf.

Table deletes: the old owner's three local-model ??_7 spellings (witness 0x00558B90). The shared spellings are already bound, by the copy constructor 0x00558BC0.

No-home booking: the owner's translation unit now emits `??_GCNavButton@NUISystem@@UAEPAXI@Z` (vftable slot 0 and the thunks' target). The landed home row 0x00558D30 has that leaf but no self_symbols line, so NOHOME_BOOK.tsv books the copy at `addr:00558d30`. This follows the P5C_HEAP_2 / N1_E1FIX ??_G bookings, and the copy is byte-identical to the 0x00558D30 row's.

## Landing
Queue subject: land: MC3_NAVBUTTON_1, CNavButton's two deleting-destructor adjustor thunks get rows; its constructor moves to the shared header (missing code, 2 rows + 1 owner port)
Body: The constructor 0x00558B90 now builds on engine/NUISystem_CNavButton.h (a guarded opt-in adds the inline destructor and the ChangeState override), so its translation unit emits retail's vftables, the ??_G and the two this-adjusting thunks 0x00558D10 / 0x00558D20, which land as Option S thin rows of it. Three placeholder CClickable spellings the vftable exposed go back as name fixes.
