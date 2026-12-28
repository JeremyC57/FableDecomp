// NUISystem::CHoverable::IgnoreEvent(EEvent) -- take an event out of the observed set; without the hover event the component is no longer hovered
// Leaf: ?IgnoreEvent@CHoverable@NUISystem@@UAEXW4EEvent@2@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0055BD50, 137 bytes, thiscall on the CObserver part (+4), `ret 4`.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Callees: std::__find 0x0052DEC0, _Rb_global<bool>::_Rebalance_for_erase 0x0042A34E, free 0x00BFEA14, OnUnhovered (slot 144) and RemoveFromHoveredList (slot 133).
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
#include "engine/NUISystem_CClickable.h"

// FableWin.pdb and Ego_d.pdb: ?SetWasHovered@CHoverable@NUISystem@@IAEX_N@Z; its body is read from the debug build.
inline void NUISystem::CHoverable::SetWasHovered(bool was_hovered)
{
    WasHovered = was_hovered;
    RemoveFromHoveredList();
    if (was_hovered)
        GAlreadyHovered.push_back(this);
}

void NUISystem::CHoverable::IgnoreEvent(EEvent event)
{
    std::set<EEvent>::iterator it = std::find(EventsToObserve.begin(), EventsToObserve.end(), event);
    if (it != EventsToObserve.end()) {
        EventsToObserve.erase(it);
        if (event == UI_EVENT_MOUSE_MOVEMENT && WasHovered) {
            OnUnhovered();
            SetWasHovered(false);
        }
    }
}
