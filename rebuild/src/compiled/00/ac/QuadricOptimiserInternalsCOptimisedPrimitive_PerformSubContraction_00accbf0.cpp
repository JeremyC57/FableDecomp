// QuadricOptimiserInternals::COptimisedPrimitive::PerformSubContraction(const CSubContraction&, const CVertexPairContraction&) -- merge vertex Index2 into vertex Index1: remap and cull vertex2's faces, take the union face list, move vertex2's pair contractions onto vertex1, blend position / texture / normal / error / groups, recost, kill vertex2
// Leaf: ?PerformSubContraction@COptimisedPrimitive@QuadricOptimiserInternals@@AAEXABVCSubContraction@2@ABVCVertexPairContraction@2@@Z
// Flags: /Gr (the same-TU Initialise 0x00ACA830 flag; this leaf grades RELOCATION_MATCH with stock flags too)
// Retail: Fable.exe (TLC, VC7.1) @ 0x00ACCBF0, 1264 bytes, thiscall `ret 8`, lib_3d_quadric_optimiser_internals.cpp.
// Source forms: FableWin.pdb 0x034C9C80 (statement order, callees, `for` loops behind the VC6 for-scope idiom) and its local records
//   (index1 / index2, vertex1 / vertex2, affected_faces = vertex2.FaceList, face_itr and itr at function scope, f / face, facelist,
//   face_index, next_itr / contr_pair / other_index / other_vertex / local_contraction / merged_contraction, weight1 / weight2).
//   The three loops are spelt `if (false) {} else for (...)` (FableWin's `xor ecx,ecx ; je ; jmp` before each loop, GOTCHAS
//   hand3c): byte-required here (plain `for`: 349 masked differences).
// Headers: the same-TU opt-ins of the landed COptimisedPrimitive::Initialise 0x00ACA830 (/Gr) and DetectFoldOver 0x00ACD0E0 (CArray At,
//   C3DVector Normalise as FableWin's GFSqr sum, IsNonZero as FableWin 0x01B4F100's Y, X, Z sum), and the overlay opt-in
//   FABLE_RETAIL_QUADRIC_PERFORMSUBCONTRACTION (typed PairContractions, the declarations retail calls; CContractionReference keeps
//   its implicit copy assignment (FableWin.pdb TPI: CContractionReference::operator= `public compiler-generated`), which retail calls
//   out of line at 0x00ACCE49 = 0x00AD1FC0: c2 sees it does not keep the address
//   of contr_pair, so the pair's words stay in registers across the RefCount / Exists stores).
//   The STLport _tree.c hinted insert_unique and _M_insert bodies are visible (FABLE_RETAIL_STLP_TREE_INSERT_UNIQUE_HINT_BODY,
//   FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY) so the emitted map<unsigned long, CContractionReference>::operator[] copy is retail's
//   0x00AD64C0 (the value_type temporary is only read: `dec [esi] ; jne` release, no reloads).
//   FABLE_RETAIL_STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27 / _DECREMENT_SIZE_BODY (header scaffolding, as in 9 / 15 landed rows) make
//   the emitted _Rb_global<bool>::_M_increment / _M_decrement pick-any copies equal their /Os owners 0x004292C0 / 0x004294E2.
// Fidelity: same-TU strong definitions of 0x00AC6E80 (CQuadric::operator+=) and 0x00AC6F50 (COptimisedFace::RemapIndex) (retail
//   TU-mates, GOTCHAS nf96a): retail calls IsDegenerate straight after RemapIndex with ecx left from it (0x00ACCCAB / 0x00ACCCB0) and
//   operator*= straight after operator+= (0x00ACD06A / 0x00ACD07B); VC7.1 knows a callee leaves ecx alone only from an already-compiled
//   same-TU definition (declaration only: `mov ecx,esi` / `lea ebp` + `mov ecx,ebp` reloads). Measured minimal set: without the +=
//   copy 8 masked differences, without the RemapIndex copy 4; a copy of operator*= (0x00AC6EF0) changes nothing and is left out.
// Debt (R3, EXTRA_RULES 2026-11-27 step 3; coordinator 2026-12-08): the two same-TU bodies below are strong second definitions of the
//   landed rows 0x00AC6E80 / 0x00AC6F50 (LNK2005 once object mode links them). Without them the row is DIFFER(1268v1264) (v/g1.cpp), so
//   they stay; fold them into one Option S unit with those rows once they move onto the shared Quadric headers.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CARRAY_AT
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27
#define FABLE_RETAIL_STLP_RB_GLOBAL_DECREMENT_SIZE_BODY
#define FABLE_RETAIL_STLP_TREE_INSERT_UNIQUE_HINT_BODY
#define FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY
#define FABLE_RETAIL_STLP_SET
#define FABLE_RETAIL_STLP_TREE_ERASE
#define FABLE_RETAIL_STLP_TREE_POSTINC
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_NORMALISE_SQUARE_HELPER
#define FABLE_RETAIL_C3DVECTOR_ISNONZERO_ORIGINAL_YXZ
#define FABLE_RETAIL_QUADRIC_CUNIQUEVERTEX
#define FABLE_RETAIL_QUADRIC_COPTIMISEDVERTEX_GROUPS
#define FABLE_RETAIL_QUADRIC_COPTIMISEDFACE
#define FABLE_RETAIL_QUADRIC_CVERTEXPAIRCONTRACTION
#define FABLE_RETAIL_CQUADRIC_MEMBERS
#define FABLE_RETAIL_QUADRIC_COPTIMISEDPRIMITIVE
#define FABLE_RETAIL_QUADRIC_PERFORMSUBCONTRACTION
#include <new>
#include "stlport/fable_map.h"
#include "engine/CArray.h"
#include "engine/CCountedPointer.h"
#include "engine/C3DVector.h"
#include "engine/QuadricOptimiserTypes.h"
#include "engine/COptimisedPrimitive.h"

namespace QuadricOptimiserInternals {

// Fidelity: same-TU strong definition of 0x00AC6E80 (retail TU-mate)
void CQuadric::operator+=(const CQuadric& other)
{
    AA += other.AA;
    AB += other.AB;
    AC += other.AC;
    AD += other.AD;
    BB += other.BB;
    BC += other.BC;
    BD += other.BD;
    CC += other.CC;
    CD += other.CD;
    DD += other.DD;
    Weight += other.Weight;
}


// Fidelity: same-TU strong definition of 0x00AC6F50 (retail TU-mate)
void COptimisedFace::RemapIndex(unsigned long from, unsigned long to)
{
    if (VertexIndices[0] == from) VertexIndices[0] = to;
    if (VertexIndices[1] == from) VertexIndices[1] = to;
    if (VertexIndices[2] == from) VertexIndices[2] = to;
}

void COptimisedPrimitive::PerformSubContraction(const CSubContraction& sub_contraction, const CVertexPairContraction& contraction)
{
    unsigned long index1 = sub_contraction.Index1;
    unsigned long index2 = sub_contraction.Index2;
    if (index1 == index2)
        return;
    COptimisedVertex& vertex1 = Vertices.At(index1);
    COptimisedVertex& vertex2 = Vertices.At(index2);
    if (!(vertex1.Exists && vertex2.Exists))
        return;
    if (!(vertex1.HasPairContraction(index2) && vertex2.HasPairContraction(index1)))
        return;
    const CIndexList& affected_faces = vertex2.FaceList;
    std::set<unsigned long>::iterator face_itr;
    if (false) {} else for (face_itr = affected_faces.Begin(); face_itr != affected_faces.End(); ++face_itr) {
        unsigned long f = *face_itr;
        COptimisedFace& face = Faces.At(f);
        if (face.Exists) {
            face.RemapIndex(index2, index1);
            if (face.IsDegenerate())
                face.Exists = false;
        }
    }
    CIndexList facelist = vertex1.FaceList.GetUnion(vertex2.FaceList);
    vertex1.FaceList.Clear();
    if (false) {} else for (face_itr = facelist.Begin(); face_itr != facelist.End(); ++face_itr) {
        unsigned long face_index = *face_itr;
        if (Faces.At(face_index).Exists)
            vertex1.FaceList.AddIndex(face_index);
    }
    vertex1.RemovePairContraction(index2);
    vertex2.RemovePairContraction(index1);
    std::map<unsigned long, CContractionReference>::iterator itr;
    if (false) {} else for (itr = vertex2.PairContractions.begin(); itr != vertex2.PairContractions.end(); ) {
        std::map<unsigned long, CContractionReference>::iterator next_itr = itr;
        ++next_itr;
        std::pair<const unsigned long, CContractionReference> contr_pair = *itr;
        unsigned long other_index = contr_pair.first;
        COptimisedVertex& other_vertex = Vertices.At(other_index);
        CContractionReference& local_contraction = contr_pair.second;
        CContractionReference& merged_contraction = vertex1.PairContractions[other_index];
        if (merged_contraction.Contraction.IsNull()) {
            local_contraction.Contraction->RemapIndex(index2, index1);
            merged_contraction = local_contraction;
        }
        else if (local_contraction.Contraction->Exists) {
            local_contraction.Contraction->Exists = false;
            VertexPairContractions.erase(local_contraction.Contraction->ListIterator);
        }
        other_vertex.UpdatePairContractions(other_index, *this);
        itr = next_itr;
    }
    float weight1 = 1.0f - contraction.Weight2;
    float weight2 = contraction.Weight2;
    vertex1.Position = contraction.ResultingPosition;
    vertex1.TextureCoord = vertex1.TextureCoord * weight1 + vertex2.TextureCoord * weight2;
    vertex1.Normal = vertex1.Normal * weight1 + vertex2.Normal * weight2;
    if (vertex1.Normal.IsNonZero())
        vertex1.Normal.Normalise();
    vertex1.PositionError += vertex2.PositionError;
    vertex1.PositionError *= 0.5;
    vertex1.InterpolateGroups(vertex2, contraction.Weight2);
    if (contraction.Unsplit)
        ComputeVertexCost(vertex1);
    else
        vertex1.Cost = (vertex1.Cost > vertex2.Cost) ? vertex1.Cost : vertex2.Cost;
    vertex2.Kill();
}

}