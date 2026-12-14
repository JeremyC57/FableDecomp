#ifndef FABLE_MAP_MODEL_ONLY
#define FABLE_TEST_LINK_SUBJECT
#endif
#ifdef FABLE_TEST_LINK_SUBJECT
// Exercise the real world-map builder with a small world and an independent visibility oracle.
#include <cstdio>
#include <cstdlib>
#include <cstring>

template<class T> struct Vector { T *first, *last, *end; };
struct TreeNode { unsigned color; TreeNode *parent, *left, *right; long key; };
struct Tree { TreeNode *header; unsigned count, compare; };
struct SeaBody { long name; Vector<long> maps; };
struct Visibility { Vector<Tree> maps; Vector<SeaBody> sea; float maxHeight; };
struct Storage { unsigned words[192]; };
struct Region { unsigned words[22]; };
struct Map { unsigned words[18]; };
template<class T,class U> T& field(U& obj,unsigned off) {
    return *reinterpret_cast<T*>(reinterpret_cast<char*>(&obj)+off);
}
#ifndef FABLE_TEST_WITH_MAP_OWNERS
#define FABLE_RETAIL_STATIC_MAP_VISIBILITY_PASS32
#define FABLE_RETAIL_STLP_VECTOR_LONG_PUSHBACK_OWNER_PASS26
#define FABLE_RETAIL_STLP_RB_GLOBAL_DECREMENT_SIZE_BODY
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CWORLDMAP
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER_GLOBALDEF
#define FABLE_RETAIL_CREGION
#define FABLE_RETAIL_CREGION_PREGIONDEF
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CARRAY_ORIGINAL_USER_SPECIAL_MEMBERS_PASS22
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_SET
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL
#define FABLE_RETAIL_STLP_LONG_OVERFLOW_PASS30
#define FABLE_RETAIL_STLP_VECTOR_C
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
#include "fable_string.h"
#include "engine/CArray.h"
#include "engine/CDefPointer.h"
#include "engine/CMapInfo.h"
#include "engine/CRegion.h"
#include "engine/CWorldMap.h"
#include "engine/CMainGameComponent.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CRegionDef.h"
#include "engine/CGlobalDef.h"
#include "engine/CStaticMapGenerationVisibiilityInfo.h"

#else
class CStaticMapGenerationVisibiilityInfo;
class CWorldMap {public:void BuildStaticMapGenerationVisibilityInfo(CStaticMapGenerationVisibiilityInfo&);};
#endif
static void build(Storage* object,void*,Visibility* out) {
    reinterpret_cast<CWorldMap*>(object)->BuildStaticMapGenerationVisibilityInfo(*reinterpret_cast<CStaticMapGenerationVisibiilityInfo*>(out));
}
bool GBuildRetailStaticMaps=false,g_bEnableMapOptimisations=false;
extern "C" unsigned long fixtureData[32]={0};
static Storage world,component,definitions,global,regionDefs[4];
static Region regions[4];static Map maps[7];
static long localMaps[4][5], visibleMaps[4][5];
static int refs[5], nextId;
static unsigned seq;
#ifndef FABLE_TEST_WITH_MAP_OWNERS
extern "C" Storage* __fastcall manager(Storage* object,void*) {
    if(object!=&component)std::abort();return &definitions;
}
extern "C" long* __fastcall emptyString(long* out,void*) {*out=0;return out;}
extern "C" long* __fastcall copyString(long* out,void*,const long* in) {
    *out=*in;if(*out)++refs[*out];return out;
}
extern "C" void __fastcall dropString(long* out,void*) {
    if(*out && --refs[*out]<0)std::abort();
}
extern "C" long* __fastcall assignString(long* out,void*,const long* in) {
    if(out!=in){dropString(out,0);copyString(out,0,in);}return out;
}
inline const CGameDefinitionManager& CMainGameComponent::PeekDefinitionManager() const {
    return *reinterpret_cast<CGameDefinitionManager*>(manager(reinterpret_cast<Storage*>(const_cast<CMainGameComponent*>(this)),0));
}
inline CCharString::CCharString(){emptyString(reinterpret_cast<long*>(this),0);}
inline CCharString::CCharString(const CCharString& other){copyString(reinterpret_cast<long*>(this),0,reinterpret_cast<const long*>(&other));}
inline CCharString::~CCharString(){dropString(reinterpret_cast<long*>(this),0);}
inline const CCharString& CCharString::operator=(const CCharString& other){assignString(reinterpret_cast<long*>(this),0,reinterpret_cast<const long*>(&other));return *this;}
static TreeNode* copyNode(TreeNode* node,TreeNode* parent) {
    if(!node)return 0;
    TreeNode* target=static_cast<TreeNode*>(::operator new(sizeof(TreeNode)));
    *target=*node;target->parent=parent;
    target->left=copyNode(node->left,target);target->right=copyNode(node->right,target);
    return target;
}
static void dropNode(TreeNode* node){if(node){dropNode(node->left);dropNode(node->right);::operator delete(node);}}
static void assignTree(Tree& out,const Tree& input){
    if(&out==&input)return;
    dropNode(out.header->parent);
    out.header->parent=copyNode(input.header->parent,out.header);out.count=input.count;
    TreeNode* low=out.header->parent,*high=low;
    if(low){while(low->left)low=low->left;while(high->right)high=high->right;}
    out.header->left=low?low:out.header;out.header->right=high?high:out.header;
}
namespace std {
typedef _Rb_tree<long,long,_Identity<long>,less<long>,allocator<long> > MapTree;
template<> inline MapTree& MapTree::operator=(const MapTree& source){
    assignTree(*reinterpret_cast<Tree*>(this),*reinterpret_cast<const Tree*>(&source));return *this;
}
template<> inline MapTree::iterator MapTree::_M_insert(_Rb_tree_node_base*,_Rb_tree_node_base*,const long& key,_Rb_tree_node_base*){
    Tree& tree=*reinterpret_cast<Tree*>(this);
    TreeNode** slot=&tree.header->parent;TreeNode* parent=tree.header;
    while(*slot){parent=*slot;slot=key<parent->key?&parent->left:&parent->right;}
    TreeNode* node=static_cast<TreeNode*>(::operator new(sizeof(TreeNode)));
    node->color=1;node->parent=parent;node->left=node->right=0;node->key=key;*slot=node;
    if(!tree.count||key<tree.header->left->key)tree.header->left=node;
    if(!tree.count||key>tree.header->right->key)tree.header->right=node;
    ++tree.count;return iterator(reinterpret_cast<_Rb_tree_node<long>*>(node));
}
template<> inline vector<long>& vector<long>::operator=(const vector<long>& input) {
    if(this==&input)return *this;
    Vector<long>& out=*reinterpret_cast<Vector<long>*>(this);
    const Vector<long>& in=*reinterpret_cast<const Vector<long>*>(&input);
    unsigned n=in.first?in.last-in.first:0;
    long* result=n?static_cast<long*>(::operator new(n*sizeof(long))):0;
    if(n)std::memcpy(result,in.first,n*sizeof(long));
    ::operator delete(out.first);out.first=result;out.last=out.end=n?result+n:result;return *this;
}
typedef CStaticMapGenerationVisibiilityInfo::CMapDesc MapEntry;
template<> inline void vector<MapEntry>::_M_fill_insert(MapEntry* pos,unsigned n,const MapEntry& x) {
    Vector<MapEntry>& v=*reinterpret_cast<Vector<MapEntry>*>(this);
    if(pos!=v.last)std::abort();
    unsigned old=v.first?v.last-v.first:0;
    MapEntry* result=static_cast<MapEntry*>(::operator new((old+n)*sizeof(MapEntry)));
    unsigned i=0;
    for(;i<old;++i){new(result+i) MapEntry;assignTree(*reinterpret_cast<Tree*>(result+i),*reinterpret_cast<const Tree*>(v.first+i));}
    for(;i<old+n;++i){new(result+i) MapEntry;assignTree(*reinterpret_cast<Tree*>(result+i),*reinterpret_cast<const Tree*>(&x));}
    for(i=0;i<old;++i)v.first[i].~MapEntry();
    ::operator delete(v.first);v.first=result;v.last=v.end=result+old+n;
}
typedef CStaticMapGenerationVisibiilityInfo::CSeaBodyDesc SeaEntry;
template<> inline SeaEntry* __fastcall __uninitialized_copy<SeaEntry*,SeaEntry*>(SeaEntry* first,SeaEntry* last,SeaEntry* result,const __false_type&){
    for(;first!=last;++first,++result)new(result) SeaEntry(*first);return result;
}
}

static void checkFixtureOperations() {
    const CMainGameComponent& base=*reinterpret_cast<const CMainGameComponent*>(&component);
    if(&base.PeekDefinitionManager()!=reinterpret_cast<CGameDefinitionManager*>(&definitions))std::abort();
    CCharString empty,copy(empty);copy=empty;
    std::set<long> x,y;x.insert(1);x.insert(2);y=x;
    std::vector<long> av,bv;av.push_back(2);bv=av;
    std::MapEntry single;std::vector<std::MapEntry> entries;entries._M_fill_insert(entries.end(),1,single);
    std::SeaEntry entry;std::__uninitialized_copy<std::SeaEntry*,std::SeaEntry*>(&entry,&entry,&entry,std::__false_type());
    if(y.size()!=2||bv.size()!=1||entries.size()!=1)std::abort();
}
#else
class CCharString {protected:static long NoStrings;};
long CCharString::NoStrings=0;
template<class T> class CCountedPointer {public:T* object;void* info;};
class CGameDefinitionManager {protected:static CCountedPointer<CGameDefinitionManager> PClass;};
CCountedPointer<CGameDefinitionManager> CGameDefinitionManager::PClass={reinterpret_cast<CGameDefinitionManager*>(&definitions),0};
static Storage names[4];
#endif
static unsigned readKeys(TreeNode* p,int lo,int hi,unsigned& count) {
    if(!p)return 0;
    if(p->key<=lo || p->key>=hi || p->key<0 || p->key>=7 || ++count>7)std::abort();
    return (1u<<p->key)|readKeys(p->left,lo,p->key,count)|readKeys(p->right,p->key,hi,count);
}
template<class T> static void range(Vector<T>& v,T* p,int len) {
    v.first=p;v.last=p+len;v.end=p+len;
}
static int check(Visibility& out) {
    int nr=(seq/3)%5,nm=1+(seq/15)%7;
    range(field<Vector<Region> >(world,0x2c),regions,nr);
    range(field<Vector<Map> >(world,0x20),maps,nm);
    bool buildFlag=seq&1, optim=(seq/2)&1;
    GBuildRetailStaticMaps=buildFlag;g_bEnableMapOptimisations=optim;
    float camera=float(int(seq%17)-8)*1.75f;field<float>(global,0x58)=camera;
    unsigned expected[7]={0};int seaIndices[4],seaCount=0;
    for(int m=0;m<nm;++m)field<bool>(maps[m],0x28)=(seq>>(m%7))&1;
    for(int i=0;i<nr;++i) {
        int count=(seq+i*7)%5,vis=(seq/5+i*3)%5;
        for(int j=0;j<count;++j)localMaps[i][j]=(seq/7+i*2+j)%nm;
        for(int k=0;k<vis;++k)visibleMaps[i][k]=(seq/13+i+k*2)%nm;
        range(field<Vector<long> >(regions[i],0),localMaps[i],count);
        range(field<Vector<long> >(regions[i],0xc),visibleMaps[i],vis);
        #ifdef FABLE_TEST_WITH_MAP_OWNERS
        field<Storage*>(regions[i],0x18)=names+i;
#else
        field<long>(regions[i],0x18)=i+1;
#endif
        bool defined=((seq/4+i)%5)!=0, sea=((seq+i)%3)!=0;
        field<Storage*>(regions[i],0x24)=defined?&regionDefs[i]:0;
        field<long>(regionDefs[i],4)=3;field<bool>(regionDefs[i],0xa4)=sea;
        if(defined && sea)seaIndices[seaCount++]=i;
        unsigned mask=0;
        for(int j=0;j<count;++j)mask|=1u<<localMaps[i][j];
        for(int k=0;k<vis;++k)mask|=1u<<visibleMaps[i][k];
        for(int j=0;j<count;++j) {
            long m=localMaps[i][j];expected[m]=field<bool>(maps[m],0x28)?mask:0;
        }
    }
    float oldHeight=out.maxHeight;
    build(&world,0,&out);
    if(g_bEnableMapOptimisations!=(optim||buildFlag))return 1;
    if(out.maxHeight!=(g_bEnableMapOptimisations?camera:oldHeight))return 2;
    if((out.sea.first?out.sea.last-out.sea.first:0)!=seaCount)return 3;
    for(int s=0;s<seaCount;++s) {
        int i=seaIndices[s];SeaBody& item=out.sea.first[s];
#ifdef FABLE_TEST_WITH_MAP_OWNERS
        if(reinterpret_cast<Storage*>(item.name)!=names+i)return 4;
#else
        if(item.name!=i+1)return 4;
#endif
        const Vector<long>& locals=field<Vector<long> >(regions[i],0);
        const Vector<long>& vis=field<Vector<long> >(regions[i],0xc);
        int n=0;
        for(long* p=locals.first;p!=locals.last;++p,++n)if(item.maps.first+n>=item.maps.last||item.maps.first[n]!=*p)return 5;
        for(long* p=vis.first;p!=vis.last;++p,++n)if(item.maps.first+n>=item.maps.last||item.maps.first[n]!=*p)return 6;
        if((item.maps.first?item.maps.last-item.maps.first:0)!=n)return 7;
    }
    int mapCount=g_bEnableMapOptimisations?nm:0;
    if((out.maps.first?out.maps.last-out.maps.first:0)!=mapCount)return 8;
    for(int m=0;m<mapCount;++m) {
        Tree& t=out.maps.first[m];unsigned count=0;
        if(!t.header || readKeys(t.header->parent,-1,7,count)!=expected[m] || count!=t.count)return 9;
    }
    for(int i=0;i<nr;++i)if(field<long>(regionDefs[i],4)!=3)return 10;
    return 0;
}
int main() {
#ifdef FABLE_TEST_WITH_MAP_OWNERS
    for(unsigned i=0;i<4;++i)field<long>(names[i],13)=1;
#else
    checkFixtureOperations();
#endif
    field<Storage*>(world,0xc)=&component;field<Storage*>(definitions,0xd0)=&global;
    Visibility v={0};v.maxHeight=77;
    for(seq=0;seq<4200;++seq) {
        int error=check(v);
        if(error){std::printf("case %u, check %d\n",seq,error);return 1;}
    }
    // Clear retained elements through the production paths, then free the residual capacities.
    seq=0;int error=check(v);if(error)return error;
    std::free(v.maps.first);std::free(v.sea.first);
#ifdef FABLE_TEST_WITH_MAP_OWNERS
    for(int i=0;i<4;++i)if(field<long>(names[i],13)!=1)return 11;
#else
    for(int i=1;i<=4;++i)if(refs[i])return 11;
#endif
    std::puts("4200 repeated static map generation and tree ownership cases passed\n00507070_TEST PASS");
    return 0;
}

#else
// Model-only path. Compare every cell against a bitset oracle using fixed-size
// map identifiers. The production method mutates real standard containers here.
#include <vector>
#include <set>
#include <stdio.h>
#include <stdlib.h>
namespace VisibilityFixture {
// Keep fixture container specializations distinct from landed STLport types.
template<class T> struct FixtureAllocator : ::std::allocator<T> {
    template<class U> struct rebind {typedef FixtureAllocator<U> other;};
    FixtureAllocator() {}
    template<class U> FixtureAllocator(const FixtureAllocator<U>&) {}
};
namespace std {
    template<class T> class vector : public ::std::vector<T,FixtureAllocator<T> > {};
    template<class T> class set : public ::std::set<T,::std::less<T>,FixtureAllocator<T> > {};
}
struct CRegionDef {bool HasSea;};
template<class T> struct CDefPointer { T* p;bool IsNull()const{return !p;}T* operator->()const{return p;}};
struct CRegion {
    CDefPointer<const CRegionDef> def;long id;std::vector<long> local,visible;
    CDefPointer<const CRegionDef> GetPRegionDef()const{return def;}
    long GetName()const{return id;}
    const std::vector<long>& GetMaps()const{return local;}
    std::vector<long> GetVisMaps()const{return visible;}
};
struct Map {bool LoadedOnPlayerProximity;};
struct Global {float StaticMapGenerationEstimatedMaxCameraHeightAboveLandscape;};
struct ComponentType {
    Global info;
    ComponentType& PeekDefinitionManager(){return *this;}
    const Global& PeekGlobalDef() const{return info;}
};
struct CStaticMapGenerationVisibiilityInfo {
    struct CSeaBodyDesc {long Identifier;std::vector<long> Maps;};
    struct Info {std::set<long> VisibleMaps;};
    std::vector<CSeaBodyDesc> SeaBodies;
    std::vector<Info> Maps;float EstimatedMaxCameraHeightAboveLandscape;
};
struct CWorldMap {
    ComponentType Component;std::vector<CRegion> Regions;std::vector<Map> Maps;
    void BuildStaticMapGenerationVisibilityInfo(CStaticMapGenerationVisibiilityInfo&);
};
bool GBuildRetailStaticMaps,g_bEnableMapOptimisations;
#define FABLE_TEST_VISIBILITY_MODEL
#include "00507070.cpp"
void require(bool ok){if(!ok)abort();}
unsigned randomState=67;
unsigned draw(){randomState=randomState*1664525u+1013904223u;return randomState>>16;}
void exercise(unsigned n){
    CWorldMap w;CStaticMapGenerationVisibiilityInfo out;
    CRegionDef defs[5];unsigned mask[8]={0};
    unsigned nr=n%6,nm=1+(n/6)%8;
    w.Regions.resize(nr);w.Maps.resize(nm);
    GBuildRetailStaticMaps=(n&1)!=0;g_bEnableMapOptimisations=(n&2)!=0;
    for(unsigned i=0;i<nm;++i) w.Maps[i].LoadedOnPlayerProximity=(draw()&1)!=0;
    for(unsigned j=0;j<nr;++j){
        CRegion& region=w.Regions[j];defs[j].HasSea=draw()%2!=0;region.def.p=(draw()%4)?&defs[j]:0;
        region.id=j+53;
        unsigned nl=draw()%6,nv=draw()%6,visible=0;
        for(unsigned k=0;k<nl+nv;++k){
            unsigned id=draw()%nm;(k<nl?region.local:region.visible).push_back(id);visible|=1u<<id;
        }
        for(unsigned k2=0;k2<nl;++k2){unsigned id=region.local[k2];mask[id]=w.Maps[id].LoadedOnPlayerProximity?visible:0;}
    }
    w.Component.info.StaticMapGenerationEstimatedMaxCameraHeightAboveLandscape=2.75f*float(int(n%13)-6);
    out.EstimatedMaxCameraHeightAboveLandscape=111.5f;
    out.SeaBodies.resize(2);out.Maps.resize(3);out.Maps[0].VisibleMaps.insert(99);
    w.BuildStaticMapGenerationVisibilityInfo(out);
    bool on=(n&3)!=0;
    require(g_bEnableMapOptimisations==on&&GBuildRetailStaticMaps==bool(n&1));
    require(out.EstimatedMaxCameraHeightAboveLandscape==(on?w.Component.info.StaticMapGenerationEstimatedMaxCameraHeightAboveLandscape:111.5f));
    require(out.Maps.size()==(on?nm:0));
    if(on)for(unsigned m=0;m<nm;++m){
        unsigned got=0;std::set<long>::iterator it=out.Maps[m].VisibleMaps.begin();
        for(;it!=out.Maps[m].VisibleMaps.end();++it){require(*it>=0&&unsigned(*it)<nm);got|=1u<<*it;}
        require(got==mask[m]);
    }
    unsigned sea=0;
    for(unsigned r=0;r<nr;++r){
        CRegion& reg=w.Regions[r];
        if(!reg.def.p||!reg.def.p->HasSea)continue;
        require(sea<out.SeaBodies.size());
        CStaticMapGenerationVisibiilityInfo::CSeaBodyDesc& desc=out.SeaBodies[sea++];
        require(desc.Identifier==reg.id&&desc.Maps.size()==reg.local.size()+reg.visible.size());
        for(unsigned a=0;a<desc.Maps.size();++a)require(desc.Maps[a]==(a<reg.local.size()?reg.local[a]:reg.visible[a-reg.local.size()]));
    }
    require(out.SeaBodies.size()==sea);
}
}
int main(){for(unsigned n=0;n<6144;++n)VisibilityFixture::exercise(n);puts("6144 model-only cases\n00507070_TEST PASS");return 0;}
#endif
