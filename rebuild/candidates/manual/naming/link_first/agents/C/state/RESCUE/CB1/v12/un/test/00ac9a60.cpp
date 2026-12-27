#define FABLE_TEST_LINK_SUBJECT
#include <assert.h>
#include <math.h>
#include <stdio.h>
#define FABLE_RETAIL_STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27
#define FABLE_RETAIL_C3DVECTOR_NORMALISE_NAMED_SQUARED
#define FABLE_RETAIL_C3DVECTOR_MAGNITUDE_SQRTF
#define FABLE_RETAIL_C3DVECTOR_SUBTRACT_NAMED_RESULT
#define FABLE_RETAIL_C3DVECTOR_CROSS_XZ_GROUP
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY
#include <string.h>
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_SET
#define FABLE_RETAIL_STLP_SET_COPY
#define FABLE_RETAIL_STLP_TREE_ERASE_BODY
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CARRAY_ORIGINAL_AT_VECTOR_INDEX_PASS22
#define FABLE_RETAIL_QUADRIC_ADJACENT_FACE_PASS32
#define FABLE_RETAIL_QUADRIC_FACE_FOLD_PASS27
#define FABLE_RETAIL_C3DVECTOR_DOT_ORIGINAL_SCOPE_PASS23
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_QUADRIC_CUNIQUEVERTEX
#define FABLE_RETAIL_QUADRIC_CINDEXLIST_INTERSECTION
#define FABLE_RETAIL_QUADRIC_COPTIMISEDFACE
#define FABLE_RETAIL_QUADRIC_COPTIMISEDEDGE
#define FABLE_RETAIL_QUADRIC_COPTIMISEDPRIMITIVE
#define FABLE_RETAIL_QUADRIC_COPTIMISEDPRIMITIVE_JOINADJACENTFACES
#define FABLE_RETAIL_QUADRIC_COPTIMISEDPRIMITIVE_METHODS
#define FABLE_RETAIL_QUADRIC_COPTIMISEDPRIMITIVE_INITIALISE
#define FABLE_RETAIL_CQUADRIC_MEMBERS
#define FABLE_RETAIL_QUADRIC_CVERTEXPAIRCONTRACTION

#include "engine/QuadricOptimiserTypes.h"
#include "engine/COptimisedPrimitive.h"
unsigned long GFastOneOverSqrtTable[128];
float GFastCosTable[1026], GFastArcCosTable[1028], g_ASinTable[1028];
extern const float DELTA_NOTIONAL_ZERO = 0.0001f;

using namespace QuadricOptimiserInternals;

// Use the shared STLport allocator, insertion and erase routines. The shared
// rebalance declaration needs a fixture to preserve the iterator sentinel.
namespace std {
typedef _Rb_tree_node_base NodeBase;
#ifndef FABLE_TEST_WITH_QUADRIC_OWNERS
static void promoteChild(NodeBase* parent, NodeBase*& root, bool right)
{
    NodeBase* child = right ? parent->_M_right : parent->_M_left;
    NodeBase* inner = right ? child->_M_left : child->_M_right;
    if (right) { parent->_M_right = inner; child->_M_left = parent; }
    else { parent->_M_left = inner; child->_M_right = parent; }
    if (inner) inner->_M_parent = parent;
    child->_M_parent = parent->_M_parent;
    if (root == parent) root = child;
    else if (parent == child->_M_parent->_M_left) child->_M_parent->_M_left = child;
    else child->_M_parent->_M_right = child;
    parent->_M_parent = child;
}
template<> inline void __cdecl _Rb_global<bool>::_Rebalance(NodeBase* n, NodeBase*& root)
{
    n->_M_color = false;
    while (n != root && !n->_M_parent->_M_color) {
        NodeBase* parent = n->_M_parent;
        NodeBase* top = parent->_M_parent;
        bool right = parent == top->_M_right;
        NodeBase* uncle = right ? top->_M_left : top->_M_right;
        if (uncle && !uncle->_M_color) {
            parent->_M_color = uncle->_M_color = true;
            top->_M_color = false;
            n = top;
        } else {
            if (right != (n == parent->_M_right)) {
                promoteChild(parent,root,!right);
                parent = n;
            }
            parent->_M_color = true;
            top->_M_color = false;
            promoteChild(top,root,right);
            break;
        }
    }
    root->_M_color = true;
}
#endif
typedef _Rb_tree<unsigned long,unsigned long,_Identity<unsigned long>,less<unsigned long>,allocator<unsigned long> > IndexTree;
template IndexTree::iterator IndexTree::_M_insert(NodeBase*,NodeBase*,const unsigned long&,NodeBase*);
template void IndexTree::_M_erase(_Rb_tree_node<unsigned long>*);
}
namespace std {
#ifndef FABLE_TEST_WITH_QUADRIC_OWNERS
template<> inline set<unsigned long>::set(const set<unsigned long>& other)
    : _M_t(less<unsigned long>(), allocator<unsigned long>())
{
    for (iterator i=other.begin(); i!=other.end(); ++i) insert(*i);
}
#endif
template COptimisedEdge* vector<COptimisedEdge>::erase(COptimisedEdge*, COptimisedEdge*);
}
#ifndef FABLE_TEST_WITH_QUADRIC_OWNERS
inline CUniqueVertex::~CUniqueVertex() {}
inline CIndexList CIndexList::GetIntersection(const CIndexList& other) const
{
    CIndexList common;
    for (std::set<unsigned long>::iterator a=Begin(); a!=End(); ++a)
        for (std::set<unsigned long>::iterator b=other.Begin(); b!=other.End(); ++b)
            if (*a==*b) common.AddIndex(*a);
    return common;
}

inline bool COptimisedPrimitive::JoinAdjacentFaces(unsigned long a, unsigned long b)
{
    COptimisedFace& first=Faces[a];
    COptimisedFace& second=Faces[b];
    unsigned common=0;
    for (unsigned i=0; i<3; ++i) for (unsigned j=0; j<3; ++j)
        common+=first.UniqueVertexIndices[i]==second.UniqueVertexIndices[j];
    if (common!=2) return false;
    for (unsigned x=0; x<3; ++x) for (unsigned y=0; y<3; ++y) {
        if (first.Edges[x]!=-1 || second.Edges[y]!=-1) continue;
        if (first.UniqueVertexIndices[x]!=second.UniqueVertexIndices[(y+1)%3] ||
            first.UniqueVertexIndices[(x+1)%3]!=second.UniqueVertexIndices[y]) continue;
        COptimisedEdge edge;
        edge.FaceA=a;
        edge.FaceB=b;
        edge.UniqueVertex1=first.UniqueVertexIndices[x];
        edge.UniqueVertex2=first.UniqueVertexIndices[(x+1)%3];
        Edges.push_back(edge);
        first.Edges[x]=b;
        second.Edges[y]=a;
        return true;
    }
    return false;
}
#endif
static void initialiseLookup()
{
    for (unsigned i=0;i<128;++i) {
        double x=(i<64 ? 2.0 : 1.0)*(1.0+((i&63)+0.5)/64.0);
        float inverse=float(1.0/sqrt(x));
        unsigned long packed;
        memcpy(&packed,&inverse,sizeof packed);
        GFastOneOverSqrtTable[i]=(packed>>15)&255;
    }
}

// Provision empty STLport vectors with constructed elements and spare capacity.
// Member pointers expose the protected base storage to the fixture without casting the container.
template<class T> struct TestArrayStorage : public std::vector<T> {
    static void initialise(CArray<T>& array, unsigned size, unsigned capacity)
    {
        typedef std::_Vector_base<T, std::allocator<T> > Base;
        T* Base::*start = &TestArrayStorage::_M_start;
        T* Base::*finish = &TestArrayStorage::_M_finish;
        std::_STLP_alloc_proxy<T*,T,std::allocator<T> > Base::*limit = &TestArrayStorage::_M_end_of_storage;
        assert(array.empty() && capacity >= size);
        T* data = std::allocator<T>().allocate(capacity);
        array.*start = data;
        array.*finish = data;
        (array.*limit)._M_data = data + capacity;
        for (unsigned i = 0; i < size; ++i) {
            new (data + i) T;
            ++(array.*finish);
        }
    }
};
// The row's object is the unit of 0x00ACA830 and holds Initialise as well. This test never calls Initialise, so its callees only have to exist.
static void notCalled() { assert(!"a callee of Initialise was called"); }
void COptimisedPrimitive::ComputeContraction(CVertexPairContraction&) { notCalled(); }
void COptimisedPrimitive::ComputeSelfContraction(CVertexPairContraction&) { notCalled(); }
void COptimisedPrimitive::ComputeVertexCost(COptimisedVertex&) { notCalled(); }
void COptimisedPrimitive::FindFaceTextureTangents(COptimisedFace&) { notCalled(); }
void COptimisedPrimitive::MeasureSegments() { notCalled(); }
void COptimisedPrimitive::PaintSegments() { notCalled(); }
void CQuadric::Initialise(const C3DVector&, const C3DVector&, float) { notCalled(); }
namespace std {
template<> CCountedPointer<CVertexPairContraction>& map<pair<long,long>,CCountedPointer<CVertexPairContraction> >::operator[](const pair<long,long>&)
{
    notCalled();
    static CCountedPointer<CVertexPairContraction> none;
    return none;
}
template<> CContractionReference& map<unsigned long,CContractionReference>::operator[](const unsigned long&)
{
    notCalled();
    static CContractionReference none;
    return none;
}
}
typedef std::map<std::pair<long,long>,CCountedPointer<CVertexPairContraction> > PairMap;
typedef std::map<unsigned long,CContractionReference> ReferenceMap;
CCountedPointer<CVertexPairContraction>& (PairMap::*emitPairMap)(const std::pair<long,long>&) = &PairMap::operator[];
CContractionReference& (ReferenceMap::*emitReferenceMap)(const unsigned long&) = &ReferenceMap::operator[];
static unsigned scenario, accepted, rejected;
namespace {
typedef COptimisedPrimitive Mesh;
typedef void (Mesh::*Find)();
typedef bool (Mesh::*Join)(unsigned long,unsigned long);
typedef CArray<COptimisedVertex> Mesh::*VertexField;
typedef CArray<CUniqueVertex> Mesh::*UniqueField;
typedef CArray<COptimisedFace> Mesh::*FaceField;
typedef CArray<COptimisedEdge> Mesh::*EdgeField;
struct Access {
    Find find;
    Join join;
    VertexField vertices;
    UniqueField unique;
    FaceField faces;
    EdgeField edges;
} access;
template<Find f, Join j, VertexField v, UniqueField u, FaceField a, EdgeField e> struct Bind {
    Bind() {
        access.find=f; access.join=j;
        access.vertices=v; access.unique=u; access.faces=a; access.edges=e;
    }
    static Bind instance;
};
template<Find f, Join j, VertexField v, UniqueField u, FaceField a, EdgeField e>
Bind<f,j,v,u,a,e> Bind<f,j,v,u,a,e>::instance;
template struct Bind<&Mesh::FindAdjacentFaces,&Mesh::JoinAdjacentFaces,&Mesh::Vertices,
                     &Mesh::UniqueVertices,&Mesh::Faces,&Mesh::Edges>;
void exercise(Mesh& mesh)
{
    CArray<COptimisedVertex>& Vertices = mesh.*access.vertices;
    CArray<CUniqueVertex>& UniqueVertices = mesh.*access.unique;
    CArray<COptimisedFace>& Faces = mesh.*access.faces;
    CArray<COptimisedEdge>& Edges = mesh.*access.edges;
    unsigned count = scenario < 2 ? scenario : 2;
    TestArrayStorage<COptimisedVertex>::initialise(Vertices,4,4);
    TestArrayStorage<CUniqueVertex>::initialise(UniqueVertices,4,4);
    TestArrayStorage<COptimisedFace>::initialise(Faces,count,2);
    TestArrayStorage<COptimisedEdge>::initialise(Edges,1,4);
    Edges[0].FaceA = 0xBAD;
    float y = (scenario & 4) ? 1.0f : -1.0f;
    float z = (float)((scenario >> 6) % 12) * 0.028f;
    Vertices[0].Position = C3DVector(0,0,0);
    Vertices[1].Position = C3DVector(1,0,0);
    Vertices[2].Position = C3DVector(0,1,0);
    Vertices[3].Position = C3DVector(0,y,z);
    unsigned long triangles[2][3] = {{0,1,2},{1,0,3}};
    bool correctWinding = !(scenario & 8);
    if (!correctWinding) { triangles[1][0] = 0; triangles[1][1] = 1; }
    bool occupied = (scenario & 16) != 0;
    bool duplicate = (scenario & 32) != 0;
    if (duplicate) triangles[1][2] = 2;
    for (unsigned i = 0; i < count; ++i) {
        for (unsigned j = 0; j < 3; ++j) {
            unsigned long v = triangles[i][j];
            Faces[i].VertexIndices[j] = Faces[i].UniqueVertexIndices[j] = v;
            Faces[i].Edges[j] = occupied && !i && !j ? 77 : -1;
            UniqueVertices[v].FaceList.AddIndex(i);
        }
    }
    (mesh.*access.find)();
    double dot = -y / sqrt((double)y*y + (double)z*z);
    bool joined = count == 2 && correctWinding && !duplicate && !occupied && dot > -0.99;
    assert(Edges.size() == unsigned(joined));
    if (joined) {
        ++accepted;
        assert(Edges[0].FaceA == 0 && Edges[0].FaceB == 1);
        assert(Edges[0].UniqueVertex1 == 0 && Edges[0].UniqueVertex2 == 1);
    } else ++rejected;
    for (unsigned i = 0; i < count; ++i)
        for (unsigned j = 0; j < 3; ++j) {
            long expected = joined && !j ? long(1-i) : occupied && !i && !j ? 77L : -1L;
            assert(Faces[i].Edges[j] == expected);
        }
}
}
int main()
{
    initialiseLookup();
    CIndexList first;
    first.AddIndex(17);
    CIndexList copy(first);
    CIndexList both=first.GetIntersection(copy);
    assert(both.Begin()!=both.End() && *both.Begin()==17);
    for (scenario = 0; scenario < 1024; ++scenario) {
        COptimisedPrimitive mesh;
        exercise(mesh);
    }
    assert(accepted && rejected);
    printf("1024 meshes, %u joined, %u rejected\n00ac9a60_TEST PASS\n",accepted,rejected);
    return 0;
}
