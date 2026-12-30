// CNavQuadTree::ClearNodes() -- empty the connector map, then for every navigation layer delete its quad-tree nodes (except the shared blocked node) and release the layer's node array storage
// Leaf: ?ClearNodes@CNavQuadTree@@AAEXXZ
// NF64 (round 7, q10673): access-only self fix: ClearNodes is private in Ego_r.pdb (and engine/CNavQuadTree.h CLEARNODES), as its only
//   landed caller 0x00A7A7F0 binds it; the row's pre-existing local CNavQuadTree model now declares it under `private:`.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A792E0, 238 bytes (+ int3 padding). __fastcall, `ret`.
// Callees: the connector map's clear 0x00A83FD0 (CVectorMap<long, CCountedPointer<CNavConnectorNode> >; manifest label
//   "Vector_DestroyAndClear_ParticleEmitter" is a propagated guess), each node's virtual deleting dtor (slot 0, `push 1`),
//   memmove 0x00BFEAE6 (the SGI erase of the empty tail), free 0x00BFEA14.
// Layout: Ego_r.pdb CNavQuadTree with STLport 12-byte vectors: NavigationLayers +0x1c (40-byte CNavQuadTree::CNavigationLayer:
//   CArray<CANavQuadTreeNode*> Nodes +0, LineLists +0xc, SwitchableLineLists +0x18), ..., Regions +0x74 (4-byte list),
//   ConnectorNodes +0x78. The shared blocked node is the static at 0x013D2D2C (never deleted; a dozen nav routines compare to it).
// Shape: indexed walk over the layers (size re-read each step, the byte offset strength-reduced into a frame slot); the node walk
//   caches end(); the array release is `if (capacity()) { clear(); free the block and null all three pointers }` with clear()
//   the landed CShaderDataBank::CloseShaders 0x00A62050 erase(begin(), end()).
#define FABLE_RETAIL_CNAVQUADTREE
#define FABLE_RETAIL_CNAVQUADTREE_CLEARNODES
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE
#define FABLE_RETAIL_CVECTORMAP_DEALLOCATEMEMORY
#define FABLE_RETAIL_CNAVBLOCKEDQUADTREENODE
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_SWAP
#include "engine/CNavQuadTree.h"
#include "engine/CNavBlockedQuadTreeNode.h"

void CNavQuadTree::ClearNodes()
{
    ConnectorNodes.DeallocateMemory();
    for (unsigned long i = 0; i < NavigationLayers.size(); ++i) {
        CNavigationLayer& layer = NavigationLayers[i];
        CArray<CANavQuadTreeNode*>::iterator end = layer.Nodes.end();
        for (CArray<CANavQuadTreeNode*>::iterator it = layer.Nodes.begin(); it != end; ++it) {
            CANavQuadTreeNode* node = *it;
            if (node && node != GetBlockedNode())
                delete node;
        }
        if (layer.Nodes.capacity() > 0) {
            layer.Nodes.clear();
            CArray<CANavQuadTreeNode*> empty;
            layer.Nodes.swap(empty);
        }
    }
}
