// NUISystem::CMouseCursor::~CMouseCursor() -- the three vtables of this class (0x0124C22C at +0, 0x0124C208 at +4, 0x0124C200 at +0x18: the CSprite primary and its two secondary interface bases), the cursor unregistered from the front-end manager (GetInstance @ 0x0041E5F2, virtual slot 5 with the listener base at +4), the manager's cursor word (+0xb8) cleared, then the CSprite destructor (0x0041AB40, a sibling jump)
// Leaf: ??1CMouseCursor@NUISystem@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0055C510, length 63 bytes.
// Callees: CManager::GetInstance @ 0x0041E5F2 (`__fastcall`, no arguments; twice), the manager's virtual slot 5 (+0x14), CSprite::~CSprite @ 0x0041AB40. The secondary base at +4 is 0x14 bytes (vptr + 0x10), the one at +0x18 just a vptr: the landed three-vtable shape (0x0053F120). Vtables from rtti-vtables.tsv. Shape: `this` in esi, the +4 base in edi, `ret` through the jump.
// TU: the destructor stands beside the constructor 0x0055C650 in one translation unit: the class's deleting destructor expands it, so each unit that writes the
//   class's tables needs its body, and the body may be defined once only. That unit is included below; this row has no code of its own (an Option S thin row).
#include "../src/compiled/00/55/NUISystemCMouseCursor_CMouseCursor_0055c650.cpp"
