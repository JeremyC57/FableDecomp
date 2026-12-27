// CNavNavigableLeafNode::~CNavNavigableLeafNode() -- unlink this node from every neighbour's neighbour list (find it, swap it with the last entry, shrink by one), then free the neighbour storage and run the base destructors
// Leaf: ??1CNavNavigableLeafNode@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A76A80, 260 bytes (+ int3 padding), plain `ret`.
// Callees: the neighbour's virtual slot 1 (+4, its neighbour list), the `__fastcall` STLport find(first, last, const T&,
//   const random_access_iterator_tag&) 0x00A7D050, CSmallVector<const CANavQuadTreeNode*, 8>::resize(unsigned long,
//   const T&) 0x00A7DB10, operator delete[] 0x00BFEB1C, ~CBaseClassNonCopyable 0x0099A300.
// Vtables: 0x0129DDA4 CNavNavigableLeafNode, 0x0129CBBC CANavQuadTreeNode (inline base dtor).
// Layout: engine/CNavNavigableLeafNode.h (Ego_r.pdb): Neighbours +0x14 (data pointer, signed byte count +0x18).
// Shape: same-TU stand-ins for find / resize let VC7.1 hoist the loop-invariant temporaries as retail's build did; the find key (`this` as a const node pointer) and resize's zero fill are loop-invariant temporaries stored once
//   before the loop; every list access goes through the virtual getter; the CSmallVector dtor is inline.
void __cdecl operator delete[](void* p);           // 0x00BFEB1C
void* __cdecl operator new[](unsigned int size);   // 0x00BFEB22
#define FABLE_RETAIL_STLP_FIND_NOINLINE_BODY
#define FABLE_RETAIL_STLP_FIND_RANDOM_DISPATCH
#define FABLE_RETAIL_CSMALLVECTOR_RESIZE
#define FABLE_RETAIL_CSMALLVECTOR_DTOR_BODY
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_C2DBOXF
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CANAVQUADTREENODE
#define FABLE_RETAIL_CANAVQUADTREENODE_ORIGINAL_ACCESS
#define FABLE_RETAIL_CANAVQUADTREENODE_LOADSLOTS
#define FABLE_RETAIL_NAVQUADTREE_BUILD_PASS30
#define FABLE_RETAIL_CNAVNAVIGABLELEAFNODE
#define FABLE_RETAIL_NAV_BUILD_LEAF_VTABLE_PASS30
#define FABLE_RETAIL_CNAVNAVIGABLELEAFNODE_REGION
#define FABLE_RETAIL_NAV_LEAF_DTOR_PASS33
#include "stlport/fable_containers.h"
#include "stlport/fable_algorithm.h"
#include "engine/CNavNavigableLeafNode.h"

// Same file: CSmallVector::resize 0x00A7DB10 with the body of its own row; the compiler uses what it knows of it.
template <class T> inline const T& Min(const T& a, const T& b) { return a < b ? a : b; }
#pragma auto_inline(off)
template <class T, int N> void CSmallVector<T, N>::resize(long n, const T& fill)
{
    if (n > 0)
    {
        T* next = new T[n];
        for (int i = 0; i < Min(n, size()); ++i)
            next[i] = Start[i];
        int extra = n - Size;
        if (extra <= 0x7fffffff)
        {
            if (extra > 0)
                for (int j = 0; j < n - Size; ++j)
                    next[Size + j] = fill;
            Clear();
            Start = next;
            Size = n;
        }
    }
    else
        Clear();
}
#pragma auto_inline(on)
template <class T> inline void swap(T& a, T& b) { T tmp = a; a = b; b = tmp; }

CNavNavigableLeafNode::~CNavNavigableLeafNode()
{
    for (const CANavQuadTreeNode** it = Neighbours.begin(); it != Neighbours.end(); ++it) {
        CANavQuadTreeNode* neighbour = (CANavQuadTreeNode*)*it;
        const CANavQuadTreeNode** self = std::__find(neighbour->GetNeighbours()->begin(), neighbour->GetNeighbours()->end(), this, std::random_access_iterator_tag());
        if (self - neighbour->GetNeighbours()->begin() < neighbour->GetNeighbours()->size() - 1)
            swap(*self, (*neighbour->GetNeighbours())[neighbour->GetNeighbours()->size() - 1]);
        CSmallVector<const CANavQuadTreeNode*, 8>* list = neighbour->GetNeighbours();
        list->resize(list->size() - 1);
    }
}
