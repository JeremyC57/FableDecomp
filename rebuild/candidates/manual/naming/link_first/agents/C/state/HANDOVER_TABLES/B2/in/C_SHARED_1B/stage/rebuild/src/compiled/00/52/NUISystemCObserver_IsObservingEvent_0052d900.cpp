// NUISystem::CObserver::IsObservingEvent(EEvent) -- false while observation is prevented, else whether the event is in the observed set
// Leaf: ?IsObservingEvent@CObserver@NUISystem@@UAE_NW4EEvent@2@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0052D900, 57 bytes, thiscall, `ret 4`.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Callee: std::__find over the iterator of the set 0x0052DEC0; std::find is expanded.
// Pick-any: ?_M_increment@?$_Rb_global@_N@std@@SAPAU_Rb_tree_node_base@2@PAU32@@Z: every step is expanded here; the unused copy is compiled for speed, its home
//   0x004292C0 for size. The landed 0x005331A0 has the same copy (PK_DEBT.tsv).
#define FABLE_RETAIL_STLP_SET
#define FABLE_RETAIL_UI_SET_ERASE_POSITION_PASS30
#define FABLE_RETAIL_STLP_TREE_ERASE
#define FABLE_RETAIL_STLP_TREE_ERASE_BODY
#define FABLE_RETAIL_COBSERVER_DESTRUCTOR
#define FABLE_RETAIL_STLP_FIND_INPUT_NOINLINE_FORWARDER
#define FABLE_RETAIL_STLP_FIND_INPUT_FORWARDER_EXPANDED
#include "stlport/fable_map.h"
#include "stlport/fable_algorithm.h"
#include "engine/NUISystem_CComponent.h"

bool NUISystem::CObserver::IsObservingEvent(EEvent event)
{
    if (PreventObservation)
        return false;
    return std::find(EventsToObserve.begin(), EventsToObserve.end(), event) != EventsToObserve.end();
}
