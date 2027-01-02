// QuadricOptimiserInternals::COptimisedPrimitive::PaintSegment(unsigned long face, long segment, std::list<long>& faces) -- flood-fill one mesh segment: mark the start face with the segment number, then breadth-first through each face's three adjacency slots, marking every existing, still unpainted (-1) neighbour and appending each visited face to the caller's list
// Leaf: ?PaintSegment@COptimisedPrimitive@QuadricOptimiserInternals@@AAEXKJAAV?$list@JV?$allocator@J@std@@@std@@@Z
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AC8170, 295 bytes, thiscall, `ret 0Ch`. Speed TU (no pragma).
// Identity (proven): Ego_r.pdb ?PaintSegment@COptimisedPrimitive@QuadricOptimiserInternals@@AAEXKJAAV?$list@JV?$allocator@J@std@@@std@@@Z
//   (private; unsigned long, long, list<long>&). Its sole caller 0x00AC85A2 is ?PaintSegments@COptimisedPrimitive@QuadricOptimiser
//   Internals@@AAEXXZ (0x00AC8540): for every existing, unpainted face it builds a local std::list<long>, calls
//   PaintSegment(i, SegmentCount, list) and increments SegmentCount (+0x40). The body walks COptimisedFace (Ego_r.pdb, 0x48 bytes:
//   Edges[3] +0x18 as the adjacency slots, Exists +0x3C, Segment +0x44) in Faces (+0x1C, CArray at STLport size 0xC). The catalog
//   label PaintSegments_AddSegmentLink is a propagated guess.
// Callees: malloc 0x00BFEA0E / free 0x00BFEA14 (the STLport list node allocator: header, push_back nodes, pop_front, ~list).
// Shape: the open list is an STLport list<long> local (header allocated by the _List_base ctor, nodes by push_back's
//   _M_create_node with the placement-new null test). Retail reads Faces' data pointer BEFORE the local list is constructed and
//   stores the start face's segment after it: a `COptimisedFace* faceData = &Faces[0];` local taken first gives exactly that
//   (a `Faces[face]` store before the list stores before malloc; after it reloads through this; a reference to Faces[face] taken
//   first computes the full address early: probes 1-3). Inside the loop `COptimisedFace& currentFace = Faces[current]` is taken
//   after faces.push_back (one edge pointer per pass, counter in the dead `face` argument slot); the neighbour tests re-index
//   Faces (push_back may run between).
// Layout: engine/COptimisedPrimitive.h is the flattened Ego_r layout (containers as byte arrays, Parameters split), so the class
//   is restated with its real member types (CArray<T> over the STLport vector); COptimisedFace has no engine header.
//   STLport 4.6 text (stl/_list.h, _list.c, _vector.h) reduced to what the body uses.
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_VECTOR
#include "stlport/fable_containers.h"

namespace std { 
#pragma optimize("s", on)
template<> inline _List_base<long, allocator<long> >::~_List_base() { clear(); _M_node.deallocate(_M_node._M_data, 1); }
#pragma optimize("", on)

}
template <class T> class CArray : public std::vector<T> { };

#include "engine/C3DVector.h"
class CChunkedFileChunk;
#include "engine/CCountedPointer.h"
namespace QuadricOptimiserInternals {
class CUniqueVertex;
class COptimisedVertex;
class COptimisedEdge;
class CVertexPairContraction;
class COptimisedFace {                                   // Ego_r.pdb, 0x48 bytes
public:
    unsigned long VertexIndices[3];                      // +0x00
    unsigned long UniqueVertexIndices[3];                // +0x0C
    long Edges[3];                                       // +0x18
    C3DVector UTangent;                                  // +0x24
    C3DVector VTangent;                                  // +0x30
    bool Exists;                                         // +0x3C
    unsigned long OutputIndex;                           // +0x40
    long Segment;                                        // +0x44
};
class COptimisedPrimitive {
public:
    long MaterialIndex;                                  // +0x00
    CArray<CUniqueVertex> UniqueVertices;                // +0x04
    CArray<COptimisedVertex> Vertices;                   // +0x10
    CArray<COptimisedFace> Faces;                        // +0x1C
    CArray<COptimisedEdge> Edges;                        // +0x28
    unsigned char VertexPairContractions[0xc];           // +0x34 multimap<float, CCountedPointer<CVertexPairContraction> >
    long SegmentCount;                                   // +0x40
    CArray<float> SegmentSizes;                          // +0x44
    CArray<CCountedPointer<CChunkedFileChunk> > SubChunksToKeep;   // +0x50
private:
    void PaintSegment(unsigned long start_index, long colour, std::list<long>& output_faces);
    void PaintSegments();
};

void COptimisedPrimitive::PaintSegments()
{
    long no_faces = Faces.size();
    SegmentCount = 0;
    if (false) {} else for (long c_face = 0; c_face < no_faces; ++c_face) {
        COptimisedFace& start_face = Faces[c_face];
        if (start_face.Exists && start_face.Segment == -1) {
            std::list<long> output_faces;
            PaintSegment(c_face, SegmentCount, output_faces);
            SegmentCount++;
        }
    }
}

void COptimisedPrimitive::PaintSegment(unsigned long start_index, long colour, std::list<long>& output_faces)
{
    COptimisedFace& start_face = Faces[start_index];
    std::list<long> input_faces;
    start_face.Segment = colour;
    input_faces.push_back(start_index);
    while (!input_faces.empty()) {
        long face_index = input_faces.front();
        input_faces.pop_front();
        output_faces.push_back(face_index);
        COptimisedFace& face = Faces[face_index];
        for (long c_edge = 0; c_edge < 3; ++c_edge) {
            long edge = face.Edges[c_edge];
            if (edge != -1 && Faces[edge].Exists && Faces[edge].Segment == -1) {
                Faces[edge].Segment = colour;
                input_faces.push_back(edge);
            }
        }
    }
}
}

// Inline-budget: optimize("s", on) at the end of the unit -- the list<long> members written after the last function are size code in Fable.exe
#ifdef _MSC_VER
#pragma optimize("s", on)
#endif
