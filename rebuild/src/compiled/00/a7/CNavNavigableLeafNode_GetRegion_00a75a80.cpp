//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00a75a80 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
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
