// NUISystem::CSpellContainerList::`scalar deleting destructor'(unsigned int flags) -- ~CSpellContainerList, then operator delete when bit 0 of flags is set; returns this
// Leaf: ??_GCSpellContainerList@NUISystem@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005455F0, 30 bytes, thiscall, `ret 4`; slot 0 of the primary vftable 0x012475C4 and the target of the
//   two adjustor thunks 0x005455D0 / 0x005455E0 just before it.
// Identity: RTTI .?AVCSpellContainerList@NUISystem@@ of the vftable plus FableWin.pdb / Ego_d ??_ECSpellContainerList@NUISystem@@UAEPAXI@Z
//   (VC7.1's ??_E is the weak alias of ??_G in a TU with no array new). Was ?ScalarDeletingDestructor@CSpellContainerList@@QAEPAXI@Z.
// Callees: NUISystem::CSpellContainerList::~CSpellContainerList() 0x00544C10, operator delete 0x00BFE9BC.
// TU (Option S thin row, NF422 ctor-owned units): VC7.1 emits the ??_G as a pick-any COMDAT beside the vtable, only in a TU whose code stores
//   the vptr: the constructor CSpellContainerList(long) 0x00544B70, included below with no code of its own.
#include "../src/compiled/00/54/NUISystemCSpellContainerList_CSpellContainerList_00544b70.cpp"
