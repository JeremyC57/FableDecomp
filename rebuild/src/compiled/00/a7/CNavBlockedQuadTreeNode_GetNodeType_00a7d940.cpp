// Leaf: ?GetNodeType@CNavBlockedQuadTreeNode@@UBE?AW4ENavQuadTreeNodeType@@XZ
#define FABLE_RETAIL_CNAVBLOCKEDQUADTREENODE_SELFROWS_AP_NBQ_1
#define FABLE_RETAIL_CNAVBLOCKEDQUADTREENODE
#define FABLE_RETAIL_CNAVBLOCKEDQUADTREENODE_RTTI_DECLS
#include "engine/CNavBlockedQuadTreeNode.h"


enum ENavQuadTreeNodeType CNavBlockedQuadTreeNode::GetNodeType() const
{
    return (ENavQuadTreeNodeType)(2);
}
