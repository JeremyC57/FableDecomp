// QuadricOptimiserInternals::COptimisedPrimitive::PaintSegments() -- split the faces into connected segments: every existing face not yet in a segment seeds a new segment number and is flood-filled from a fresh work list
// Leaf: ?PaintSegments@COptimisedPrimitive@QuadricOptimiserInternals@@AAEXXZ
// Identity (2026-11-10, with the Codex _List_base<long> name fix): Ego_r.pdb ?PaintSegments@COptimisedPrimitive@QuadricOptimiserInternals@@AAEXXZ
//   (private) and ?PaintSegment@..@@AAEXKJAAV?$list@JV?$allocator@J@std@@@std@@@Z: the work list is a list<long>, whose destructor's
//   out-of-line part is ~_List_base<long, allocator<long> > 0x0042AB73.
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AC8540, length 133 bytes (padded to 144).
// Callees: malloc @ 0x00BFEA0E (the work list's head node), COptimisedPrimitive::PaintSegment(unsigned long face, long segment,
//          list<long>& work) @ 0x00AC8170 (private), _List_base<long, allocator<long> >::~_List_base @ 0x0042AB73 (clears the
//          nodes and frees the head; manifest "CActiveFile::OnReadFinished" was propagated).
// Layout: retail COptimisedPrimitive: Faces (12-byte vector of 0x48-byte COptimisedFace) +0x1c, SegmentCount +0x40
// (PDB +0x54 with 16-byte CArrays and multimap). COptimisedFace: Exists +0x3c, Segment +0x44.
// Shape: the face count is hoisted into a signed local before the loop (`jl`); the work list is a block-scoped STLport
// list (one frame word: the malloc'd self-linked head) built by an inline constructor and destroyed out of line.
// Inline-budget: inline_depth(0) -- the end of the work list's block; Fable.exe calls ~_List_base<long> 0x0042AB73 there, but expands the constructor (0x00AC8540's malloc and
//   the self link). Without it this unit expands clear and the deallocation (197 bytes).
// Copies: std::list is stlport/fable_containers.h and PaintSegment 0x00AC8170 has its real body (from its own row): VC7.1 must see which registers and words it leaves alone, only
//   declared the row differs. The size mode below the last function gives the list<long> members the size copies of Fable.exe (0x0042AB73).
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_VECTOR
#include "stlport/fable_containers.h"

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
    void PaintSegment(unsigned long face, long segment, std::list<long>& faces);
    void PaintSegments();
};

void COptimisedPrimitive::PaintSegment(unsigned long face, long segment, std::list<long>& faces)
{
    COptimisedFace* faceData = &Faces[0];
    std::list<long> open;
    faceData[face].Segment = segment;
    open.push_back(face);
    while (!open.empty()) {
        long current = open.front();
        open.pop_front();
        faces.push_back(current);
        COptimisedFace& currentFace = Faces[current];
        for (long i = 0; i < 3; ++i) {
            long adjacent = currentFace.Edges[i];
            if (adjacent != -1 && Faces[adjacent].Exists && Faces[adjacent].Segment == -1) {
                Faces[adjacent].Segment = segment;
                open.push_back(adjacent);
            }
        }
    }
}

void COptimisedPrimitive::PaintSegments()
{
    long faceCount = Faces.size();
    SegmentCount = 0;
    for (long i = 0; i < faceCount; ++i)
    {
        COptimisedFace& face = Faces[i];
        if (face.Exists && face.Segment == -1)
        {
            std::list<long> work;
            PaintSegment(i, SegmentCount, work);
            SegmentCount++;
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
        }
#ifdef _MSC_VER
#pragma inline_depth()
#endif
    }
}
}

#ifdef _MSC_VER
#pragma optimize("s", on)
#endif
