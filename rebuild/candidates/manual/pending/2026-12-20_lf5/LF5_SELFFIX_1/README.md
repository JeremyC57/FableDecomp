# LF5_SELFFIX_1: CComponent::AddChildDynamically and CCriticalSectionLock::Release stop defining their neighbours' names

LF3 link-first hand kit (group 1, collisions). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/LF5_SELFFIX_1.tsv`, `logs/edits.patch`). Built at 7ef8310e8b. Gated at 7ef8310e8b: `KIT_LF5_SELFFIX_1_GATES_PASS` (`logs/land_check.log`).

**Rows (2).** 0x00533CC0 `?AddChildDynamically@CComponent@NUISystem@@UAEXAAV?$CCountedPointer@VCComponent@NUISystem@@@@@Z` (was `?_M_insert_overflow@?$CCountedVector@VCComponent@NUISystem@@@@QAEXPAV?$CCountedPointer@VCComponent@NUISystem@@@@ABV2@ABU__false_type@@K_N@Z`), 0x00A62960 `?Release@CCriticalSectionLock@@QAEXXZ` (was `??1CCriticalSectionLock@@QAE@XZ`).

**Headers.** None changed. 0x00533CC0 moves from a local vtable view onto engine/NUISystem_CComponent.h (MEMBERS) with stlport FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY; 0x00A62960 uses engine/CCriticalSectionLock.h (FABLE_RETAIL_CRITICAL_SECTION_LOCK_METHODS_PASS32 declares Release) and engine/Win32Types.h.

**Rows.** 0x00533CC0 `Children.push_back(child); child->SetParent(this); child->Initialise();` (RELOCATION_MATCH): its push_back reference moves from the made-up `?_M_insert_overflow@?$CCountedVector@VCComponent@NUISystem@@...` (unresolved, a_split) to the STLport vector member landed at 0x005359D0; with FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY the member is only declared, so the row calls 0x005359D0 as retail does and emits no copy of it (its other pick-any copies, the CCountedPointer copy constructor and push_back, read EQ to their retail owners). 0x00A62960 `if (Locked) { LeaveCriticalSection(&CriticalSection); Locked = false; }` (RELOCATION_MATCH).
**Tracker.** 0x00A62960 moves split_pdb_multi -> split_fixable (MOVES_ADD): the one alias left is the made-up `?Unlock@CCriticalSectionLock_Retail@@QAEXXZ` referenced by 0x009D5B60 (a local view, not in this kit).
**Callers.** 0x0052CAB0 / 0x00556A40 already call ?AddChildDynamically@... at 0x00533CC0, and 0x009C31E0 / 0x009C4230 / 0x009C5170 / 0x009C5690 / 0x009D6490 already call ?Release@CCriticalSectionLock@@QAEXXZ at 0x00A62960; nothing defined either spelling before.
**Ownership.** link_first ownership; only codex and in-flight addresses are refused. LF5 (merged LF1 / LF3 collision queue).

**Link items cleared (2).** group-1 collisions: 0x00533CC0 stops defining ?AddChild@CComponent@NUISystem@@...@Z (also defined by its rightful owner 0x00533B50) and 0x00A62960 stops defining ??1CCriticalSectionLock@@QAE@XZ (also defined by the real destructor 0x00A629A0); each defines the PDB spelling its landed callers already reference (group-3 unresolved cleared as a side effect: 2 + 5 call sites, plus the made-up _M_insert_overflow reference).

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (2).** 00533cc0 split_pdb_multi -> agree_pdb; 00a62960 split_pdb_multi -> split_fixable.

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: CComponent::AddChildDynamically and CCriticalSectionLock::Release stop defining their neighbours' names, 2 rows, 2 tracker moves (LF3 kit LF5_SELFFIX_1)`
- Body: `CComponent::AddChildDynamically 0x00533CC0 and CCriticalSectionLock::Release 0x00A62960 take their PDB names, which their callers already use, and stop colliding with AddChild 0x00533B50 and the destructor 0x00A629A0. Built at 7ef8310e8b: 2 tracker moves expected (EXPECTED_MOVES.tsv).`
