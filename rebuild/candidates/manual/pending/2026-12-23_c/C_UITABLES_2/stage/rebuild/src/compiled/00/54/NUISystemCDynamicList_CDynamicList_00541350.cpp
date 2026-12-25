// NUISystem::CDynamicList::~CDynamicList() -- store the class's three vtables, free the ScrollingChildren vector storage, then run ~CChangingStateComponent
// Leaf: ??1CDynamicList@NUISystem@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00541350, 50 bytes, thiscall, tail `jmp ~CChangingStateComponent`; no caller (the
//   scalar deleting destructor inlines it; an unreferenced COMDAT the linker kept).
// Identity (proven): (1) it stores the three NUISystem::CDynamicList vtables 0x01246E44 (+0x00), 0x01246E20 (+0x04), 0x01246E18
//   (+0x18) (rtti-vtables.tsv), and CDynamicList's scalar deleting destructor 0x00541870 (slot 0 of 0x01246E44; the +4 / +0x18
//   thunks 0x00541850 / 0x00541860 adjust into it) inlines exactly this body before its flag test; (2) Ego_r.pdb spells
//   ??1CDynamicList@NUISystem@@UAE@XZ (donor 0x005BA8C0) inside the CDynamicList block (SetSelectionIndex, Update, ??1,
//   RemoveChild, DeleteChild, GetDataFromDef, ctor), and retail keeps that block here (SetSelectionIndex 0x00540F50 ..
//   DeleteChild 0x00541230, this row, GetDataFromDef 0x00541390, ctor 0x005415F0); its only non-trivial member is
//   ScrollingChildren (vector<CComponent*>, Ego_r +0x1A4, retail +0x174 as the landed Initialise 0x00540DF0 / ??_G pin it). The
//   catalog label "CParticleEffect::~CParticleEffect" is propagated.
// Callees: free 0x00BFEA14 (~_Vector_base's deallocate), NUISystem::CChangingStateComponent::~CChangingStateComponent 0x0052CCF0.
// Shape: a user-declared empty virtual destructor (it stores all three vtables; an implicit one would store none), the
//   ScrollingChildren STLport vector of pointers frees its block under the null test, then the base destructor.
// Layout: NUISystem::CComponent (CUIInterface, CObserver +4, CActionParam +0x18; retail 0x134 bytes) / CChangingStateComponent
//   (retail 0x15C) as the landed ~CChangingStateComponent 0x0052CCF0; CDynamicList members from Ego_r.pdb 0x30 lower.
// TU: the destructor stands beside the constructor 0x005415F0 in one translation unit: the class's deleting destructor expands it, so each unit that writes the
//   class's tables needs its body, and the body may be defined once only. That unit is included below; this row has no code of its own (an Option S thin row).
#include "../src/compiled/00/54/NUISystemCDynamicList_CDynamicList_005415f0.cpp"
