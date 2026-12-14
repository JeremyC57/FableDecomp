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

#include "engine/CEnginePrimitiveThemeChannelDesc.h"
#include "engine/EEngineInterpolationSet.h"
#include "engine/EEnginePrimitiveType.h"
#include <cstring>
class CRGBColour { public: unsigned char b,g,r,a; };
class C3DAnimationInterpolator {};
class C3DPositionInterpolator {};
class C3DOrientationInterpolator {};
class CCharString {};
namespace std {
template<class K> struct less {};
template<class K, class C=less<K>, class A=allocator<K> > class set {
public:
    unsigned words[3];
    set() {}
    set(const set& s);
};
}
typedef std::set<CCharString> Hidden;
static C3DAnimationInterpolator anim;
static C3DPositionInterpolator pos;
static C3DOrientationInterpolator rot;
static CEnginePrimitiveThemeChannelDesc theme;
static unsigned sample, stage;
static Hidden names;
template<> Hidden::set(const Hidden& other)
{
    assert(&other==&names && stage==1);
    ++stage;
    memcpy(words,other.words,sizeof words);
}
class CEnginePrimitiveAnimatingMesh {
public:
    unsigned data[36];
    CEnginePrimitiveAnimatingMesh(unsigned __int64 uid, unsigned long mesh,
        const C3DAnimationInterpolator& a, const C3DPositionInterpolator& p, const C3DOrientationInterpolator& o,
        float size,bool lit,unsigned char alpha,CRGBColour tint,float fade,EEngineInterpolationSet mode,
        const CEnginePrimitiveThemeChannelDesc& ch,bool bullet);
};
CEnginePrimitiveAnimatingMesh::CEnginePrimitiveAnimatingMesh(unsigned __int64 uid, unsigned long mesh,
        const C3DAnimationInterpolator& a, const C3DPositionInterpolator& p, const C3DOrientationInterpolator& o,
        float size,bool lit,unsigned char alpha,CRGBColour tint,float fade,EEngineInterpolationSet mode,
        const CEnginePrimitiveThemeChannelDesc& ch,bool bullet)
    {
        assert(stage==0 && uid==(0x1029384756000000ui64+sample) && mesh==sample+117);
        assert(&a==&anim && &p==&pos && &o==&rot && &ch==&theme && bullet);
        assert(size==sample/32.0f && fade==sample/8.0f && lit==((sample&1)!=0));
        assert(alpha==sample%256 && tint.b==23 && tint.g==54 && tint.r==142 && tint.a==sample%256);
        assert(mode==int(sample%3));
        ++stage;
        for (unsigned i=0;i<36;++i) data[i]=sample+i;
    }
class CEnginePrimitiveMorphedAnimatingMesh:public CEnginePrimitiveAnimatingMesh {
public:
    Morphs texture;
    unsigned decals[3];
    Hidden hide;
    CEnginePrimitiveMorphedAnimatingMesh(unsigned __int64, unsigned long, const Morphs&,const Hidden&,
        const C3DAnimationInterpolator&, const C3DPositionInterpolator&, const C3DOrientationInterpolator&,
        float,bool,unsigned char,CRGBColour,float,EEngineInterpolationSet,const CEnginePrimitiveThemeChannelDesc&);
};
int main()
{
    for (sample=0;sample<8192;++sample) {
        stage=0;
        Mesh m;
        make(m,sample);
        for (unsigned i=0;i<3;++i) names.words[i]=sample*43+i;
        CRGBColour colour={23,54,142,static_cast<unsigned char>(sample%256)};
        CEnginePrimitiveMorphedAnimatingMesh out(0x1029384756000000ui64+sample,sample+117,m.second.morphs,names,
            anim,pos,rot,sample/32.0f,(sample&1)!=0,colour.a,colour,sample/8.0f,
            static_cast<EEngineInterpolationSet>(sample%3),theme);
        assert(sizeof(out)==0xb4 && stage==2 && out.data[0]==ENGINE_PRIMITIVE_MORPHED_ANIMATING_MESH);
        for (unsigned i=1;i<36;++i) assert(out.data[i]==sample+i);
        for (unsigned j=0;j<3;++j) assert(!out.decals[j] && out.hide.words[j]==names.words[j]);
        checkMorphs(out.texture,sample);
        independent(out.texture,m.second.morphs);
        release(m.second.morphs);
        release(out.texture);
    }
    puts("00709a50_TEST PASS 8192 base forwarding, morph deep copies, decals and hidden material cases");
}
