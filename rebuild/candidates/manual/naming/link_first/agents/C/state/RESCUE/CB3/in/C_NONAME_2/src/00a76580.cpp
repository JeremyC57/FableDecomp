// CNavQuadTreeNode::CNavQuadTreeNode(const C2DVector&, unsigned char, unsigned char, CAFile&) -- load four child pointers and initialise a navigation node
// Retail: Fable.exe @ 0x00A76580, 177 bytes. The base file reads are virtual slot 3.
// Shape: the polymorphic CANavQuadTreeNode base is constructed first, then the derived vtable and four zero children
// are installed. Each CAFile::Read call fills one child pointer through its local output slot.
// Model: engine/CNavQuadTreeNode.h with existing switches; the class tables 0x0129CBBC of the base class and 0x0129DCD4 are right in every slot.
// Leaf: ??0CNavQuadTreeNode@@QAE@ABVC2DVector@@EEAAVCAFile@@@Z
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_CAFILE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CANAVQUADTREENODE
#define FABLE_RETAIL_CANAVQUADTREENODE_GENERATOR_CTOR   // the base constructor stands in the class
#define FABLE_RETAIL_CANAVQUADTREENODE_LOADSLOTS        // table slots 16 to 22
#define FABLE_RETAIL_NAVQUADTREE_BUILD_PASS30           // pure functions of the base class, the functions that the class overrides
#define FABLE_RETAIL_CNAVQUADTREENODE
#define FABLE_RETAIL_CNAVQUADTREENODE_GETLEAF_PASS26
#define FABLE_RETAIL_CNAVQUADTREENODE_RTTI_DECLS
#include "engine/CAFile.h"
#include "engine/CNavQuadTreeNode.h"

CNavQuadTreeNode::CNavQuadTreeNode(const C2DVector& position, unsigned char quadTreeLevel, unsigned char navLayer, CAFile& file)
    : CANavQuadTreeNode(position, quadTreeLevel, navLayer), TLNode(0), TRNode(0), BLNode(0), BRNode(0)
{
    CANavQuadTreeNode* child0;
    CANavQuadTreeNode* child1;
    CANavQuadTreeNode* child2;
    CANavQuadTreeNode* child3;
    LeafNode = false;
    file.Read(&child0, 4, false); TLNode = child0;
    file.Read(&child1, 4, false); TRNode = child1;
    file.Read(&child2, 4, false); BLNode = child2;
    file.Read(&child3, 4, false); BRNode = child3;
}
