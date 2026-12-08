// Behaviour test for QuadricOptimiserInternals::COptimisedPrimitive::PerformSubContraction 0x00ACCBF0: the row's statements on small
// local models (face list sets, pair-contraction maps, a contraction multimap) -- vertex 1 merged into vertex 0: vertex 1's faces remapped
// and the degenerate ones killed, vertex 0's face list rebuilt from the live union, vertex 1's pair contractions moved (duplicate killed
// and unlinked, the new one remapped and adopted), neighbours updated, attributes blended, cost = max (split), vertex 1 killed.
#include <stdio.h>
#include <math.h>
#include <set>
#include <map>
#include <vector>
namespace T {
struct V3 { float X, Y, Z;
    V3() : X(0), Y(0), Z(0) {}
    V3(float x, float y, float z) : X(x), Y(y), Z(z) {}
    V3 operator*(float f) const { return V3(X * f, Y * f, Z * f); }
    V3 operator+(const V3& o) const { return V3(X + o.X, Y + o.Y, Z + o.Z); }
    bool IsNonZero() const { return Y * Y + X * X + Z * Z > 0.0001f * 0.0001f; }
    V3& Normalise() { float f = 1.0f / (float)sqrt(X * X + Y * Y + Z * Z); X *= f; Y *= f; Z *= f; return *this; }
};
struct CQuadric { double AA, Weight;
    void operator+=(const CQuadric& o) { AA += o.AA; Weight += o.Weight; }
    void operator*=(double s) { AA *= s; Weight *= s; }
};
struct CVertexPairContraction;
typedef std::multimap<float, CVertexPairContraction*> ContractionList;
struct CVertexPairContraction { bool Exists; unsigned long Index1, Index2; ContractionList::iterator ListIterator;
    void RemapIndex(unsigned long from, unsigned long to) { if (Index1 == from) Index1 = to; if (Index2 == from) Index2 = to; }
};
struct Ptr { CVertexPairContraction* Data; Ptr() : Data(0) {}
    bool IsNull() const { return Data == 0; }
    CVertexPairContraction* operator->() const { return Data; }
};
struct CContractionReference { Ptr Contraction; unsigned long SubIndex; };
struct CIndexList { std::set<unsigned long> Indices;
    std::set<unsigned long>::iterator Begin() const { return Indices.begin(); }
    std::set<unsigned long>::iterator End() const { return Indices.end(); }
    CIndexList GetUnion(const CIndexList& o) const { CIndexList r = *this; for (std::set<unsigned long>::const_iterator i = o.Indices.begin(); i != o.Indices.end(); ++i) r.Indices.insert(*i); return r; }
    void Clear() { Indices.clear(); }
    void AddIndex(unsigned long i) { Indices.insert(i); }
};
struct COptimisedPrimitive;
static std::vector<unsigned long> g_updated;
struct COptimisedVertex { V3 Position, Normal, TextureCoord; CQuadric PositionError; float Cost; CIndexList FaceList; bool Exists;
    std::map<unsigned long, CContractionReference> PairContractions; float GroupWeight;
    bool HasPairContraction(unsigned long i) const { return PairContractions.find(i) != PairContractions.end(); }
    void RemovePairContraction(unsigned long i) { PairContractions.erase(PairContractions.find(i)); }
    void Kill() { Exists = false; PairContractions.clear(); }
    void InterpolateGroups(const COptimisedVertex& o, float w) { GroupWeight = GroupWeight * (1.0f - w) + o.GroupWeight * w; }
    void UpdatePairContractions(unsigned long index, COptimisedPrimitive&) { g_updated.push_back(index); }
};
struct COptimisedFace { unsigned long VertexIndices[3]; bool Exists;
    void RemapIndex(unsigned long from, unsigned long to)
    { if (VertexIndices[0] == from) VertexIndices[0] = to; if (VertexIndices[1] == from) VertexIndices[1] = to; if (VertexIndices[2] == from) VertexIndices[2] = to; }
    bool IsDegenerate() const
    { return VertexIndices[0] == VertexIndices[1] || VertexIndices[1] == VertexIndices[2] || VertexIndices[2] == VertexIndices[0]; }
};
template<class C> struct Arr { std::vector<C> v; C& At(unsigned int i) { return v[i]; } };
struct CSubContraction { unsigned long Index1, Index2; };
struct CVertexPairContractionArgs { bool Unsplit; V3 ResultingPosition; float Weight2; };
struct COptimisedPrimitive { Arr<COptimisedVertex> Vertices; Arr<COptimisedFace> Faces; ContractionList VertexPairContractions; int Costed;
    void ComputeVertexCost(COptimisedVertex&) { ++Costed; }
    void PerformSubContraction(const CSubContraction& sub_contraction, const CVertexPairContractionArgs& contraction);
};
void COptimisedPrimitive::PerformSubContraction(const CSubContraction& sub_contraction, const CVertexPairContractionArgs& contraction)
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
    for (face_itr = affected_faces.Begin(); face_itr != affected_faces.End(); ++face_itr) {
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
    for (face_itr = facelist.Begin(); face_itr != facelist.End(); ++face_itr) {
        unsigned long face_index = *face_itr;
        if (Faces.At(face_index).Exists)
            vertex1.FaceList.AddIndex(face_index);
    }
    vertex1.RemovePairContraction(index2);
    vertex2.RemovePairContraction(index1);
    std::map<unsigned long, CContractionReference>::iterator itr;
    for (itr = vertex2.PairContractions.begin(); itr != vertex2.PairContractions.end(); ) {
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
static bool Near(float a, float b) { return a - b < 0.0001f && b - a < 0.0001f; }
static CContractionReference Ref(CVertexPairContraction* c) { CContractionReference r; r.Contraction.Data = c; r.SubIndex = 0; return r; }
}
int main()
{
    using namespace T;
    COptimisedPrimitive p; p.Costed = 0;
    p.Vertices.v.resize(4); p.Faces.v.resize(3);
    for (int i = 0; i < 4; ++i) { COptimisedVertex& v = p.Vertices.v[i]; v.Exists = true; v.Cost = 1.0f + i; v.GroupWeight = (float)i;
        v.PositionError.AA = 2.0 * (i + 1); v.PositionError.Weight = 1.0; }
    unsigned long fv[3][3] = { { 0, 1, 2 }, { 1, 2, 3 }, { 0, 1, 3 } };
    for (int f = 0; f < 3; ++f) { for (int k = 0; k < 3; ++k) p.Faces.v[f].VertexIndices[k] = fv[f][k]; p.Faces.v[f].Exists = true; }
    p.Vertices.v[0].FaceList.AddIndex(0); p.Vertices.v[0].FaceList.AddIndex(2);
    p.Vertices.v[1].FaceList.AddIndex(0); p.Vertices.v[1].FaceList.AddIndex(1); p.Vertices.v[1].FaceList.AddIndex(2);
    CVertexPairContraction c01 = { true, 0, 1 }, c02 = { true, 0, 2 }, c12 = { true, 1, 2 }, c13 = { true, 1, 3 };
    c01.ListIterator = p.VertexPairContractions.insert(std::make_pair(1.0f, &c01));
    c02.ListIterator = p.VertexPairContractions.insert(std::make_pair(2.0f, &c02));
    c12.ListIterator = p.VertexPairContractions.insert(std::make_pair(3.0f, &c12));
    c13.ListIterator = p.VertexPairContractions.insert(std::make_pair(4.0f, &c13));
    p.Vertices.v[0].PairContractions[1] = Ref(&c01); p.Vertices.v[0].PairContractions[2] = Ref(&c02);
    p.Vertices.v[1].PairContractions[0] = Ref(&c01); p.Vertices.v[1].PairContractions[2] = Ref(&c12); p.Vertices.v[1].PairContractions[3] = Ref(&c13);
    p.Vertices.v[0].TextureCoord = V3(2.0f, 0.0f, 0.0f); p.Vertices.v[1].TextureCoord = V3(6.0f, 4.0f, 0.0f);
    p.Vertices.v[0].Normal = V3(3.0f, 0.0f, 0.0f); p.Vertices.v[1].Normal = V3(3.0f, 4.0f, 0.0f);
    CSubContraction same = { 2, 2 }; CVertexPairContractionArgs args = { false, V3(7.0f, 8.0f, 9.0f), 0.25f };
    p.PerformSubContraction(same, args);                                    // Index1 == Index2: nothing happens
    bool ok = p.Vertices.v[2].Exists && g_updated.empty() && p.Faces.v[0].Exists;
    CSubContraction sub = { 0, 1 };
    p.PerformSubContraction(sub, args);
    COptimisedVertex& v0 = p.Vertices.v[0]; COptimisedVertex& v1 = p.Vertices.v[1];
    ok = ok && !p.Faces.v[0].Exists && p.Faces.v[1].Exists && !p.Faces.v[2].Exists;   // 0 and 2 degenerate after the remap
    ok = ok && p.Faces.v[1].VertexIndices[0] == 0 && p.Faces.v[1].VertexIndices[1] == 2 && p.Faces.v[1].VertexIndices[2] == 3;
    ok = ok && v0.FaceList.Indices.size() == 1 && *v0.FaceList.Begin() == 1;
    ok = ok && !c12.Exists && c02.Exists && p.VertexPairContractions.size() == 3;      // duplicate (0,2) killed and unlinked
    ok = ok && v0.PairContractions.size() == 2 && v0.PairContractions[2].Contraction.Data == &c02
            && v0.PairContractions[3].Contraction.Data == &c13 && c13.Index1 == 0 && c13.Index2 == 3;
    ok = ok && g_updated.size() == 2 && g_updated[0] == 2 && g_updated[1] == 3;
    ok = ok && Near(v0.Position.X, 7.0f) && Near(v0.Position.Z, 9.0f);
    ok = ok && Near(v0.TextureCoord.X, 3.0f) && Near(v0.TextureCoord.Y, 1.0f);
    ok = ok && Near(v0.Normal.X, 0.9486833f) && Near(v0.Normal.Y, 0.3162278f);         // (3,1,0) normalised
    ok = ok && v0.PositionError.AA == 3.0 && v0.PositionError.Weight == 1.0;
    ok = ok && v0.Cost == 2.0f && p.Costed == 0 && Near(v0.GroupWeight, 0.25f);
    ok = ok && !v1.Exists && v1.PairContractions.empty();
    CSubContraction again = { 0, 1 };
    p.PerformSubContraction(again, args);                                   // vertex 1 is dead now: no change
    ok = ok && v0.Cost == 2.0f && g_updated.size() == 2;
    printf(ok ? "00accbf0_TEST PASS\n" : "00accbf0_TEST FAIL\n");
    return ok ? 0 : 1;
}