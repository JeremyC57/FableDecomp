// Leaf: ?GetRegion@CNavNavigableLeafNode@@UBEPBVCNavRegion@@XZ
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CNAVNAVIGABLELEAFNODE_REGION
#define FABLE_RETAIL_CNAVNAVIGABLELEAFNODE
#define FABLE_RETAIL_CANAVQUADTREENODE
#define FABLE_RETAIL_CANAVQUADTREENODE_LOADSLOTS
#define FABLE_RETAIL_C2DVECTOR
#include "engine/CNavNavigableLeafNode.h"

// Fidelity: scaffolding, not retail. Reference only the inline getter.
namespace {
template<class Leaf> struct RegionAccess {
    static const CNavRegion* Get(const Leaf& node) { return node.CNavNavigableLeafNode::GetRegion(); }
};
template struct RegionAccess<CNavNavigableLeafNode>;
}
