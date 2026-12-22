// CRegionConnectionNode::SetAsConnectedToRegion(long region, bool connected) -- add the region to (or remove it from) this node's connection list
// Leaf: ?SetAsConnectedToRegion@CRegionConnectionNode@@QAEXJ_N@Z
// Naming wave 26 (family vlong): std::vector takes STLport's allocator<_Tp> parameter and its grow-insert 0x00440990 is the protected
//   ?_M_insert_overflow@?$vector@JV?$allocator@J@std@@@std@@IAEXPAJABJABU__true_type@2@I_N@Z (size_type unsigned int; the own
//   row's spelling, c689 queue). Was the public vector<long> member without the allocator.
// Retail: Fable.exe (TLC, VC7.1) @ 0x008285D0, 195 bytes (+13 int3), thiscall `ret 8`.
// Identity: Ego_r.pdb name set ?SetAsConnectedToRegion@CRegionConnectionNode@@QAEXJ_N@Z; the caller 0x008286A0 is
//   CRegionConnectionGraph::SetRegionsAsConnected (QAEXJJ_N). The catalog label "StdVector_RemoveIf" is descriptive.
// Layout: Ego_r.pdb CRegionConnectionNode (28 bytes): RegionID +0, Connections (STLport vector<long>, 12 bytes) +4,
//   MostRecentSearchID +0x10, FirstNodeInSearch +0x14.
// Callees: STLport find(first, last, const long&, const random_access_iterator_tag&) @ 0x0050E540 (__fastcall),
//   vector<long>::_M_insert_overflow @ 0x00440990, memmove @ 0x00BFEAE6 (the inline erase's __copy_trivial).
// Shape: `if (connected) { if (find(...) == end()) push_back(region); } else erase(remove(begin(), end(), region), end());`
//   -- STLport remove (find, then the inline remove_copy loop) and the range erase (__copy_trivial memmove, finish
//   stored). Both finds share the tag/value pushes; the tag is homed on the `connected` argument slot. Same-TU noinline
//   stand-ins for the find and the overflow insert as the landed CTCHeroReceiveItems::SetItemAsPickedUp 0x007CB850.
// B_SH_FIND_LONG (2026-12-22): the row-local STLport model and its stub of _M_insert_overflow are gone; std::find, std::remove and std::vector<long> are the shared ones. Bytes unchanged.
#define FABLE_RETAIL_STLP_REMOVE
#define FABLE_RETAIL_STLP_VECTOR_LONG_PUSHBACK_OWNER_PASS26
#define FABLE_RETAIL_STLP_FIND_RANDOM_DISPATCH
#define FABLE_RETAIL_STLP_FIND_NOINLINE_BODY
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#include "stlport/fable_containers.h"
#include "stlport/fable_algorithm.h"

class CRegionConnectionNode {
public:
    long               RegionID;                            // +0x00
    std::vector<long> Connections;                         // +0x04
    long               MostRecentSearchID;                  // +0x10
    long               FirstNodeInSearch;                   // +0x14
    void SetAsConnectedToRegion(long region, bool connected);
};

void CRegionConnectionNode::SetAsConnectedToRegion(long region, bool connected)
{
    if (connected) {
        if (std::find(Connections.begin(), Connections.end(), region) == Connections.end())
            Connections.push_back(region);
    } else
        Connections.erase(std::remove(Connections.begin(), Connections.end(), region), Connections.end());
}