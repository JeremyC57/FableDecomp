// CNavigatorQueueManager::IsNavigatorAllowedToCalculateRoute(const CNavigatorBase& navigator) const -- true when the navigator is one of the first two entries of the Navigators queue
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A15420, length 45 bytes.
// Leaf: ?IsNavigatorAllowedToCalculateRoute@CNavigatorQueueManager@@QBE_NABVCNavigatorBase@@@Z
// (Ego_r.pdb / FableWin.pdb, public const: the engine/CNavigatorQueueManager.h declaration. NF551 moved the body off the row-local
// queue model onto the header class: Navigators, the STLport list<pair<long, const CNavigatorBase*> > (one word, the node's pair at
// +0x08 / +0x0c); the navigator by reference, compared by address.)
// Shape: the index in edx checked against 2 at the loop head (aligned with a `nop`), the navigator in esi, `ret 4`.
#include "rebuild_abi.h"                       // FABLE_STATIC_ASSERT (the header asserts sizeof 4)
#define FABLE_RETAIL_STLP_LIST                        // list::erase body (the remove_if body below needs it)
#define FABLE_RETAIL_STLP_LIST_REMOVE_IF_NOINLINE     // the header's inline RemoveNavigatorFromQueue names list::remove_if (body visible, unused here)
#include "engine/CNavigatorQueueManager.h"

bool CNavigatorQueueManager::IsNavigatorAllowedToCalculateRoute(const CNavigatorBase& navigator) const
{
    long index = 0;
    for (std::list<std::pair<long, const CNavigatorBase*> >::const_iterator it = Navigators.begin(); it != Navigators.end(); ++it, ++index) {
        if (index >= 2)
            break;
        if ((*it).second == &navigator)
            return true;
    }
    return false;
}
