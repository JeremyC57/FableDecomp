// QuadricOptimiserInternals::COptimisedPrimitive::~COptimisedPrimitive() -- destroy the primitive's containers in reverse member order
// Leaf: ??1COptimisedPrimitive@QuadricOptimiserInternals@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AD84D0, 243 bytes (+ int3 padding), plain `ret`.
// Identity: NOT CWound::Kill (propagated label). Its only caller is the scalar deleting destructor 0x00AD8770 (no
//   vtable store: COptimisedPrimitive is not polymorphic), and the members it destroys line up with Ego_r.pdb
//   QuadricOptimiserInternals::COptimisedPrimitive once the PDB's 16-byte CArrays are retail's 12-byte STLport vectors:
//   MaterialIndex +0x00, UniqueVertices +0x04 (CUniqueVertex 0x1C, dtor 0x00AD4A70 -- landed as "CTwoLongSets"),
//   Vertices +0x10 (COptimisedVertex 0xB8, dtor 0x00AD7400, landed), Faces +0x1C, Edges +0x28,
//   VertexPairContractions +0x34 (multimap<float, CCountedPointer<CVertexPairContraction>>, 12 bytes),
//   SegmentCount +0x40, SegmentSizes +0x44, SubChunksToKeep +0x50 (CArray<CCountedPointer< ::CChunkedFileChunk>>),
//   Parameters +0x5C (trivially destroyed).
// Callees: std::__destroy_aux(first, last, tag&) 0x00AA9140 (`__fastcall`, counted-pointer release; the empty tag is the
//   `push ecx` frame slot, `lea eax,[esp+7]`), the multimap's recursive node erase 0x00AD3FB0 (thiscall on the tree),
//   ~COptimisedVertex 0x00AD7400, ~CUniqueVertex 0x00AD4A70, CRT free 0x00BFEA14 (every vector/header release).
// Shape: vectors of trivially destroyed elements only free their storage; vectors of class elements run an inline
//   `_Destroy(first, last)` loop (by-value range, `last` loaded first) before the free; the tree destructor is the
//   STLport clear() (erase(root), leftmost = header, root = 0, rightmost = header, count = 0) then free(header).
// Layout: local model (no engine/ header for the quadric optimiser); element bodies are opaque.
extern "C" void free(void* block);                              // 0x00BFEA14

class CChunkedFileChunk;
#include "engine/CCountedPointer.h"
namespace QuadricOptimiserInternals { class CVertexPairContraction; }
namespace std { template <class A, class B> struct pair; }
namespace std { template <class T> struct less; }
namespace std { template <class T> class allocator; }
namespace std { template <class T> struct _Rb_tree_node; }
namespace std { template <class K, class V, class S, class C = less<K>, class A = allocator<V> > class _Rb_tree; }
namespace std { template <class T> struct _Select1st; }
namespace std {
struct __false_type { __false_type() { } };
template <class _ForwardIterator>
void __fastcall __destroy_aux(_ForwardIterator __first, _ForwardIterator __last, const __false_type&);   // 0x00AA9140 (std::__destroy_aux<CCountedPointer< ::CChunkedFileChunk>*>)
}

namespace QuadricOptimiserInternals {

class CUniqueVertex { public:
    unsigned char _body[0x1c];
    ~CUniqueVertex();                                           // 0x00AD4A70
};
class COptimisedVertex { public:
    unsigned char _body[0xb8];
    ~COptimisedVertex();                                        // 0x00AD7400
};
class COptimisedFace { public: unsigned char _body[0x48]; };
class COptimisedEdge { public: long Vertex[2]; long Face[2]; };

struct SNonscalarPtrIteratorTag { SNonscalarPtrIteratorTag() { } };

template<class T> inline void _Destroy(T* first, T* last)
{
    for (; first != last; ++first)
        first->~T();
}

template<class T> struct CPlainArray {                          // retail CArray of trivially destroyed T
    T* _M_start; T* _M_finish; T* _M_end_of_storage;
    ~CPlainArray() { if (_M_start != 0) free(_M_start); }
};
template<class T> struct CObjectArray {                         // retail CArray of T with a destructor
    T* _M_start; T* _M_finish; T* _M_end_of_storage;
    ~CObjectArray() { _Destroy(_M_start, _M_finish); if (_M_start != 0) free(_M_start); }
};
struct CCountedArray {                                          // retail CArray<CCountedPointer<..>>
    CCountedPointer< ::CChunkedFileChunk>* _M_start; CCountedPointer< ::CChunkedFileChunk>* _M_finish; CCountedPointer< ::CChunkedFileChunk>* _M_end_of_storage;
    ~CCountedArray()
    {
        std::__destroy_aux(_M_start, _M_finish, std::__false_type());
        if (_M_start != 0) free(_M_start);
    }
};

}
namespace std {
// Scaffolding: explicit specialisation; the members are the ones of the shared container.
template <>
struct _Rb_tree_node<std::pair<float const, CCountedPointer<QuadricOptimiserInternals::CVertexPairContraction> > > { long _M_color; _Rb_tree_node* _M_parent; _Rb_tree_node* _M_left; _Rb_tree_node* _M_right; };
}
namespace std {
// Scaffolding: explicit specialisation; the members are the ones of the shared container.
template <>
class _Rb_tree<float, std::pair<float const, CCountedPointer<QuadricOptimiserInternals::CVertexPairContraction> >, std::_Select1st<std::pair<float const, CCountedPointer<QuadricOptimiserInternals::CVertexPairContraction> > > > {
public:                                   // STLport _Rb_tree: header, count, empty compare
    std::_Rb_tree_node<std::pair<float const, CCountedPointer<QuadricOptimiserInternals::CVertexPairContraction> > >* _M_header;
    unsigned long _M_node_count;
    long _M_key_compare;private: void _M_erase(std::_Rb_tree_node<std::pair<float const, CCountedPointer<QuadricOptimiserInternals::CVertexPairContraction> > >*); public:                                // 0x00AD3FB0
    void clear()
    {
        if (_M_node_count != 0) {
            _M_erase(_M_header->_M_parent);
            _M_header->_M_left = _M_header;
            _M_header->_M_parent = 0;
            _M_header->_M_right = _M_header;
            _M_node_count = 0;
        }
    }
    ~_Rb_tree() { clear(); if (_M_header != 0) free(_M_header); }
};
}
namespace QuadricOptimiserInternals {

class COptimisationParameters { public: unsigned char _body[0x28]; };

class COptimisedPrimitive { public:
    long MaterialIndex;                                         // +0x00
    CObjectArray<CUniqueVertex> UniqueVertices;                 // +0x04
    CObjectArray<COptimisedVertex> Vertices;                    // +0x10
    CPlainArray<COptimisedFace> Faces;                          // +0x1c
    CPlainArray<COptimisedEdge> Edges;                          // +0x28
    std::_Rb_tree<float, std::pair<float const, CCountedPointer<QuadricOptimiserInternals::CVertexPairContraction> >, std::_Select1st<std::pair<float const, CCountedPointer<QuadricOptimiserInternals::CVertexPairContraction> > > > VertexPairContractions;                // +0x34
    long SegmentCount;                                          // +0x40
    CPlainArray<float> SegmentSizes;                            // +0x44
    CCountedArray SubChunksToKeep;                              // +0x50
    COptimisationParameters Parameters;                         // +0x5c
    ~COptimisedPrimitive();
};

COptimisedPrimitive::~COptimisedPrimitive()
{
}

}
