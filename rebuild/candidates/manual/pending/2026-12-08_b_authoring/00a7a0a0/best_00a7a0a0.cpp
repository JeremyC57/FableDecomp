// CNavQuadTree::SetUpRegions(long mapIndex) -- flood the navigation graph into regions: region 1 first, then one region per region seed whose node starts a region (MakeRegion over the growing node list), then regions grown from navigable nodes that border switchable ones, each region appended to Regions with the next internal index; last, every node left in region zero is deleted and replaced by the shared BlockedNode
// Grade: DIFFER(1222v1222) -- 4 real hunks: the three region-id ops (retail `or eax,1` 0x00A7A0CD, `or eax,esi` 0x00A7A1D6, `or edi,eax` 0x00A7A35B; ours xor from the landed same-TU ctor text) and the part-2 Regions.back() load at 0x00A7A2DF (ours `mov ecx,[ebp+74h]` before the list-sentinel store, retail `mov eax,[ebp+74h]` after it). BLOCKED: see BLOCKED.md
// Leaf: ?SetUpRegions@CNavQuadTree@@AAEXJ@Z
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A7A0A0, 1222 bytes, thiscall `ret 4`.
// Identity: Ego_r.pdb ?SetUpRegions@CNavQuadTree@@AAEXJ@Z (donor 0x00BC0880, 1488 B, between InitialiseLines and ClearNodes);
//   the one caller is CNavQuadTree::Initialise 0x00A7A8D0 (0x00A7AED7, the last step after the action points). The body reads
//   RegionSeeds +0x68 (12-byte CNavigationPosition), appends CNavRegion(mapIndex, n) to Regions +0x74 and calls the node virtuals
//   MakeRegion / AddNavigableNodeNeighbouringSwitchableNodeToRegion / RemoveRegionZero (slots 12 / 13 / 14, Ego_r order), then
//   swaps region-zero nodes for ?BlockedNode@CNavQuadTree@@2VCNavBlockedQuadTreeNode@@A (0x013D2D2C). Label correction: the
//   manifest's `_global::CNavQuadTree_InitializeWithEvents` is propagated.
// Callees: malloc 0x00BFEA0E / free 0x00BFEA14 (STLport list nodes), CNavRegion copy ctor 0x00A83110 (implicit), list<
//   CCountedPointer<CNavRegionConnection> >::clear 0x00A80A20 (_List_base::clear, the temporary's destructor),
//   _M_insert_dispatch 0x00A80E90 (the list copy inside the expanded copy ctor), CNavQuadTree::GetNodeAt 0x00A770B0.
// Open: retail ORs the packed id (`or eax,1` / `and eax,0FFFFh ; or eax,esi`) where the out-of-line ctor 0x00A78680 XORs;
//   the `|` body here reproduces the expansions (the xor body gives `xor eax,1`). The copy-ctor split (call, call, expand) is
//   per-site; every statement shape tried (s3..s9 in LOG.tsv) expands sites 2 and 3.
#define FABLE_RETAIL_ASSERT_DEAD_ARM
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CANAVQUADTREENODE
#define FABLE_RETAIL_CNAVBLOCKEDQUADTREENODE
#define FABLE_RETAIL_CNAVQUADTREE
#define FABLE_RETAIL_CNAVQUADTREE_GETBLOCKEDNODE
#include "engine/CNavQuadTree.h"
#include "engine/CNavBlockedQuadTreeNode.h"
#include "fable_assert.h"

CNavRegion::CNavRegion(long mapIndex, long internalIndex)
    : MostRecentSearchID(0)
{
    RegionID = (mapIndex << 16) ^ (internalIndex & 0xFFFF);
}

void CNavQuadTree::SetUpRegions(long map_index)
{
    FABLE_RETAIL_ASSERT(Regions.empty());
    long region = 1;
    Regions.push_back(CNavRegion(map_index, region));
    if (false) {} else for (std::vector<CNavigationPosition>::const_iterator pos_it = RegionSeeds.begin(); pos_it != RegionSeeds.end(); ++pos_it) {
        const CNavigationPosition& nav_pos = *pos_it;
        CANavQuadTreeNode* node = const_cast<CANavQuadTreeNode*>(GetNodeAt(nav_pos.Position, nav_pos.Layer));
        if (node) {
            std::list<CANavQuadTreeNode*> nodes_for_region;
            if (node->MakeRegion(&Regions.back(), nodes_for_region)) {
                if (false) {} else for (std::list<CANavQuadTreeNode*>::iterator r_it = nodes_for_region.begin(); r_it != nodes_for_region.end(); ++r_it)
                    (*r_it)->MakeRegion(&Regions.back(), nodes_for_region);
                ++region;
                Regions.push_back(CNavRegion(map_index, region));
            }
        }
    }
    if (false) {} else for (long layer = 0; layer < NavigationLayers.size(); ++layer) {
        if (false) {} else for (long current_node = 0; current_node < NavigationLayers[layer].Nodes.size(); ++current_node) {
            CANavQuadTreeNode* pnode = NavigationLayers[layer].Nodes[current_node];
            std::list<CANavQuadTreeNode*> nodes_for_region;
            while (pnode->AddNavigableNodeNeighbouringSwitchableNodeToRegion(&Regions.back(), nodes_for_region)) {
                if (false) {} else for (std::list<CANavQuadTreeNode*>::iterator r_it = nodes_for_region.begin(); r_it != nodes_for_region.end(); ++r_it)
                    (*r_it)->MakeRegion(&Regions.back(), nodes_for_region);
                ++region;
                Regions.push_back(CNavRegion(map_index, region));
                nodes_for_region.clear();
            }
        }
    }
    if (false) {} else for (long layer = 0; layer < NavigationLayers.size(); ++layer) {
        if (false) {} else for (long current_node = 0; current_node < NavigationLayers[layer].Nodes.size(); ++current_node) {
            CANavQuadTreeNode* pnode = NavigationLayers[layer].Nodes[current_node];
            if (pnode->RemoveRegionZero() && pnode != GetBlockedNode()) {
                delete pnode;
                pnode = 0;
                NavigationLayers[layer].Nodes[current_node] = GetBlockedNode();
            }
        }
    }
}
