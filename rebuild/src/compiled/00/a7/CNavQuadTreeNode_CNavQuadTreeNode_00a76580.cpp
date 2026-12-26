// CNavQuadTreeNode::CNavQuadTreeNode(const C2DVector&, unsigned char, unsigned char, CAFile&) -- load four child pointers and initialise a navigation node
// Leaf: ??0CNavQuadTreeNode@@QAE@ABVC2DVector@@EEAAVCAFile@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A76580.
// The file reads are the virtual slot 3 of CAFile, `Read`; each call fills one child pointer through its local.
// Thin row: the constructors of the node classes stand in one file, where each of them expands the constructor of the base class 0x00A76370.
#include "../src/compiled/00/a7/CANavQuadTreeNode_CANavQuadTreeNode_00a76370.cpp"
