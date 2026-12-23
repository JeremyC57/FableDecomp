// std::list<NUISystem::CActionParam*>::size() const -- STLport distance(begin(), end()): walk the ring from the sentinel's next node back to the sentinel,
// counting the nodes
// Leaf: ?size@?$list@PAVCActionParam@NUISystem@@V?$allocator@PAVCActionParam@NUISystem@@@std@@@std@@QBEIXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0042B636, 16 bytes, thiscall, plain `ret`; no callees; size TU (unaligned entry).
// Identity: FableWin.pdb 0x01B11232 ?size@?$list@PAVCActionParam@NUISystem@@V?$allocator@PAVCActionParam@NUISystem@@@std@@@std@@QBEIXZ; the only retail caller,
//   NUISystem::CManager::Action 0x0041E6D3, calls it 60 times on CAction::UIActionParams (+0x04)
//   (Ego_r.pdb layout of NUISystem::CAction; engine/NUISystem_CAction.h) and binds this symbol. The body is STLport's walk, not
//   Dinkumware's _Mysize read. It was the stand-in List::Count() (manifest label CBasicString<char>::CalcStringLength).
// Model: the shared stlport/fable_containers.h list (STLport 4.6 stl/_list.h; opt-ins FABLE_RETAIL_STLP_LIST + _SIZE_DISTANCE), as the
//   landed 0x0042B707 list<NUISystem::CList*>::size; the explicit instantiation emits the member as its own COMDAT.
#pragma optimize("s",on)
// Pick-any: ?_M_incr@_List_iterator_base@std@@QAEXXZ (home 0x0041C7A0) is emitted here but not referenced; the copy is the one the landed 0x0042B707 emits (PK_DEBT).
// Pick-any: ??9_List_iterator_base@std@@QBE_NABU01@@Z (home 0x0041C7C0) is emitted here but not referenced; the copy is the one the landed 0x0042B707 emits (PK_DEBT).
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_SIZE_DISTANCE
#include "stlport/fable_map.h"
namespace NUISystem { class CActionParam; }

template unsigned int std::list<NUISystem::CActionParam*, std::allocator<NUISystem::CActionParam*> >::size() const;
