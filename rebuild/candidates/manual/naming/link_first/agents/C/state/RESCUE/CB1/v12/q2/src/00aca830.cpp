// QuadricOptimiserInternals::COptimisedPrimitive::Initialise(const COptimisationParameters& parameters) -- set up the quadric optimiser: per-vertex face lists, adjacency and segments, the plane / crease / border quadrics of every vertex, the initial vertex costs, then every edge and same-position vertex pair as a contraction in the cost-ordered list, registered with both of its vertices
// Grade: RELOCATION_MATCH (wfE8 8th agent; 7th agent left DIFFER(7256v7256) with a 12-line x87 order residue).
// Leaf: ?Initialise@COptimisedPrimitive@QuadricOptimiserInternals@@QAEXABVCOptimisationParameters@2@@Z
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Flags: /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x00ACA830, 7256 bytes, thiscall `ret 4`, aligned frame 0xD4, no EH.
// Spellings: EVIDENCED -- crease `COptimisedVertex* vertices = Vertices.begin();` (Vertices._M_start loaded once into ebx at 0x00ACB122,
//   reused after the CQuadric::Initialise call at 0x00ACB245); filter-loop `CCountedPointer<..>& contraction = it->second` (one Data
//   load for Cost and the copy, 0x00ACBD77); pass-1 lengths as GetMagnitude() of unnamed differences (retail keeps the edge components
//   on the x87 stack and never stores them, 0x00ACAAE1..0x00ACAB20); IsNonZero as one expression (FableWin ?IsNonZero 31i/91b, fwsize
//   SAME); operator- with a named result (FABLE_RETAIL_C3DVECTOR_SUBTRACT_NAMED_RESULT: FableWin ??G 34i v 28i without it); GetMagnitude
//   through ?GFRoot@@YIMM@Z (FABLE_RETAIL_C3DVECTOR_MAGNITUDE_SQRTF).
// FITTED: `(scaling * scaling)` paren (scheduling-region cut, 0x00ACA873); `float weight = -dot;` (post-call schedule 0x00ACB22D..
//   0x00ACB258); FABLE_RETAIL_C3DVECTOR_CROSS_XZ_GROUP (tuple count: pass-4 `Cost += EdgeCost` operand order 0x00ACB760); Normalise's
//   squared length in a named local (FABLE_RETAIL_C3DVECTOR_NORMALISE_NAMED_SQUARED: no whole-sum CSE with IsNonZero, so the products
//   are shared and ordered per site as in retail: X,Z,Y at 0x00ACABD2 / 0x00ACB0C0, Z,Y,X at 0x00ACB4B2).
// Inferred: 6 dead release asserts (fable_assert.h, FABLE_RETAIL_ASSERT_DEAD_ARM) before the unique-vertex pair loop: device d, they
//   re-key the c2 symbol-numbered ties (pass-2 product order 0x00ACABD2, first length 0x00ACAAF9, SIB order 0x00ACBF3B); 7..12
//   identical asserts also match, 0..5 do not.
// FITTED too: MakeOrthogonal's dot product is written as running statements in X, Y, Z order; FableWin 0x034C7F20 calls C3DVector::Dot there. With that call and the Dot
//   text that Initialise and FindAdjacentFaces need, the products load `normal` first (0x00AC7263 loads `vect` first); the running-sum Dot of the shared header
//   gives MakeOrthogonal its bytes and takes them from the other two.
// Inferred: the index asserts before the three uses of Faces in ComputeVertexCost. FableWin's CArray::At 0x034D0650 has that check ("index<size()"); here it is a dead
//   arm that sets the order of three squared lengths (first at 0x00AC8DB5). Two of the three are enough, one is not.
// Inline-budget: #pragma inline_depth(0) -- the first `itr++` of ComputeVertexCost: 0x00AC8F49 calls 0x00AD0A70, while the `itr++` of the loop below it is expanded, so neither
//   a flag for the row nor a body that is only declared can do it. The pragma covers that one statement.
// Unit: this file is also the source of the thin rows 0x00AC7200 (MakeOrthogonal), 0x00AC7CB0 (GetFaceNormal), 0x00AC8C80 (ComputeVertexCost) and 0x00AC9A60 (FindAdjacentFaces). Initialise and FindAdjacentFaces need the body of GetFaceNormal 0x00AC7CB0 visible (7272 and 743 bytes with it only declared).
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27
#define FABLE_RETAIL_STLP_RB_GLOBAL_DECREMENT_SIZE_BODY
#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE
#define FABLE_RETAIL_STLP_SET_COPY
#define FABLE_RETAIL_STLP_TREE_ERASE_BODY
#define FABLE_RETAIL_CARRAY_ORIGINAL_AT_VECTOR_INDEX_PASS22
#define FABLE_RETAIL_QUADRIC_ADJACENT_FACE_PASS32
#define FABLE_RETAIL_QUADRIC_FACE_FOLD_PASS27
#define FABLE_RETAIL_QUADRIC_CINDEXLIST_INTERSECTION
#define FABLE_RETAIL_QUADRIC_COPTIMISEDPRIMITIVE_JOINADJACENTFACES
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_SET
#define FABLE_RETAIL_STLP_DECAL_HEAP
#define FABLE_RETAIL_STLP_MULTIMAP_BEGIN_END
#define FABLE_RETAIL_STLP_TREE_INSERT_EQUAL_BODY
#define FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_NORMALISE_NAMED_SQUARED
#define FABLE_RETAIL_C3DVECTOR_MAGNITUDE_SQRTF
#define FABLE_RETAIL_C3DVECTOR_SUBTRACT_NAMED_RESULT
#define FABLE_RETAIL_C3DVECTOR_CROSS_XZ_GROUP
#define FABLE_RETAIL_QUADRIC_CUNIQUEVERTEX
#define FABLE_RETAIL_QUADRIC_COPTIMISEDVERTEX_GROUPS
#define FABLE_RETAIL_QUADRIC_COPTIMISEDFACE
#define FABLE_RETAIL_QUADRIC_COPTIMISEDEDGE
#define FABLE_RETAIL_QUADRIC_CVERTEXPAIRCONTRACTION
#define FABLE_RETAIL_CQUADRIC_MEMBERS
#define FABLE_RETAIL_QUADRIC_COPTIMISEDPRIMITIVE
#define FABLE_RETAIL_QUADRIC_COPTIMISEDPRIMITIVE_METHODS
#define FABLE_RETAIL_QUADRIC_COPTIMISEDPRIMITIVE_INITIALISE
#define FABLE_RETAIL_ASSERT_DEAD_ARM
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_RESERVE
#define FABLE_RETAIL_STLP_VECTOR_RESERVE_ALLOCATE_AND_COPY
#define FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_ORIGINAL_SCOPE_PASS22
#define FABLE_RETAIL_STLP_TREE_POSTINC
#define FABLE_RETAIL_C3DVECTOR_SUBTRACT_ASSIGN
#define FABLE_RETAIL_QUADRIC_CINDEXLIST_SIZE
#include <new>
#include "fable_compiler.h"
#include "fable_assert.h"
#include "stlport/fable_map.h"
#include "engine/CArray.h"
#include "engine/CCountedPointer.h"
#include "engine/C3DVector.h"
#include "engine/GFIsNonZero.h"
#include "engine/GFSqr.h"
#include "engine/QuadricOptimiserTypes.h"
#include "engine/COptimisedPrimitive.h"

// operator[] of the contraction map is the landed 0x00AD6740; with the shared header's body the row used a copy with other bytes (150 against 137). The declaration leaves the call and the frame as in retail.
// operator[] of the vertices' contraction map is the landed 0x00AD64C0; built here the body has 169 bytes and is no copy of it.
extern template QuadricOptimiserInternals::CContractionReference& std::map<unsigned long, QuadricOptimiserInternals::CContractionReference>::operator[](const unsigned long&);   // 0x00AD64C0
extern template CCountedPointer<QuadricOptimiserInternals::CVertexPairContraction>& std::map<std::pair<long, long>, CCountedPointer<QuadricOptimiserInternals::CVertexPairContraction> >::operator[](const std::pair<long, long>&);namespace QuadricOptimiserInternals {

typedef std::map<unsigned long,CContractionReference> CPairContractionMap;

C3DVector COptimisedPrimitive::GetFaceNormal(const COptimisedFace& face) const
{
    const COptimisedVertex& vertex0 = Vertices[face.VertexIndices[0]];
    const COptimisedVertex& vertex1 = Vertices[face.VertexIndices[1]];
    const COptimisedVertex& vertex2 = Vertices[face.VertexIndices[2]];
    C3DVector normal = (vertex2.Position - vertex0.Position) ^ (vertex1.Position - vertex0.Position);
    if (normal.IsNonZero())
        normal.Normalise();
    return normal;
}

namespace {
// Fidelity: scaffolding, not retail. Clear, operator*= and operator+= (0x00AC6CE0, 0x00AC6EF0, 0x00AC6E80) are expanded at every use here, and called in 0x00AC92C0 of
//   the same retail object. With their bodies in this file the homes stand twice; only declared, the row calls them (DIFFER 5737v7256). So the expansions are written as helpers.
inline void ClearQuadric(CQuadric& quadric)
{
    quadric.AA = 0.0;
    quadric.AB = 0.0;
    quadric.AC = 0.0;
    quadric.AD = 0.0;
    quadric.BB = 0.0;
    quadric.BC = 0.0;
    quadric.BD = 0.0;
    quadric.CC = 0.0;
    quadric.CD = 0.0;
    quadric.DD = 0.0;
    quadric.Weight = 0.0;
}
inline void ScaleQuadric(CQuadric& quadric, double scale)
{
    quadric.AA *= scale;
    quadric.AB *= scale;
    quadric.AC *= scale;
    quadric.AD *= scale;
    quadric.BB *= scale;
    quadric.BC *= scale;
    quadric.BD *= scale;
    quadric.CC *= scale;
    quadric.CD *= scale;
    quadric.DD *= scale;
    quadric.Weight *= scale;
}
inline void AddQuadric(CQuadric& quadric, const CQuadric& other)
{
    quadric.AA += other.AA;
    quadric.AB += other.AB;
    quadric.AC += other.AC;
    quadric.AD += other.AD;
    quadric.BB += other.BB;
    quadric.BC += other.BC;
    quadric.BD += other.BD;
    quadric.CC += other.CC;
    quadric.CD += other.CD;
    quadric.DD += other.DD;
    quadric.Weight += other.Weight;
}
}
void COptimisedPrimitive::Initialise(const COptimisationParameters& parameters)
{
    Parameters = parameters;
    float scaling = parameters.Scaling;
    float scaling_squared = (scaling * scaling);    // FITTED: the parenthesis (a no-code tuple) moves VC7.1's scheduling-region cut so the store sinks below the size division (0x00ACA873)

    for (unsigned long i = 0; i < Vertices.size(); i++) {
        COptimisedVertex& vertex = Vertices[i];
        ClearQuadric(vertex.PositionError);
        vertex.Cost = 0.0f;
    }

    for (unsigned long i = 0; i < Faces.size(); i++) {
        COptimisedFace& face = Faces[i];
        COptimisedVertex& vertex0 = Vertices[face.VertexIndices[0]];
        COptimisedVertex& vertex1 = Vertices[face.VertexIndices[1]];
        COptimisedVertex& vertex2 = Vertices[face.VertexIndices[2]];
        vertex0.FaceList.AddIndex(i);
        vertex1.FaceList.AddIndex(i);
        vertex2.FaceList.AddIndex(i);
        UniqueVertices[vertex0.UniqueIndex].FaceList.AddIndex(i);
        UniqueVertices[vertex1.UniqueIndex].FaceList.AddIndex(i);
        UniqueVertices[vertex2.UniqueIndex].FaceList.AddIndex(i);
    }

    FindAdjacentFaces();
    PaintSegments();
    MeasureSegments();

    CQuadric quadric;
    for (unsigned long i = 0; i < Faces.size(); i++) {
        COptimisedFace& face = Faces[i];
        COptimisedVertex& vertex0 = Vertices[face.VertexIndices[0]];
        COptimisedVertex& vertex1 = Vertices[face.VertexIndices[1]];
        COptimisedVertex& vertex2 = Vertices[face.VertexIndices[2]];
        float length0 = (vertex1.Position - vertex0.Position).GetMagnitude();    // EVIDENCED: the differences stay on the x87 stack (0x00ACAAE1)
        float length1 = (vertex2.Position - vertex1.Position).GetMagnitude();
        float length2 = (vertex0.Position - vertex2.Position).GetMagnitude();
        float longest = ((length0 > length1 ? length0 : length1) > length2) ? (length0 > length1 ? length0 : length1) : length2;
        C3DVector normal = GetFaceNormal(face);
        if (normal.IsNonZero()) {
            normal.Normalise();
            quadric.Initialise(normal, vertex2.Position, 1.0f);
            ScaleQuadric(quadric, longest * longest * 0.5f);
            AddQuadric(vertex0.PositionError, quadric);
            AddQuadric(vertex1.PositionError, quadric);
            AddQuadric(vertex2.PositionError, quadric);
        }
    }

    for (unsigned long i = 0; i < Vertices.size(); i++) {
        COptimisedVertex& vertex = Vertices[i];
        if (vertex.PositionError.Weight > 0.0)
            ScaleQuadric(vertex.PositionError, scaling_squared / vertex.PositionError.Weight);
    }

    for (unsigned long i = 0; i < Faces.size(); i++) {
        COptimisedFace& face = Faces[i];
        C3DVector normal = GetFaceNormal(face);
        for (unsigned long e = 0; e < 3; e++) {
            long adjacent = face.Edges[e];
            if (adjacent == -1)
                continue;
            C3DVector other_normal = GetFaceNormal(Faces[adjacent]);
            float dot = normal.Dot(other_normal);
            if (dot < 0.0f) {
                C3DVector crease_normal = other_normal + normal;
                if (crease_normal.IsNonZero()) {
                    crease_normal.Normalise();
                    COptimisedVertex* vertices = Vertices.begin();    // EVIDENCED: base loaded once (0x00ACB122), reused after the call (0x00ACB245)
                    COptimisedVertex& vertex_a = vertices[face.VertexIndices[e]];
                    unsigned long index_b = face.VertexIndices[(e + 1) % 3];
                    quadric.Initialise(crease_normal, vertex_a.Position, 1.0f);
                    float weight = -dot;    // FITTED: one more float IL tuple moves the post-call scheduling (0x00ACB22D..0x00ACB258)
                    ScaleQuadric(quadric, weight);
                    AddQuadric(vertex_a.PositionError, quadric);
                    AddQuadric(vertices[index_b].PositionError, quadric);
                }
            }
        }
    }

    for (unsigned long i = 0; i < Faces.size(); i++) {
        COptimisedFace& face = Faces[i];
        C3DVector normal = GetFaceNormal(face);
        for (unsigned long e = 0; e < 3; e++) {
            if (face.Edges[e] != -1)
                continue;
            COptimisedVertex& vertex_a = Vertices[face.VertexIndices[e]];
            COptimisedVertex& vertex_b = Vertices[face.VertexIndices[(e + 1) % 3]];
            C3DVector edge = vertex_b.Position - vertex_a.Position;
            C3DVector edge_normal = normal ^ edge;
            if (edge_normal.IsNonZero())
                edge_normal.Normalise();
            quadric.Initialise(edge_normal, vertex_a.Position, 0.0f);
            ScaleQuadric(quadric, edge.GetSquaredMagnitude() * parameters.EdgeWeight * scaling_squared);
            AddQuadric(vertex_a.PositionError, quadric);
            AddQuadric(vertex_b.PositionError, quadric);
            vertex_a.Cost += parameters.EdgeCost;
            vertex_b.Cost += parameters.EdgeCost;
        }
    }

    for (unsigned long i = 0; i < Faces.size(); i++)
        FindFaceTextureTangents(Faces[i]);

    for (unsigned long i = 0; i < Vertices.size(); i++)
        ComputeVertexCost(Vertices[i]);

    std::map<std::pair<long,long>,CCountedPointer<CVertexPairContraction> > contractions;
    for (unsigned long i = 0; i < Edges.size(); i++) {
        COptimisedEdge& edge = Edges[i];
        unsigned long unique1 = edge.UniqueVertex1;
        unsigned long unique2 = edge.UniqueVertex2;
        if (unique1 > unique2) {
            unsigned long temp = unique1;
            unique1 = unique2;
            unique2 = temp;
        }
        CCountedPointer<CVertexPairContraction>& contraction = contractions[std::pair<long,long>(unique1, unique2)];
        if (contraction.IsNull())
            contraction.Reset(new CVertexPairContraction);
        const COptimisedFace& face_a = Faces[edge.FaceA];
        CSubContraction sub_a;
        sub_a.Index1 = UniqueToActualIndex(unique1, face_a);
        sub_a.Index2 = UniqueToActualIndex(unique2, face_a);
        contraction->SubContractions.push_back(sub_a);
        const COptimisedFace& face_b = Faces[edge.FaceB];
        CSubContraction sub_b;
        sub_b.Index1 = UniqueToActualIndex(unique1, face_b);
        sub_b.Index2 = UniqueToActualIndex(unique2, face_b);
        if (sub_a.Index1 != sub_b.Index1 || sub_a.Index2 != sub_b.Index2)
            contraction->SubContractions.push_back(sub_b);
    }

    for (std::map<std::pair<long,long>,CCountedPointer<CVertexPairContraction> >::iterator it = contractions.begin(); it != contractions.end(); ++it) {
        CCountedPointer<CVertexPairContraction>& contraction = it->second;    // EVIDENCED: one Data load feeds Cost and the copy (0x00ACBD77)
        std::set<long> vertices1;
        std::set<long> vertices2;
        unsigned long count = contraction->SubContractions.size();
        for (unsigned long s = 0; s < count; s++) {
            const CSubContraction& sub = contraction->SubContractions[s];
            vertices1.insert(sub.Index1);
            vertices2.insert(sub.Index2);
        }
        if (vertices1.size() == count && vertices2.size() == count) {
            ComputeContraction(*contraction);
            VertexPairContractions.insert(std::pair<const float,CCountedPointer<CVertexPairContraction> >(contraction->Cost, contraction));
        }
    }

    // Inferred (device d): six dead release asserts; see the header comment.
    FABLE_RETAIL_ASSERT(Vertices.size() > 0);
    FABLE_RETAIL_ASSERT(Faces.size() > 0);
    FABLE_RETAIL_ASSERT(Edges.size() > 0);
    FABLE_RETAIL_ASSERT(UniqueVertices.size() > 0);
    FABLE_RETAIL_ASSERT(UniqueVertices.size() <= Vertices.size());
    FABLE_RETAIL_ASSERT(Faces.size() * 3 >= Edges.size());
    for (unsigned long u = 0; u < UniqueVertices.size(); u++) {
        CIndexList& vertex_indices = UniqueVertices[u].VertexIndices;
        if (vertex_indices.Indices.size() > 1) {
            for (std::set<unsigned long>::iterator it1 = vertex_indices.Indices.begin(); it1 != vertex_indices.Indices.end(); ++it1) {
                unsigned long vertex1 = *it1;
                std::set<unsigned long>::iterator it2 = it1;
                for (++it2; it2 != vertex_indices.Indices.end(); ++it2) {
                    unsigned long vertex2 = *it2;
                    CCountedPointer<CVertexPairContraction> contraction;
                    contraction.Reset(new CVertexPairContraction);
                    contraction->Unsplit = true;
                    CSubContraction sub;
                    sub.Index1 = vertex1;
                    sub.Index2 = vertex2;
                    contraction->SubContractions.push_back(sub);
                    ComputeSelfContraction(*contraction);
                    VertexPairContractions.insert(std::pair<const float,CCountedPointer<CVertexPairContraction> >(contraction->Cost, contraction));
                }
            }
        }
    }

    for (std::multimap<float,CCountedPointer<CVertexPairContraction> >::iterator it = VertexPairContractions.begin(); it != VertexPairContractions.end(); ++it) {
        CCountedPointer<CVertexPairContraction> contraction = it->second;
        unsigned long count = contraction->SubContractions.size();
        for (unsigned long s = 0; s < count; s++) {
            const CSubContraction& sub = contraction->SubContractions[s];
            COptimisedVertex& vertex1 = Vertices[sub.Index1];
            COptimisedVertex& vertex2 = Vertices[sub.Index2];
            reinterpret_cast<CPairContractionMap&>(vertex1.PairContractions)[sub.Index2] = CContractionReference(contraction, s);
            reinterpret_cast<CPairContractionMap&>(vertex2.PairContractions)[sub.Index1] = CContractionReference(contraction, s);
        }
        contraction->ListIterator = it;
    }
}


void COptimisedPrimitive::FindAdjacentFaces()
{
    Edges.clear();
    for (unsigned long c_face = 0; c_face < Faces.size(); ++c_face) {
        COptimisedFace& face = Faces[c_face];
        for (unsigned long c_side = 0; c_side < 3; ++c_side) {
            if (face.Edges[c_side] == -1) {
                unsigned long unique1 = face.GetUniqueVertexIndex(c_side);
                unsigned long unique2 = face.GetUniqueVertexIndex((c_side + 1) % 3);
                CIndexList facelist_1(UniqueVertices.At(unique1).FaceList);
                CIndexList facelist_2(UniqueVertices.At(unique2).FaceList);
                CIndexList facelist = facelist_1.GetIntersection(facelist_2);
                std::set<unsigned long>::iterator face_itr;
                for (face_itr = facelist.Begin();
                     face_itr != facelist.End(); ++face_itr) {
                    unsigned long face_index = *face_itr;
                    if (face_index != c_face) {
                        COptimisedFace& face2 = Faces[face_index];
                        if (GetFaceNormal(face).Dot(GetFaceNormal(face2)) > -0.99f)
                            JoinAdjacentFaces(c_face, face_index);
                    }
                }
            }
        }
    }
}

C3DVector COptimisedPrimitive::MakeOrthogonal(const C3DVector& vect, const C3DVector& normal) const
{
    C3DVector result = vect;
    float vect_len = vect.GetMagnitude();
    if (GFIsNonZero(vect_len)) {
        float dot = vect.X * normal.X;
        dot += vect.Y * normal.Y;
        dot += vect.Z * normal.Z;
        result -= normal * dot;
        if (result.IsNonZero())
            result *= vect_len / result.GetMagnitude();
    }
    return result;
}

void COptimisedPrimitive::ComputeVertexCost(COptimisedVertex& vertex)
{
    float cost = 0.0f;
    const CIndexList& face_indices = vertex.FaceList;
    if (!face_indices.Empty()) {
        std::set<unsigned long>::iterator itr;
        C3DVector vertex_normal(0.0f, 0.0f, 0.0f);
        CArray<C3DVector> face_normals;
        face_normals.reserve(face_indices.GetSize());
        for (itr = face_indices.Begin(); itr != face_indices.End(); ++itr) {
            unsigned long face_index = *itr;
            FABLE_RETAIL_ASSERT(face_index < Faces.size());
            C3DVector face_normal = GetFaceNormal(Faces[face_index]);
            vertex_normal += face_normal;
            face_normals.push_back(face_normal);
        }
        if (vertex_normal.IsNonZero())
            vertex_normal.Normalise();
        itr = face_indices.Begin();
        unsigned long face_index = *itr;
        FABLE_RETAIL_ASSERT(face_index < Faces.size());
        const COptimisedFace& first_face = Faces[face_index];
        C3DVector u_tangent = MakeOrthogonal(first_face.UTangent, vertex_normal);
        C3DVector v_tangent = MakeOrthogonal(first_face.VTangent, vertex_normal);
        C3DVector min_u_tangent = u_tangent;
        C3DVector max_u_tangent = u_tangent;
        C3DVector min_v_tangent = v_tangent;
        C3DVector max_v_tangent = v_tangent;
        float u_magnitude = u_tangent.GetMagnitude();
        float v_magnitude = v_tangent.GetMagnitude();
#pragma inline_depth(0)
        itr++;
#pragma inline_depth()
        for (; itr != face_indices.End(); itr++) {
            face_index = *itr;
            FABLE_RETAIL_ASSERT(face_index < Faces.size());
            const COptimisedFace& face = Faces[face_index];
            u_tangent = MakeOrthogonal(face.UTangent, vertex_normal);
            v_tangent = MakeOrthogonal(face.VTangent, vertex_normal);
            min_u_tangent.LimitUpper(u_tangent);
            max_u_tangent.LimitLower(u_tangent);
            min_v_tangent.LimitUpper(v_tangent);
            max_v_tangent.LimitLower(v_tangent);
            if (u_magnitude < u_tangent.GetMagnitude())
                u_magnitude = u_tangent.GetMagnitude();
            if (v_magnitude < v_tangent.GetMagnitude())
                v_magnitude = v_tangent.GetMagnitude();
        }
        C3DVector delta_u_tangent = max_u_tangent - min_u_tangent;
        C3DVector delta_v_tangent = max_v_tangent - min_v_tangent;
        if (GFIsNonZero(u_magnitude) && cost < delta_u_tangent.GetMagnitude() / u_magnitude)
            cost = delta_u_tangent.GetMagnitude() / u_magnitude;
        if (GFIsNonZero(v_magnitude) && cost < delta_v_tangent.GetMagnitude() / v_magnitude)
            cost = delta_v_tangent.GetMagnitude() / v_magnitude;
    }
    cost = GFSqr(cost);
    if (cost > 1.0f)
        vertex.Cost = Parameters.TexturePenalty;
    vertex.Cost = cost * Parameters.TextureWeight;
}
}
