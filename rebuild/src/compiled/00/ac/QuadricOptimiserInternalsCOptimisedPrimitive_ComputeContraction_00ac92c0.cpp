// QuadricOptimiserInternals::COptimisedPrimitive::ComputeContraction(CVertexPairContraction& contraction) -- compute a vertex-pair contraction's resulting position, interpolation weight and cost
// Leaf: ?ComputeContraction@COptimisedPrimitive@QuadricOptimiserInternals@@AAEXAAVCVertexPairContraction@2@@Z
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AC92C0, 1,045 bytes, thiscall `ret 4`, 0xD4-byte frame, no EH frame.
// Identity: Ego_r.pdb ?ComputeContraction@COptimisedPrimitive@QuadricOptimiserInternals@@AAEXAAVCVertexPairContraction@2@@Z
//   (private); retail reloc binding of the landed caller COptimisedPrimitive::UpdateContractions 0x00AC96E0 (call at
//   0x00AC9715) names this address. Catalog "_global::COptimisedPrimitive_ContractVertexPair" is descriptive.
// Callees: ComputeSelfContraction 0x00AC7EB0 (Unsplit path), CQuadric::Clear 0x00AC6CE0, CQuadric::operator+= 0x00AC6E80,
//   ComputeOptimalVertexPlacement 0x00AC7750 (C3DVector by hidden pointer), set<unsigned long> copy 0x00AD3A10 (the inline
//   CUniqueVertex copy: Exists byte + two CIndexList sets), GetRemainingVertices 0x00AC8840 (CIndexList by value; the
//   temporary's ~set inline: _M_erase 0x004CF810 + free 0x00BFEA14), CVertexPairContraction::ContainsAllVertices 0x00AC7A90,
//   ComputeSubContractionCost 0x00AC82A0, ~CUniqueVertex 0x00AD4A70.
//   Constants 0x0122DEDC 0.0f, 0x0122DED8 1.0f; Weight2's 0.5f is an immediate.
// Layout: the shared engine/QuadricOptimiserTypes.h and engine/COptimisedPrimitive.h (Ego_r.pdb records with retail containers).
// Shape: both vertex indices and both UniqueIndex values are read before the Unsplit test. The declaration order
//   vertex1, unique1, vertex2, unique2 is what gives retail's register split (this in edi, unique1 in ebp, vertex2's
//   offset in ebx); the order vertex1, vertex2, unique1, unique2 swaps them (45 lines). The cost loop's max uses
//   `!(cost > sub_cost)` (retail `test ah,41h / je`; `cost <= sub_cost` emits `jp`).
// Unit: this file is also the source of the thin rows 0x00AC6CE0 (CQuadric::Clear), 0x00AC6D50 (EvaluateError), 0x00AC6E80 (operator+=), 0x00AC6F50
//   (COptimisedFace::RemapIndex), 0x00AC70F0 (GetInverseMatrixPart), 0x00AC7750 (ComputeOptimalVertexPlacement), 0x00AC7FF0 (GetGroupDifference),
//   0x00AC82A0 (ComputeSubContractionCost), 0x00AC8A60 (UpdateCost), 0x00AC96E0 (UpdateContractions), 0x00ACCBF0 (PerformSubContraction) and 0x00ACD960 (Optimise); all thirteen homes are strong. Retail keeps them in this unit: with Clear and operator+=
//   visible VC7.1 keeps vertex1's offset in edx across both calls and hoists the quadric loop's count, and with the cost function only declared it
//   indexes SubContractions again on each pass and keeps the second flag in bl (frame 0xD8). UpdateContractions keeps its counted pointer in
//   registers only with ComputeContraction and UpdateCost visible (252 bytes without, 236 with); UpdateCost its pair with insert_equal visible.
// CArray: the plain indexer of engine/CArray.h (no FABLE_RETAIL_CARRAY); with the one through begin() the first UniqueIndex load swaps base and index.
#define FABLE_RETAIL_STLP_SET_COPY
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CQUADRIC_GETINVERSEMATRIXPART
#define FABLE_RETAIL_CQUADRIC_DETERMINANT_PASS27
#define FABLE_RETAIL_CQUADRIC_OPTIMALPLACEMENT
#define FABLE_RETAIL_C3DVECTOR_MAGNITUDE
#define FABLE_RETAIL_QUADRIC_PERFORMSUBCONTRACTION
#define FABLE_RETAIL_STLP_TREE_ERASE
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_SET
#define FABLE_RETAIL_QUADRIC_COPTIMISEDPRIMITIVE_METHODS
#define FABLE_RETAIL_QUADRIC_COPTIMISEDPRIMITIVE_UPDATECONTRACTIONS
#define FABLE_RETAIL_STLP_TREE_INSERT_EQUAL_BODY
#define FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY
#define FABLE_RETAIL_CARRAY_AT
#define FABLE_RETAIL_STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27
#define FABLE_RETAIL_STLP_RB_GLOBAL_DECREMENT_SIZE_BODY
#define FABLE_RETAIL_STLP_TREE_INSERT_UNIQUE_HINT_BODY
#define FABLE_RETAIL_STLP_TREE_POSTINC
#define FABLE_RETAIL_C3DVECTOR_NORMALISE_SQUARE_HELPER
#define FABLE_RETAIL_C3DVECTOR_ISNONZERO_ORIGINAL_YXZ
#define FABLE_RETAIL_STLP_TREE_CONSTFIND
#define FABLE_RETAIL_QUADRIC_INDEX_LOOKUP_PASS32
#define FABLE_RETAIL_STLP_MULTIMAP_BEGIN_END
#define FABLE_RETAIL_STLP_MULTIMAP_EMPTY
#define FABLE_RETAIL_STLP_SET_EMPTY
#define FABLE_RETAIL_STLP_TREE_ERASE_BODY
#define FABLE_RETAIL_QUADRIC_CVERTEXPAIRCONTRACTION_ISILLEGAL
#define FABLE_RETAIL_QUADRIC_COPTIMISEDPRIMITIVE_DETECTFOLDOVER_SUB
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CQUADRIC_MEMBERS
#define FABLE_RETAIL_QUADRIC_CUNIQUEVERTEX
#define FABLE_RETAIL_QUADRIC_COPTIMISEDVERTEX_GROUPS
#define FABLE_RETAIL_QUADRIC_CVERTEXPAIRCONTRACTION
#define FABLE_RETAIL_QUADRIC_CVERTEXPAIRCONTRACTION_HASVERTEX
#define FABLE_RETAIL_QUADRIC_COPTIMISEDFACE
#define FABLE_RETAIL_QUADRIC_COPTIMISEDPRIMITIVE
#define FABLE_RETAIL_QUADRIC_COPTIMISEDPRIMITIVE_SUBCOST
#define FABLE_RETAIL_QUADRIC_COPTIMISEDPRIMITIVE_OPTIMALPLACEMENT
#define FABLE_RETAIL_QUADRIC_COPTIMISEDPRIMITIVE_INITIALISE
#define FABLE_RETAIL_QUADRIC_COPTIMISEDPRIMITIVE_REMAININGVERTICES
#include <math.h>
#include "fable_compiler.h"
#include "engine/QuadricOptimiserTypes.h"
#include "engine/COptimisedPrimitive.h"
extern const float DELTA_NOTIONAL_ZERO;
namespace QuadricOptimiserInternals {
void CQuadric::Clear()
{
    AA = 0.0; AB = 0.0; AC = 0.0; AD = 0.0; BB = 0.0; BC = 0.0; BD = 0.0; CC = 0.0; CD = 0.0; DD = 0.0; Weight = 0.0;
}

double CQuadric::EvaluateError(const C3DVector& v) const
{
    float x = v.X, y = v.Y, z = v.Z;
    return (z * z) * CC + (y * z * 2.0f) * BC + (y * y) * BB + (x * z * 2.0f) * AC + (x * y * 2.0f) * AB
         + (z * 2.0f) * CD + (y * 2.0f) * BD + (x * 2.0f) * AD + (x * x) * AA + DD;
}

CMatrix3x4 CQuadric::GetInverseMatrixPart() const
{
    CMatrix3x4 matrix;
    double det = GetDeterminant();
    double rec = 1.0 / det;
    matrix.E11 = static_cast<float>((BB * CC - BC * BC) * rec);
    matrix.E21 = static_cast<float>((AC * BC - AB * CC) * rec);
    matrix.E31 = static_cast<float>((AB * BC - AC * BB) * rec);
    matrix.E12 = static_cast<float>((BC * AC - AB * CC) * rec);
    matrix.E22 = static_cast<float>((AA * CC - AC * AC) * rec);
    matrix.E32 = static_cast<float>((AC * AB - AA * BC) * rec);
    matrix.E13 = static_cast<float>((AB * BC - BB * AC) * rec);
    matrix.E23 = static_cast<float>((AB * AC - AA * BC) * rec);
    matrix.E33 = static_cast<float>((AA * BB - AB * AB) * rec);
    return matrix;
}

// Inline-budget: __declspec(noinline) on CQuadric::operator+= -- ComputeContraction 0x00AC92C0 calls it at 0x00AC936B and 0x00AC938C; without the mark both calls are
// expanded and that function has 1,369 bytes for 1,045.
__declspec(noinline) void CQuadric::operator+=(const CQuadric& other)
{
    AA += other.AA; AB += other.AB; AC += other.AC; AD += other.AD;
    BB += other.BB; BC += other.BC; BD += other.BD;
    CC += other.CC; CD += other.CD;
    DD += other.DD;
    Weight += other.Weight;
}

C3DVector COptimisedPrimitive::ComputeOptimalVertexPlacement(const CQuadric& quadric, const C3DVector& position1, const C3DVector& position2)
{
    C3DVector midpoint = (position1 + position2) * 0.5f;
    float distance = (position2 - position1).GetMagnitude();
    if (quadric.GetDeterminant() > DELTA_NOTIONAL_ZERO) {
        CMatrix3x4 inverse = quadric.GetInverseMatrixPart();
        C3DVector vect_part = -quadric.GetVectorPart();
        C3DVector optimal;
        optimal.X = vect_part.X * inverse.E11 + (vect_part.Y * inverse.E21 + vect_part.Z * inverse.E31);
        optimal.Y = vect_part.X * inverse.E12 + (vect_part.Y * inverse.E22 + vect_part.Z * inverse.E32);
        optimal.Z = vect_part.X * inverse.E13 + (vect_part.Y * inverse.E23 + vect_part.Z * inverse.E33);
        float error_optimal = (float)quadric.EvaluateError(optimal);
        float error_midpoint = (float)quadric.EvaluateError(midpoint);
        if (error_optimal < error_midpoint) {
            if ((optimal - midpoint).GetMagnitude() < distance * 2.0f)
                return optimal;
        }
    }
    return midpoint;
}

float COptimisedVertex::GetGroupDifference(const COptimisedVertex& other) const
{
    float difference = 0.0f;
    std::map<unsigned long, float>::const_iterator i;
    for (i = Groups.begin(); i != Groups.end(); ++i) {
        float weight = i->second;
        unsigned long group = i->first;
        std::map<unsigned long, float>::const_iterator found = other.Groups.find(group);
        if (found != other.Groups.end())
            weight = (float)fabs(i->second - weight);      // retail subtracts the weight from itself here
        difference += weight;
    }
    for (i = other.Groups.begin(); i != other.Groups.end(); ++i) {
        float weight = i->second;
        unsigned long group = i->first;
        std::map<unsigned long, float>::const_iterator found = Groups.find(group);
        if (found == Groups.end())
            difference += weight;
    }
    return (float)pow((double)difference, 1.0);
}

float COptimisedPrimitive::ComputeSubContractionCost(const CSubContraction& sub_contraction, const C3DVector& position)
{
    CQuadric quadric;
    float cost;
    const COptimisedVertex& vertex1 = Vertices[sub_contraction.Index1];
    const COptimisedVertex& vertex2 = Vertices[sub_contraction.Index2];
    quadric = vertex1.PositionError;
    quadric += vertex2.PositionError;
    cost = (float)(quadric.EvaluateError(position) * 0.5);
    cost = vertex1.GetGroupDifference(vertex2) * Parameters.GroupWeight + cost;
    cost += (vertex1.Cost > vertex2.Cost) ? vertex1.Cost : vertex2.Cost;
    if (vertex1.Normal.Dot(vertex2.Normal) < 0.0f)
        cost += Parameters.HighPenalty;
    return cost;
}

void COptimisedPrimitive::ComputeContraction(CVertexPairContraction& contraction)
{
    unsigned long vertex1 = contraction.SubContractions[0].Index1;
    unsigned long unique1 = Vertices[vertex1].UniqueIndex;
    unsigned long vertex2 = contraction.SubContractions[0].Index2;
    unsigned long unique2 = Vertices[vertex2].UniqueIndex;
    if (contraction.Unsplit) {
        ComputeSelfContraction(contraction);
        return;
    }
    CQuadric quadric;
    quadric.Clear();
    for (unsigned long i = 0; i < contraction.SubContractions.size(); ++i) {
        quadric += Vertices[contraction.SubContractions[i].Index1].PositionError;
        quadric += Vertices[contraction.SubContractions[i].Index2].PositionError;
    }
    C3DVector position1 = Vertices[vertex1].Position;
    C3DVector position2 = Vertices[vertex2].Position;
    C3DVector position = ComputeOptimalVertexPlacement(quadric, position1, position2);
    CUniqueVertex unique_vertex1 = UniqueVertices[unique1];
    CUniqueVertex unique_vertex2 = UniqueVertices[unique2];
    bool fixed1 = false;
    if (!contraction.ContainsAllVertices(GetRemainingVertices(unique_vertex1.VertexIndices))) {
        fixed1 = true;
        position = position1;
    }
    bool fixed2 = false;
    if (!contraction.ContainsAllVertices(GetRemainingVertices(unique_vertex2.VertexIndices))) {
        fixed2 = true;
        position = position2;
    }
    contraction.ResultingPosition = position;
    float distance1 = (position - position1).GetMagnitude();
    float distance2 = (position - position2).GetMagnitude();
    float total = distance1 + distance2;
    if (total > 0.0f)
        contraction.Weight2 = distance1 / total;
    else
        contraction.Weight2 = 0.5f;
    float cost = 0.0f;
    for (unsigned long j = 0; j < contraction.SubContractions.size(); ++j) {
        float sub_cost = ComputeSubContractionCost(contraction.SubContractions[j], position);
        if (!(cost > sub_cost))
            cost = sub_cost;
    }
    if (fixed1) {
        if (fixed2)
            cost += Parameters.HighPenalty;
    }
    else if (fixed2) {
        contraction.Weight2 = 1.0f - contraction.Weight2;
        for (unsigned long k = 0; k < contraction.SubContractions.size(); ++k) {
            CSubContraction& sub = contraction.SubContractions[k];
            unsigned long temp = sub.Index1;
            sub.Index1 = sub.Index2;
            sub.Index2 = temp;
        }
    }
    contraction.Cost = cost;
}

void COptimisedPrimitive::UpdateCost(const CCountedPointer<CVertexPairContraction>& contraction)
{
    if (contraction->Exists) {
        VertexPairContractions.erase(contraction->ListIterator);
        contraction->ListIterator = VertexPairContractions.insert(std::pair<const float, CCountedPointer<CVertexPairContraction> >(contraction->Cost, contraction));
    }
}

void COptimisedPrimitive::UpdateContractions(const CSubContraction& sub)
{
    COptimisedVertex& vertex = Vertices[sub.Index1];
    for (std::map<unsigned long, CContractionReference>::iterator i = vertex.PairContractions.begin(); i != vertex.PairContractions.end(); ++i) {
        CContractionReference reference = i->second;
        CCountedPointer<CVertexPairContraction> contraction = reference.Contraction;
        ComputeContraction(*contraction);
        UpdateCost(contraction);
    }
}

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


void COptimisedPrimitive::PopFrontContraction()
{
    std::multimap<float,CCountedPointer<CVertexPairContraction> >::iterator front = VertexPairContractions.begin();
    front->second->Exists = false;
    VertexPairContractions.erase(front);
}

void COptimisedPrimitive::Optimise(float max_error)
{
    while (!VertexPairContractions.empty()) {
        std::multimap<float,CCountedPointer<CVertexPairContraction> >::iterator pair_itr = VertexPairContractions.begin();
        CCountedPointer<CVertexPairContraction> contraction_ptr = pair_itr->second;
        CVertexPairContraction& contraction = *contraction_ptr;
        if (!contraction.Exists) {
            PopFrontContraction();
            continue;
        }
        if (contraction.Cost > max_error)
            return;
        if (contraction.IsIllegal()) {
            if (DetectFoldOver(contraction)) {
                contraction.Cost += Parameters.HighPenalty;
                UpdateCost(contraction_ptr);
                continue;
            }
        }
        PerformContraction(contraction);
        PopFrontContraction();
    }
}

}
