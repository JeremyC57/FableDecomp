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
int main() {
    assert(sizeof(Mesh)==24 && sizeof(CEngineTextureMorph)==20 && sizeof(CCompositeBlendDesc)==16);
    for(unsigned sample=0;sample<8192;++sample) {
        unsigned n=sample%6;unsigned seed=sample*7+1;Mesh extra;make(extra,seed+10);
#if 3==0
        unsigned storage[3];Morphs* result=new(storage) Morphs(extra.second.morphs);
        checkMorphs(*result,seed+10);independent(*result,extra.second.morphs);release(*result);
#elif 3==1 || 3==2
        Mesh src[6];Mesh dest[6];for(unsigned j=0;j<n;++j)make(src[j],seed+j);
#if 3==1
        Mesh* finish=std::__uninitialized_copy(src,src+n,dest,std::__false_type());
#else
        Mesh* finish=std::__uninitialized_fill_n(dest,n,extra,std::__false_type());
#endif
        assert(finish==dest+n);
        for(unsigned j=0;j<n;++j){
            checkMesh(dest[j],3==1?seed+j:seed+10);
            independent(dest[j].second.morphs,3==1?src[j].second.morphs:extra.second.morphs);
            if(3==2 && j)independent(dest[j].second.morphs,dest[j-1].second.morphs);
            release(src[j].second.morphs);
        }
        for(unsigned j=0;j<n;++j)release(dest[j].second.morphs);
#else
        Meshes v;allocate<Mesh>(v,n);for(unsigned j=0;j<n;++j)make(v.first[j],seed+j);
        unsigned where=(sample/6)%(n+1);unsigned count=(sample/42)%4+1;unsigned alias=(sample/168)%(n+1);
        unsigned insertSeed=alias==n?seed+10:seed+alias;
        v.insert(where,alias==n?extra:v.first[alias],count);
        assert(unsigned(v.last-v.first)==n+count && unsigned(v.end-v.first)==n+(n<count?count:n));
        for(unsigned j=0;j<n+count;++j){
            checkMesh(v.first[j],j<where?seed+j:j<where+count?insertSeed:seed+j-count);
            if(j>=where && j<where+count && alias==n)independent(v.first[j].second.morphs,extra.second.morphs);
            if(j>where && j<where+count)independent(v.first[j].second.morphs,v.first[j-1].second.morphs);
        }
        for(unsigned j=0;j<n+count;++j)release(v.first[j].second.morphs);
        free(v.first);
#endif
        release(extra.second.morphs);
    }
    puts("00709d60_TEST PASS 8192 nested vector inputs");
}
