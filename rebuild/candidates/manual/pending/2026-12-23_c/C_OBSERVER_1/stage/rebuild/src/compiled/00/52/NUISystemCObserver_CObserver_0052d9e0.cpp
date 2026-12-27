// NUISystem::CObserver::CObserver() -- empty event set, observation not prevented
// Leaf: ??0CObserver@NUISystem@@QAE@XZ
// Retail: Fable.exe @ 0x0052D9E0, 59 bytes, `ret`; callers 0x005334B0, 0x00533730, 0x005953E7; Ego_r.pdb
// ??0CObserver@NUISystem@@QAE@XZ. The vtable stored (0x01246020) has RTTI .?AVCObserver@NUISystem@@ (no bases).
// Catalog label CFrontEndManager::Initialize is wrong.
// Body: vptr; STLport set<EEvent> EventsToObserve: _Rb_tree_base header = 0, then header = malloc(0x14) (0x00BFEA0E),
// node count 0, _M_empty_initialize (colour red, root 0, leftmost = rightmost = header); PreventObservation = false.
// Layout: retail STLport set is 12 bytes (header +4, count +8, compare +0xc), so PreventObservation is at +0x10.
// Class table 0x01246020, 8 slots: the deleting destructor 0x0052E2F0 (this file emits it too), _purecall for ProcessEvent, 0x0052D900 IsObservingEvent,
//   0x0052DA20 ObserveEvent, 0x0052D940 IgnoreEvent, 0x0052D9A0 IgnoreAllEvents, 0x0052D7B0 ObserveAllEvents, 0x0041C580 SetPreventObserving.
// Opt: /O2 (16-aligned entry; the size TU leaves the set constructor out of line).
#include "fable_compiler.h"
#define FABLE_RETAIL_STLP_MAP
#include "stlport/fable_map.h"
void __cdecl operator delete(void* block);         // 0x00BFE9BC
namespace NUISystem { enum EEvent; }
template <> std::set<NUISystem::EEvent>::~set();       // 0x0052E1E0
#define FABLE_RETAIL_COBSERVER_DESTRUCTOR
#include "engine/NUISystem_CComponent.h"
NUISystem::CObserver::CObserver()
    : PreventObservation(false)
{
}
