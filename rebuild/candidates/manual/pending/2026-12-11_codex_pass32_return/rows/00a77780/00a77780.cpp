// Leaf: ?IsConnectedToRegion@CNavRegion@@QBE_NABV1@@Z
// FableWin 0327EC30 and Ego_r 00BBDB50, lib_nav_quad_tree.obj.
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CNAVREGION_CONNECTIONS
#define FABLE_RETAIL_CNAVREGION_ISCONNECTED
#define FABLE_RETAIL_NAV_REGION_SEARCH_PASS32
#include "engine/CNavRegionConnection.h"

bool CNavRegion::IsConnectedToRegion(const CNavRegion& region) const
{
    if (region.GetRegionID() == GetRegionID())
        return true;
    ++CurrentSearchID;
    MostRecentSearchID = CurrentSearchID;
    std::list<const CNavRegion*> regions_connected_to;
    regions_connected_to.push_back(this);
    while (!regions_connected_to.empty()) {
        const CNavRegion* pcurrent_region = regions_connected_to.front();
        for (std::list<CCountedPointer<CNavRegionConnection> >::const_iterator it = pcurrent_region->Connections.begin();
             it != pcurrent_region->Connections.end(); ++it) {
            const CCountedPointer<CNavRegionConnection>& pconnection = *it;
            const CNavRegion& connected_node = pconnection->GetRegionConnectedTo(*pcurrent_region);
            if (&connected_node == &region)
                return true;
            if (connected_node.MostRecentSearchID != CurrentSearchID) {
                connected_node.MostRecentSearchID = CurrentSearchID;
                regions_connected_to.push_back(&connected_node);
            }
        }
        regions_connected_to.pop_front();
    }
    return false;
}
