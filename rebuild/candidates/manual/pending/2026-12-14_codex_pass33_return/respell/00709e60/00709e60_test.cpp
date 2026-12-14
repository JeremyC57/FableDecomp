#define FABLE_TEST_LINK_SUBJECT
#include <cassert>
#include <cstdio>
#include <cstdlib>
#include <new>

namespace std {
struct __false_type {};
template<class T> class allocator {};
template<class T,class A=allocator<T> > class vector {
public:
    T* first; T* last; T* end;
    vector():first(0),last(0),end(0) {}
    vector(const vector&);
    void push_back(const T&);
protected:
    void _M_insert_overflow(T*,const T&,const __false_type&,unsigned,bool);
};
template<class A,class B> struct pair { A first; B second; };
template<class I,class O> O __fastcall __uninitialized_copy(I,I,O,const __false_type&);
template<class I,class N,class V> I __fastcall __uninitialized_fill_n(I,N,const V&,const __false_type&);
}
class CCompositeBlendDesc {public:unsigned value[4];};
class CEngineTextureMorph {public:long original,id; std::vector<CCompositeBlendDesc> blends;};
namespace NGraphicAppearance {class CMeshInfo {public:long Index;float SizeX;unsigned char PrimaryMesh;};}
class CEngineTextureMorphSet {public:std::vector<CEngineTextureMorph> morphs;};
typedef std::pair<NGraphicAppearance::CMeshInfo,CEngineTextureMorphSet> Mesh;
typedef std::vector<CEngineTextureMorph> Morphs;
struct Meshes:std::vector<Mesh>{
    void insert(unsigned where,const Mesh& value,unsigned count) {
        _M_insert_overflow(where?first+where:first,value,std::__false_type(),count,last==(where?first+where:first));
    }
};
template<class T>static void allocate(std::vector<T>& v,unsigned n){
    v.first=n?static_cast<T*>(malloc(n*sizeof(T))):0; v.last=v.end=n?v.first+n:v.first;
}
static unsigned word(unsigned seed,unsigned i,unsigned j,unsigned w) {
    return seed*71693+i*371+j*5751+w*217947;
}
static void make(Mesh& mesh,unsigned seed) {
    mesh.first.Index=seed;mesh.first.SizeX=float(int(seed%61)-30)*0.25f;mesh.first.PrimaryMesh=seed%2;
    Morphs& v=mesh.second.morphs;allocate(v,seed%4);
    for(unsigned i=0;i<seed%4;++i) {
        CEngineTextureMorph& m=v.first[i];m.original=seed*19+i;m.id=seed+i*11;
        allocate(m.blends,(seed+i)%4);
        for(unsigned j=0;j<(seed+i)%4;++j)for(unsigned w=0;w<4;++w)m.blends.first[j].value[w]=word(seed,i,j,w);
    }
}
static void checkMorphs(const Morphs& v,unsigned seed) {
    assert(unsigned(v.last-v.first)==seed%4 && v.last==v.end);
    for(unsigned i=0;i<seed%4;++i) {
        const CEngineTextureMorph& m=v.first[i];assert(m.original==long(seed*19+i) && m.id==long(seed+i*11));
        assert(unsigned(m.blends.last-m.blends.first)==(seed+i)%4 && m.blends.end==m.blends.last);
        for(unsigned j=0;j<(seed+i)%4;++j)for(unsigned w=0;w<4;++w)assert(m.blends.first[j].value[w]==word(seed,i,j,w));
    }
}
static void checkMesh(const Mesh& mesh,unsigned seed) {
    assert(mesh.first.Index==long(seed) && mesh.first.SizeX==float(int(seed%61)-30)*0.25f && mesh.first.PrimaryMesh==seed%2);
    checkMorphs(mesh.second.morphs,seed);
}
static void release(Morphs& v) {
    for(CEngineTextureMorph* i=v.first;i!=v.last;++i)free(i->blends.first);
    free(v.first);
}
static void independent(const Morphs& a,const Morphs& b) {
    if(a.first==a.last)return;
    assert(a.first!=b.first);
    for(unsigned i=0;i<unsigned(a.last-a.first);++i)
        if(a.first[i].blends.last!=a.first[i].blends.first)assert(a.first[i].blends.first!=b.first[i].blends.first);
}

int main()
{
    for (unsigned seed=0; seed!=8192; ++seed) {
        Meshes v;
        const unsigned n = seed%7;
        bool full = (seed&1)!=0;
        allocate<Mesh>(v,n+(full?0:3));
        if (!full) v.last -= 3;
        for (unsigned i=0;i<n;++i) make(v.first[i],seed+4*i);
        Mesh extra;
        make(extra,seed+729);
        bool alias = n && (seed&2);
        const Mesh& source = alias ? v.first[0] : extra;
        Mesh* start = v.first;
        v.push_back(source);
        assert((v.first!=start)==full);
        assert(unsigned(v.last-v.first)==n+1 && v.last<=v.end);
        for (unsigned i=0;i<n;++i) checkMesh(v.first[i],seed+4*i);
        checkMesh(v.first[n],alias ? seed : seed+729);
        independent(v.first[n].second.morphs,(alias ? v.first[0] : extra).second.morphs);
        checkMesh(extra,seed+729);
        release(extra.second.morphs);
        for (Mesh* m=v.first;m!=v.last;++m) release(m->second.morphs);
        free(v.first);
    }
    puts("00709e60_TEST PASS 8192 spare, growth and self-referencing mesh append cases");
}
