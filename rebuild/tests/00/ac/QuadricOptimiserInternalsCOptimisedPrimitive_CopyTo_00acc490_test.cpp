#if defined(FABLE_QUADRIC_TEST_REMOVE) || defined(FABLE_QUADRIC_TEST_REMOVE_TYPE)
#define FABLE_RETAIL_CCHUNKEDFILESUPERCHUNK_SUBCHUNKS_TYPED
#endif
#if defined(FABLE_QUADRIC_TEST_COPY) || defined(FABLE_QUADRIC_TEST_FILL)
#define FABLE_RETAIL_STLP_UNINIT_FALSE_FASTCALL_DECL
#endif
#ifdef FABLE_QUADRIC_TEST_DESTROY
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#endif
#ifdef FABLE_QUADRIC_TEST_OWNER
#define FABLE_RETAIL_C3DMESHFILEGROUPCHUNK_ACCESSORS
#define FABLE_RETAIL_STLP_PASS22_FLARE_ABI
#endif
#if defined(FABLE_QUADRIC_TEST_DELETE_GROUP) || defined(FABLE_QUADRIC_TEST_DELETE_VERTICES) || defined(FABLE_QUADRIC_TEST_DELETE_TRIANGLES)
#define FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY
#endif
#include <cassert>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_C3DVERTEXBLEND2_GETTERS
#define FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY
#define FABLE_RETAIL_CCHUNKEDFILECHUNK_GETCHUNKTYPE
#define FABLE_RETAIL_CHUNK_READER_PASS29
#define FABLE_RETAIL_QUADRIC_COPY_TO_PASS30
#define FABLE_RETAIL_STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_TO2D
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CARRAY_ORIGINAL_AT_VECTOR_INDEX_PASS22
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_SET
#define FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL
#define FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE_FASTCALL
#define FABLE_RETAIL_STLP_MALLOC_ALLOC_ALLOCATE
#define FABLE_RETAIL_STLP_MALLOC_ALLOC_DEALLOCATE
#define FABLE_RETAIL_CCHUNKEDFILECHUNK
#define FABLE_RETAIL_CCHUNKEDFILESUPERCHUNK
#define FABLE_RETAIL_CCHUNKEDFILESUPERCHUNK_ADDSUBCHUNK
#define FABLE_RETAIL_C3DMESHFILEPRIMITIVECHUNK
#define FABLE_RETAIL_C3DMESHFILEGROUPCHUNK
#define FABLE_RETAIL_C3DMESHFILETRIANGLESCHUNK
#define FABLE_RETAIL_C3DMESHFILEVERTICESCHUNK
#define FABLE_RETAIL_C3DMESHFILEVERTICESCHUNK_CTOR
#define FABLE_RETAIL_C3DTRIANGLE2_SETVERTEXINDEX
#define FABLE_RETAIL_C3DPRIMITIVE2_LOADER
#define FABLE_RETAIL_QUADRIC_CUNIQUEVERTEX
#define FABLE_RETAIL_QUADRIC_COPTIMISEDVERTEX_GROUPS
#define FABLE_RETAIL_QUADRIC_COPTIMISEDFACE
#define FABLE_RETAIL_QUADRIC_FACE_FOLD_PASS27
#define FABLE_RETAIL_QUADRIC_COPTIMISEDEDGE
#define FABLE_RETAIL_QUADRIC_CVERTEXPAIRCONTRACTION
#define FABLE_RETAIL_QUADRIC_COPTIMISEDPRIMITIVE
#define FABLE_RETAIL_QUADRIC_COPTIMISEDPRIMITIVE_CTOR
#include "engine/C2DVector.h"
#include "engine/QuadricOptimiserTypes.h"
#include "engine/COptimisedPrimitive.h"
#include "engine/C3DMeshFilePrimitiveChunk.h"
#include "engine/C3DMeshFileVerticesChunk.h"
#include "engine/C3DMeshFileGroupChunk.h"
#include "engine/C3DMeshFileTrianglesChunk.h"

using namespace QuadricOptimiserInternals;
static int seed, mask, bone, activeVertices, triangles, groupCount, created, destroyed;
static int adds, removes, detachments, limits, material, groups[5], groupWeights[5];
static unsigned expectedIndices[4], corners[2][3];
static bool used[4];
static CCountedPointer<CChunkedFileChunk> saved[12];
static C3DMeshFilePrimitiveChunk* output;
static C3DMeshFilePrimitiveChunk* oldParent;
static CCountedPointer<CChunkedFileChunk> preserved;

CBaseClass::CBaseClass() {}
CBaseClass::~CBaseClass() {}
CBaseClassNonCopyable::CBaseClassNonCopyable() {}
CBaseClassNonCopyable::~CBaseClassNonCopyable() {}
CCharString::CCharString():PStringData(0) {}
CCharString::~CCharString() {}
CChunkedFileChunk::CChunkedFileChunk(const char* type):Parent(0) {
    std::strcpy(ChunkType, type);
}
CChunkedFileChunk::~CChunkedFileChunk() { ++destroyed; }
int CChunkedFileChunk::IsSuperChunk() const { return 0; }
int CChunkedFileChunk::IsUnknownType() const { return 0; }
CChunkedFileSuperChunk* CChunkedFileChunk::GetAsSuperChunk() { return 0; }
const CChunkedFileSuperChunk* CChunkedFileChunk::GetAsSuperChunk() const { return 0; }
CChunkedFileChunk* CChunkedFileChunk::InitNewInstance(CChunkedFileChunk*) const { std::abort(); return 0; }
CChunkedFileSuperChunk::CChunkedFileSuperChunk(const char* type):CChunkedFileChunk(type) {}
CChunkedFileSuperChunk::~CChunkedFileSuperChunk() {}
int CChunkedFileSuperChunk::IsSuperChunk() const { return 1; }
CChunkedFileSuperChunk* CChunkedFileSuperChunk::GetAsSuperChunk() { return this; }
const CChunkedFileSuperChunk* CChunkedFileSuperChunk::GetAsSuperChunk() const { return this; }
CChunkedFileChunk* CChunkedFileSuperChunk::InitNewInstance(CChunkedFileChunk*) const { std::abort(); return 0; }
C3DMeshFileVerticesChunk::C3DMeshFileVerticesChunk():CChunkedFileChunk("VERT") { ++created; }
C3DMeshFileVerticesChunk::~C3DMeshFileVerticesChunk() {}
C3DMeshFileTrianglesChunk::C3DMeshFileTrianglesChunk():CChunkedFileSuperChunk("TRIS") { ++created; }
C3DMeshFileTrianglesChunk::~C3DMeshFileTrianglesChunk() {}
C3DMeshFileGroupChunk::C3DMeshFileGroupChunk():CChunkedFileSuperChunk("VGRP"),BoneIndex(-1) { ++created; }
C3DMeshFileGroupChunk::~C3DMeshFileGroupChunk() {}
C3DMeshFilePrimitiveChunk::C3DMeshFilePrimitiveChunk():CChunkedFileSuperChunk("PRIM") {}
const CCharString CChunkedFileChunk::GetChunkDescription() const { std::abort(); return CCharString(); }
const CCharString CChunkedFileChunk::GetChunkInfo() const { std::abort(); return CCharString(); }
const CCharString C3DMeshFileTrianglesChunk::GetChunkDescription() const { std::abort(); return CCharString(); }
const CCharString C3DMeshFileGroupChunk::GetChunkDescription() const { std::abort(); return CCharString(); }
const CCharString C3DMeshFileGroupChunk::GetChunkInfo() const { std::abort(); return CCharString(); }
const CCharString C3DMeshFileVerticesChunk::GetChunkDescription() const { std::abort(); return CCharString(); }
const CCharString C3DMeshFileVerticesChunk::GetChunkInfo() const { std::abort(); return CCharString(); }
const CCharString C3DMeshFilePrimitiveChunk::GetChunkDescription() const { std::abort(); return CCharString(); }
void CChunkedFileSuperChunk::ReadFromFile(CDataInputStream&, unsigned long, CChunkedFileLoader&) { std::abort(); }
void CChunkedFileSuperChunk::WriteToFile(CDataOutputStream&, CChunkedFileSaver&) const { std::abort(); }
void C3DMeshFileTrianglesChunk::ReadFromFile(CDataInputStream&, unsigned long, CChunkedFileLoader&) { std::abort(); }
void C3DMeshFileTrianglesChunk::WriteToFile(CDataOutputStream&, CChunkedFileSaver&) const { std::abort(); }
CChunkedFileChunk* C3DMeshFileTrianglesChunk::CreateNewInstance() const { std::abort(); return 0; }
void C3DMeshFileGroupChunk::ReadFromFile(CDataInputStream&, unsigned long, CChunkedFileLoader&) { std::abort(); }
void C3DMeshFileGroupChunk::WriteToFile(CDataOutputStream&, CChunkedFileSaver&) const { std::abort(); }
CChunkedFileChunk* C3DMeshFileGroupChunk::CreateNewInstance() const { std::abort(); return 0; }
void C3DMeshFileVerticesChunk::ReadFromFile(CDataInputStream&, unsigned long, CChunkedFileLoader&) { std::abort(); }
void C3DMeshFileVerticesChunk::WriteToFile(CDataOutputStream&, CChunkedFileSaver&) const { std::abort(); }
CChunkedFileChunk* C3DMeshFileVerticesChunk::CreateNewInstance() const { std::abort(); return 0; }
void C3DMeshFilePrimitiveChunk::ReadFromFile(CDataInputStream&, unsigned long, CChunkedFileLoader&) { std::abort(); }
void C3DMeshFilePrimitiveChunk::WriteToFile(CDataOutputStream&, CChunkedFileSaver&) const { std::abort(); }
CChunkedFileChunk* C3DMeshFilePrimitiveChunk::CreateNewInstance() const { std::abort(); return 0; }
#ifdef FABLE_QUADRIC_TEST_OWNER
typedef CCountedPointer<C3DMeshFileGroupChunk> GroupPtr;
#if defined(FABLE_QUADRIC_TEST_REMOVE) || defined(FABLE_QUADRIC_TEST_REMOVE_TYPE)
typedef CCountedPointer<CChunkedFileChunk> ChunkPtr;
void CChunkedFileSuperChunk::AddSubChunk(const ChunkPtr& child) {
    child->SetParent(this);
    SubChunks.push_back(child);
}
static const CArray<ChunkPtr>* observed;
unsigned long CChunkedFileSuperChunk::CountSubChunksOfType(const char* type) const {
    observed=&SubChunks;
    unsigned long count=0;
    for(unsigned i=0;i<SubChunks.size();++i) {
        if(!std::strcmp(SubChunks[i]->GetChunkType(),type)) ++count;
    }
    return count;
}
template std::vector<ChunkPtr>::iterator std::vector<ChunkPtr>::erase(std::vector<ChunkPtr>::iterator);
#ifdef FABLE_QUADRIC_TEST_REMOVE_TYPE
int main() {
    for(unsigned n=0;n<9;++n) for(unsigned pattern=0;pattern<16;++pattern)
        for(unsigned match=0;match<3;++match) {
            C3DMeshFileGroupChunk parent;
            ChunkPtr children[8];
            unsigned expected=0;
            const char* target=match==0?"VGRP":match==1?"VERT":"MISS";
            for(unsigned i=0;i<n;++i) {
                children[i]=(pattern & (1u<<(i%4))) ? ChunkPtr(new C3DMeshFileGroupChunk) : ChunkPtr(new C3DMeshFileVerticesChunk);
                parent.AddSubChunk(children[i]);
                if(std::strcmp(children[i]->GetChunkType(),target)!=0) ++expected;
            }
            parent.RemoveSubChunksOfType(target);
            assert(parent.CountSubChunksOfType(target)==0 && observed->size()==expected);
            unsigned next=0;
            for(unsigned i=0;i<n;++i) {
                bool keep=std::strcmp(children[i]->GetChunkType(),target)!=0;
                assert(children[i]->GetParent()==(keep?&parent:0));
                assert(children[i].GetReferenceCount()==unsigned(keep?2:1));
                if(keep) { assert((*observed)[next].Get()==children[i].Get()); ++next; }
            }
        }
    std::puts("00aa82c0_TEST PASS"); return 0;
}
#else
int main() {
    for (unsigned n=0; n<9; ++n) for(unsigned wanted=0; wanted<5; ++wanted)
        for(unsigned offset=0; offset<4; ++offset) {
            C3DMeshFileGroupChunk parent;
            ChunkPtr children[5];
            for(unsigned k=0;k<5;++k) children[k]=ChunkPtr(new C3DMeshFileGroupChunk);
            unsigned first=n;
            for(unsigned i=0;i<n;++i) {
                unsigned key=(i+offset)%4;
                parent.AddSubChunk(children[key]);
                if (key==wanted && first==n) first=i;
            }
            unsigned before=children[wanted].GetReferenceCount();
            parent.RemoveSubChunk(children[wanted]);
            assert(parent.CountSubChunksOfType("VGRP")==n-(first<n) && children[wanted]->GetParent()==0);
            assert(children[wanted].GetReferenceCount()==before-(first<n));
            for(unsigned j=0;j<observed->size();++j) {
                unsigned index=j+(j>=first);
                assert((*observed)[j].Get()==children[(index+offset)%4].Get());
            }
        }
    std::puts("00aa8280_TEST PASS"); return 0;
}
#endif
#endif
#if defined(FABLE_QUADRIC_TEST_DELETE_GROUP)
int main() {
    typedef CCountedPointer<C3DMeshFileGroupChunk> Ptr;
    for (int n=0; n<256; ++n) {
        Ptr::DeleteData(0);
        const int before=destroyed;
        Ptr object(new C3DMeshFileGroupChunk);
        { Ptr copy(object); assert(copy.Get()==object.Get() && copy.GetReferenceCount()==2); }
        assert(object.GetReferenceCount()==1 && destroyed==before);
        object=Ptr();
        assert(destroyed==before+1);
    }
    std::puts("00acf3b0_TEST PASS"); return 0;
}
#endif
#if defined(FABLE_QUADRIC_TEST_DELETE_VERTICES)
int main() {
    typedef CCountedPointer<C3DMeshFileVerticesChunk> Ptr;
    for (int n=0; n<256; ++n) {
        Ptr::DeleteData(0);
        const int before=destroyed;
        Ptr object(new C3DMeshFileVerticesChunk);
        { Ptr copy(object); assert(copy.Get()==object.Get() && copy.GetReferenceCount()==2); }
        assert(object.GetReferenceCount()==1 && destroyed==before);
        object=Ptr();
        assert(destroyed==before+1);
    }
    std::puts("00acf420_TEST PASS"); return 0;
}
#endif
#if defined(FABLE_QUADRIC_TEST_DELETE_TRIANGLES)
int main() {
    typedef CCountedPointer<C3DMeshFileTrianglesChunk> Ptr;
    for (int n=0; n<256; ++n) {
        Ptr::DeleteData(0);
        const int before=destroyed;
        Ptr object(new C3DMeshFileTrianglesChunk);
        { Ptr copy(object); assert(copy.Get()==object.Get() && copy.GetReferenceCount()==2); }
        assert(object.GetReferenceCount()==1 && destroyed==before);
        object=Ptr();
        assert(destroyed==before+1);
    }
    std::puts("00acf430_TEST PASS"); return 0;
}
#endif
#if defined(FABLE_QUADRIC_TEST_SET_BONE)
long C3DMeshFileGroupChunk::GetBoneIndex() const { return BoneIndex; }
int main() {
    C3DMeshFileGroupChunk group;
    for(long n=-512; n<512; ++n) {
        group.SetBoneIndex(n);
        assert(group.GetBoneIndex()==n);
    }
    std::puts("00ab9f70_TEST PASS"); return 0;
}
#endif
#if defined(FABLE_QUADRIC_TEST_DESTROY)
// The other arrays owned by these real chunk classes also need their element destructors.
namespace std {
template<class T> static void destroyChunkElements(T* first, T* last) {
    for (; first != last; ++first) first->~T();
}
template<> void FABLE_FASTCALL __destroy_aux<C3DVertex2*>(C3DVertex2* first, C3DVertex2* last, const __false_type&) {
    destroyChunkElements(first, last);
}
template<> void FABLE_FASTCALL __destroy_aux<C3DVertexBlend2*>(C3DVertexBlend2* first, C3DVertexBlend2* last, const __false_type&) {
    destroyChunkElements(first, last);
}
template<> void FABLE_FASTCALL __destroy_aux<C3DTriangle2*>(C3DTriangle2* first, C3DTriangle2* last, const __false_type&) {
    destroyChunkElements(first, last);
}
}
int main() {
    for(int count=0; count<=16; ++count) for(int phase=0;phase<8;++phase) {
        int before=destroyed;
        GroupPtr empty;
        GroupPtr key(new C3DMeshFileGroupChunk);
        GroupPtr source[16];
        int live=0;
        for(int i=0;i<count;++i) {
            if ((i+phase)%3) { source[i]=key; ++live; }
        }
        GroupPtr* storage=static_cast<GroupPtr*>(::operator new(sizeof(GroupPtr)*17));
        for(int i=0;i<count;++i) new(storage+i) GroupPtr(source[i]);
        assert(key.GetReferenceCount()==unsigned(1+2*live));
        std::__destroy_aux(storage,storage+count,std::__false_type());
        ::operator delete(storage);
        assert(key.GetReferenceCount()==unsigned(1+live) && destroyed==before);
        for(int i=0;i<count;++i)source[i]=GroupPtr();
        key=GroupPtr(); assert(destroyed==before+1);
    }
    std::puts("00ad3830_TEST PASS"); return 0;
}
#endif
#if defined(FABLE_QUADRIC_TEST_COPY)
int main() {
    for(int count=0; count<=16; ++count) for(int phase=0;phase<8;++phase) {
        int before=destroyed;
        GroupPtr empty;
        GroupPtr key(new C3DMeshFileGroupChunk);
        GroupPtr source[16];
        int live=0;
        for(int i=0;i<count;++i) {
            if ((i+phase)%3) { source[i]=key; ++live; }
        }
        GroupPtr* storage=static_cast<GroupPtr*>(::operator new(sizeof(GroupPtr)*17));
        GroupPtr* end=std::__uninitialized_copy(source,source+count,storage,std::__false_type());
        assert(end==storage+count && key.GetReferenceCount()==unsigned(1+2*live));
        for(int i=0;i<count;++i){ assert(storage[i].Get()==source[i].Get()); storage[i].~GroupPtr(); }
        ::operator delete(storage);
        assert(key.GetReferenceCount()==unsigned(1+live) && destroyed==before);
        for(int i=0;i<count;++i)source[i]=GroupPtr();
        key=GroupPtr(); assert(destroyed==before+1);
    }
    std::puts("00ad1740_TEST PASS"); return 0;
}
#endif
#if defined(FABLE_QUADRIC_TEST_FILL)
int main() {
    for(int count=0; count<=16; ++count) for(int phase=0;phase<8;++phase) {
        int before=destroyed;
        GroupPtr empty;
        GroupPtr key(new C3DMeshFileGroupChunk);
        GroupPtr source[16];
        int live=0;
        for(int i=0;i<count;++i) {
            if ((i+phase)%3) { source[i]=key; ++live; }
        }
        GroupPtr* storage=static_cast<GroupPtr*>(::operator new(sizeof(GroupPtr)*17));
        const GroupPtr& value=(phase%2 ? key : empty);
        GroupPtr* end=std::__uninitialized_fill_n(storage,unsigned(count),value,std::__false_type());
        assert(end==storage+count && key.GetReferenceCount()==unsigned(1+live+(phase%2?count:0)));
        for(int i=0;i<count;++i){ assert(storage[i].Get()==value.Get()); storage[i].~GroupPtr(); }
        ::operator delete(storage);
        assert(key.GetReferenceCount()==unsigned(1+live) && destroyed==before);
        for(int i=0;i<count;++i)source[i]=GroupPtr();
        key=GroupPtr(); assert(destroyed==before+1);
    }
    std::puts("00ad1780_TEST PASS"); return 0;
}
#endif
#if defined(FABLE_QUADRIC_TEST_OVERFLOW)
template<> void std::vector<GroupPtr>::_M_insert_overflow(GroupPtr*,const GroupPtr&,const std::__false_type&,unsigned int,bool);
class GroupVector : public std::vector<GroupPtr> {
public:
    void Insert(unsigned pos, const GroupPtr& item, unsigned n) {
        _M_insert_overflow(begin()+pos,item,std::__false_type(),n,pos==size());
    }
};
int main() {
    for(unsigned old=0; old<8; ++old) for(unsigned pos=0;pos<=old;++pos) for(unsigned n=1;n<6;++n) {
        GroupPtr first(new C3DMeshFileGroupChunk), second(new C3DMeshFileGroupChunk);
        {
            GroupVector values;
            for(unsigned i=0;i<old;++i) values.push_back(first);
            values.Insert(pos,second,n); assert(values.size()==old+n);
            for(unsigned i=0;i<old+n;++i) assert(values[i].Get()==((i>=pos && i<pos+n)?second.Get():first.Get()));
            assert(first.GetReferenceCount()==old+1 && second.GetReferenceCount()==n+1);
        }
        assert(first.GetReferenceCount()==1 && second.GetReferenceCount()==1);
    }
    std::puts("00ad69b0_TEST PASS"); return 0;
}
#endif
#else
namespace std {
// Each fixture map contains at most one weight. The inserted node is the root.
template<> void __cdecl _Rb_global<bool>::_Rebalance(_Rb_tree_node_base* node, _Rb_tree_node_base*& root) {
    assert(node == root);
    node->_M_color = true;
}
}
CUniqueVertex::~CUniqueVertex() {}
COptimisedVertex::COptimisedVertex():Exists(false),UniqueIndex(0),OutputIndex(99) {}
COptimisedVertex::COptimisedVertex(const COptimisedVertex& other)
    : Position(other.Position),Normal(other.Normal),TextureCoord(other.TextureCoord),Exists(false),
      UniqueIndex(other.UniqueIndex),OutputIndex(99) { assert(other.Groups.size() == 0); }
COptimisedVertex::~COptimisedVertex() {}
COptimisedPrimitive::COptimisedPrimitive(C3DMeshFilePrimitiveChunk&) {
    MaterialIndex = seed - 7;
    Parameters.MaximumBonesPerVertex = 3;
    for (unsigned v=0; v<4; ++v) {
        COptimisedVertex vertex;
        vertex.UniqueIndex = v;
        vertex.Position = C3DVector(float(v),float(seed),float(v+seed));
        vertex.Normal = C3DVector(0,1,0);
        vertex.TextureCoord = C3DVector(float(v),0.5f,12);
        Vertices.push_back(vertex);
    }
    for (unsigned v=0; v<4; ++v)
        if ((v+seed)%3) Vertices[v].Groups.insert(std::map<unsigned long,float>::value_type((v+bone)%4, float(v+1)/8));
    for (unsigned f=0; f<2; ++f) {
        COptimisedFace face;
        face.Exists = (mask & (1<<f)) != 0;
        for (unsigned i=0; i<3; ++i) face.VertexIndices[i] = corners[f][i];
        Faces.push_back(face);
    }
    if (preserved.Get()) SubChunksToKeep.push_back(preserved);
}
void C3DMeshFilePrimitiveChunk::SetMaterialIndex(long value) {
    assert(this == output); material = value;
}
void CChunkedFileSuperChunk::RemoveSubChunksOfType(const char* name) {
    static const char* types[]={"VERT","VGRP","TRIS"};
    assert(this==output && removes<3 && std::strcmp(types[removes],name)==0);
    ++removes;
}
void CChunkedFileSuperChunk::RemoveSubChunk(const CCountedPointer<CChunkedFileChunk>& p) {
    assert(this==oldParent && p.Get()==preserved.Get() && p->GetParent()==this);
    p->SetParent(0); ++detachments;
}
void CChunkedFileSuperChunk::AddSubChunk(const CCountedPointer<CChunkedFileChunk>& p) {
    if(this==oldParent) { p->SetParent(this); return; }
    assert(this==output && adds<12 && p.Get() && !p->GetParent()); p->SetParent(this);
    saved[adds++]=p;
}
void C3DMeshFileVerticesChunk::AddVertex(const C3DVertex2& vertex) {
    unsigned v=unsigned(vertex.Position.X);
    assert(v<4 && used[v] && expectedIndices[v]==unsigned(activeVertices));
    assert(vertex.Position.Y==seed && vertex.Position.Z==v+seed);
    assert(vertex.Normal.X==0 && vertex.Normal.Y==1 && vertex.Normal.Z==0);
    assert(vertex.U==v && vertex.V==0.5f); ++activeVertices;
}
void C3DMeshFileGroupChunk::SetBoneIndex(long index) {
    assert(index==groupCount); ++groupCount; BoneIndex=index;
}
void C3DMeshFileGroupChunk::AddVertex(const C3DVertexBlend2& weight) {
    unsigned v=0; while(v<4 && (!used[v] || expectedIndices[v]!=weight.GetVertexIndex())) ++v;
    assert(v<4 && (v+seed)%3 && BoneIndex==long((v+bone)%4));
    assert(weight.GetBlendValue()==float(v+1)/8); ++groupWeights[BoneIndex];
}
void C3DMeshFileTrianglesChunk::AddTriangle(const C3DTriangle2& triangle) {
    unsigned f=(mask&1)?triangles:1;
    assert(f<2 && (mask & (1<<f)));
    for(unsigned i=0;i<3;++i) assert(triangle.GetVertexIndex(i)==expectedIndices[corners[f][i]]);
    ++triangles;
}
void COptimisedVertex::LimitGroupCount(unsigned long max) {
    assert(max==3 && Exists && used[UniqueIndex] && OutputIndex==expectedIndices[UniqueIndex]); ++limits;
}
int main() {
    int cases=0;
    for(seed=0;seed<16;++seed) for(mask=0;mask<4;++mask) for(bone=0;bone<4;++bone) for(int keep=0;keep<3;++keep) {
        C3DMeshFilePrimitiveChunk destination, old;
        output=&destination; oldParent=&old;
        activeVertices=triangles=groupCount=adds=removes=detachments=limits=created=destroyed=0;
        material=99; std::memset(used,0,sizeof(used)); std::memset(groups,0,sizeof(groups)); std::memset(groupWeights,0,sizeof(groupWeights));
        for(unsigned f=0;f<2;++f) for(unsigned i=0;i<3;++i) {
            corners[f][i]=(f+seed+i*(1+seed%3))%4;
            if(mask&(1<<f)) used[corners[f][i]]=true;
        }
        unsigned count=0;int nGroups=0;
        for(unsigned v=0;v<4;++v) if(used[v]) {
            expectedIndices[v]=count++;
            if((v+seed)%3) { int g=(v+bone)%4; ++groups[g]; if(nGroups<=g)nGroups=g+1; }
        }
        if(keep) { preserved=CCountedPointer<CChunkedFileChunk>(new C3DMeshFileVerticesChunk); if(keep==2)old.AddSubChunk(preserved); }
        {
            COptimisedPrimitive source(destination);
            source.CopyTo(destination);
            assert(material==seed-7 && activeVertices==int(count) && limits==int(count));
            assert(triangles==(mask&1)+((mask>>1)&1) && groupCount==nGroups && removes==3);
            assert(adds==nGroups+2+(keep!=0) && detachments==(keep==2));
            assert(!std::strcmp(saved[0]->GetChunkType(),"VERT") && !std::strcmp(saved[nGroups+1]->GetChunkType(),"TRIS"));
            for(int g=0;g<nGroups;++g) { assert(!std::strcmp(saved[g+1]->GetChunkType(),"VGRP")); assert(groups[g]==groupWeights[g]); }
            if(keep) assert(saved[adds-1].Get()==preserved.Get() && preserved->GetParent()==output);
        }
        for(int i=0;i<adds;++i)saved[i]=CCountedPointer<CChunkedFileChunk>();
        preserved=CCountedPointer<CChunkedFileChunk>();
        assert(created==destroyed); ++cases;
    }
    assert(cases==768); std::puts("00acc490_TEST PASS"); return 0;
}

#endif
