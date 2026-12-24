// NUISystem::CZoomingComponent::~CZoomingComponent() -- unregisters the component's observer from the front-end UI manager, then destroys the CChangingStateComponent base
// Leaf: ??1CZoomingComponent@NUISystem@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00546660, 48 bytes; stores the three CZoomingComponent vtables, calls
//   CManager::GetInstance and the manager's slot 5 with the CObserver subobject, then tail-jumps to the base destructor.
// Identity: the first stored vtable 0x01247DC4 is NUISystem::CZoomingComponent's (RTTI; its slot 0 is the scalar deleting
//   destructor 0x00546C20, which inlines this body); no direct caller (the derived/deleting destructors reach it).
// Callees: NUISystem::CManager::GetInstance 0x0041E5F2 (static __fastcall, landed; RTTI vtable 0x01230134 =
//   CManager : CObservable), CObservable slot 5 (+0x14) = ?RemoveObserver@CObservable@NUISystem@@UAEXPAVCObserver@2@@Z
//   (vtable 0x01230134 slot 5 = 0x0055C9C0, landed name), ~CChangingStateComponent 0x0052CCF0.
// Layout: CChangingStateComponent is 0x15C bytes in retail (CComponent 0x134; see 0x0052CCA0); CObserver at +4.
// Shape: the observer subobject is formed once (`lea edi,[esi+4]`) before the vtable stores; the base destructor is a
//   tail `jmp` after the register pops.
#define FABLE_RETAIL_CZOOMINGCOMPONENT_OVERRIDES
#include "engine/NUISystem_CZoomingComponent.h"
#include "engine/NUISystem_CManager.h"
namespace NUISystem {
CZoomingComponent::~CZoomingComponent()
{
    CManager::GetInstance()->RemoveObserver(this);
}
}
