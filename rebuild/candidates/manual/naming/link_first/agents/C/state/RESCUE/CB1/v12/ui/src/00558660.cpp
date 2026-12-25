// NUISystem::CKeyRedefiner::~CKeyRedefiner() -- clears the selected-redefiner global, destroys the alias list, then the CClickable base
// Leaf: ??1CKeyRedefiner@NUISystem@@UAE@XZ
// 
// Retail 0x00558660, 60 bytes (catalog label "CScrollingViewport::~CScrollingViewport" was wrong: the vtables it
// stores are CKeyRedefiner's 0x0124ADBC / +4 0x0124AD98 / +0x18 0x0124AD90). Body: if g_pSelectedKeyRedefiner
// (0x013B8AC8) is this, clear it; the compiler then destroys the member `std::list<EGameAction> Actions` (+0x19C,
// ??1?$_List_base@W4EGameAction@@...@std@@QAE@XZ 0x00558AA0) and tail-jumps to ~CClickable 0x0055B760.
// Shape: three vtable stores, compare-and-clear of the global, member list dtor, base dtor jump.
// Header: engine/NUISystem_CKeyRedefiner.h (new; PDB members PActionText +0x194, PKeyText +0x198, Actions +0x19C,
// SubType +0x1A0, Definition +0x1A4; retail size 0x1C0).
// TU: the destructor stands beside the constructor 0x00558540 in one translation unit: the class's deleting destructor expands it, so each unit that writes the
//   class's tables needs its body, and the body may be defined once only. That unit is included below; this row has no code of its own (an Option S thin row).
#include "../src/compiled/00/55/NUISystemCKeyRedefiner_CKeyRedefiner_00558540.cpp"
