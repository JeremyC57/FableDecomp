// NUISystem::CMouseCursor::`scalar deleting destructor'(unsigned int flags) -- the three vtables of this class, the cursor removed from the front-end manager's observers (GetInstance @ 0x0041E5F2, slot 5 with the CObserver sub-object at +4), the manager's cursor pointer (+0xb8) cleared, CSprite::~CSprite (0x0041AB40), then free for flag bit 0
// Leaf: ??_GCMouseCursor@NUISystem@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0055C8D0, length 84 bytes.
// Shape: `this` in esi, the observer sub-object in edi, `ret 4`.
// TU: VC7.1 emits the deleting destructor beside the class's tables, in a TU whose code stores them. The constructor 0x0055C650 ??0CMouseCursor@NUISystem@@QAE@J@Z
//   stores them, so this function comes from that translation unit, included below with no code of its own (an Option S thin row).
#include "../src/compiled/00/55/NUISystemCMouseCursor_CMouseCursor_0055c650.cpp"
