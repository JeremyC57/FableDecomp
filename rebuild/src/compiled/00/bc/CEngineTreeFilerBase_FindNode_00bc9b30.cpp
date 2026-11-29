// 00bc9b30 CEngineTreeFilerBase::FindNode
// Flags: default
// Leaf: ?FindNode@CEngineTreeFilerBase@@AAEPAUCNodeHeader@1@PAU21@PAK@Z
#define FABLE_RETAIL_CENGINETREEFILER_NODEHEADER_STRUCT
#define FABLE_RETAIL_CENGINETREEFILER_INLINES
#define FABLE_RETAIL_CENGINETREEFILER_FINDNODE_DECLONLY
#include "engine/CEngineTreeFiler.h"

CEngineTreeFilerBase::CNodeHeader* CEngineTreeFilerBase::FindNode(CNodeHeader* node, unsigned long* key)
{
    if (node->IsLeaf)
        return node;
    unsigned long lookup = (key[node->KeyOffset] >> node->KeyBitStart) & ((1UL << node->KeyBitCount) - 1);
    CNodeHeader** table = reinterpret_cast<CNodeHeader**>(node + 1);
    if (table[lookup])
        return FindNode(table[lookup], key);
    return 0;
}