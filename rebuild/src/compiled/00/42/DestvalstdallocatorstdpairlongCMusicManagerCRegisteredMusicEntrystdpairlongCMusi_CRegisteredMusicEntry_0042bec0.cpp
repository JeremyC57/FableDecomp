// NUISystem::CObservable::~CObservable() -- the implicit destructor: destroys ConcurrentExclusiveObservers (+0xC), then Observers (+0x4)
// Leaf: ??1CObservable@NUISystem@@QAE@XZ
// Pick-any: this TU also carries an unused copy of ??1?$list@PAVCObserver@NUISystem@@V?$allocator@PAVCObserver@NUISystem@@@std@@@std@@QAE@XZ
// Pick-any: (5 bytes, a jump to ~_List_base 0x0042AC25), byte for byte that of the landed row 0x0041E3F6.
// Retail: Fable.exe (TLC, VC7.1) @ 0x0042BEC0, no vtable store (an implicit destructor), the second call is a tail jump.
// Name: Ego_r.pdb and FableWin.pdb ??1CObservable@NUISystem@@QAE@XZ; the landed ~CManager 0x0041E641 jumps here for its base CObservable. The members
//   are the two observer lists of engine/NUISystem_CObservable.h. Was a row-local Pair::Destroy over Part::Release_0042ac25.
// Implicit form: both PDBs flag ~CObservable as compiler-generated, and the retail body stores no vftable of the class.
// Callee: std::_List_base<NUISystem::CObserver*>::~_List_base() 0x0042AC25 (twice).
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE
#include "stlport/fable_containers.h"
#include "engine/NUISystem_CObservable.h"
// ~_List_base has its home in the unit of 0x0042AC25: declared here, so that both members call it.
extern template std::_List_base<NUISystem::CObserver*, std::allocator<NUISystem::CObserver*> >::~_List_base();

namespace {
// Fidelity: scaffolding, not retail. It makes the compiler emit the implicit destructor as a COMDAT. Internal to this TU
// (hashed name), never called.
void EmitObservableDestructor(NUISystem::CObservable* p)
{
    p->NUISystem::CObservable::~CObservable();
}
}
