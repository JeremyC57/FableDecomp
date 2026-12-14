#define FABLE_TEST_LINK_SUBJECT
#include <cassert>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cmath>
template<class T> static T& byteAt(void* p,unsigned off){return *reinterpret_cast<T*>(static_cast<char*>(p)+off);}
template<class T> static const T& byteAt(const void* p,unsigned off){return *reinterpret_cast<const T*>(static_cast<const char*>(p)+off);}
struct Object {unsigned word[192];};
class CCharString {public:const char* text;CCharString(const char*,long);~CCharString();};
inline CCharString::CCharString(const char* p,long n):text(p){assert(p && n==-1);}
inline CCharString::~CCharString(){}
class CBaseClass {public:CBaseClass();virtual ~CBaseClass();};
inline CBaseClass::CBaseClass(){}
inline CBaseClass::~CBaseClass(){}
class C2DVector {public:float x,y;C2DVector(float a,float b):x(a),y(b){}C2DVector(const C2DVector& p):x(p.x),y(p.y){}};
class C3DVector {public:float x,y,z;};
class CRightHandedSet {public:C3DVector up,forward;CRightHandedSet(const C3DVector&,const C3DVector&);};
inline CRightHandedSet::CRightHandedSet(const C3DVector& a,const C3DVector& b):up(a),forward(b){assert(a.x==0 && a.y==-1 && a.z==0 && b.x==0 && b.y==0 && b.z==-1);}
class C3DOrientationInterpolator {public:unsigned head;CRightHandedSet first,last;
 C3DOrientationInterpolator(const CRightHandedSet&,const CRightHandedSet&);
 C3DOrientationInterpolator(const C3DOrientationInterpolator&);};
inline C3DOrientationInterpolator::C3DOrientationInterpolator(const CRightHandedSet& a,const CRightHandedSet& b):head(0),first(a),last(b){assert(&a==&b);}
inline C3DOrientationInterpolator::C3DOrientationInterpolator(const C3DOrientationInterpolator& x):head(x.head),first(x.first),last(x.last){}
class CCompositeBlendDesc {public:unsigned cells[4];CCompositeBlendDesc(const CCompositeBlendDesc& d);};
inline CCompositeBlendDesc::CCompositeBlendDesc(const CCompositeBlendDesc& d){memcpy(cells,d.cells,sizeof cells);}
class C3DSkeletalMorph {};
template<class T>class CCountedPointer {public:T* data;void* info;CCountedPointer(T* d,void* i):data(d),info(i){}CCountedPointer(const CCountedPointer& x):data(x.data),info(x.info){}~CCountedPointer(){}};
struct BlendData {void* table;unsigned references;unsigned tag;};
static BlendData plainBlend={0,1,0x12},skeletalBlend={0,1,0x36};
static void dropBlend(unsigned data){if(data){BlendData* p=reinterpret_cast<BlendData*>(data);assert(p->references>1);--p->references;}}
class C3DAnimationBlendState:public CBaseClass {public:unsigned tag;C3DAnimationBlendState();virtual ~C3DAnimationBlendState();void SetSkeletalMorph(const CCountedPointer<const C3DSkeletalMorph>&);};
inline C3DAnimationBlendState::C3DAnimationBlendState():tag(0){}
inline C3DAnimationBlendState::~C3DAnimationBlendState(){dropBlend(tag);}
class C3DAnimationInterpolator:public CBaseClass {public:unsigned states[4];virtual ~C3DAnimationInterpolator();C3DAnimationInterpolator(const C3DAnimationBlendState&,const C3DAnimationBlendState&);};
inline C3DAnimationInterpolator::~C3DAnimationInterpolator(){dropBlend(states[1]);dropBlend(states[3]);}
class CEnginePrimitiveHandle {public:unsigned head,id;};
struct Node {unsigned color;Node* parent;Node* left;Node* right;unsigned data[3];};
struct Tree {Node* header;unsigned count;unsigned compare;};
static Node* node(){Node* n=(Node*)::operator new(sizeof(Node));memset(n,0,sizeof *n);return n;}
static void reset(Tree& t){t.header=node();t.count=0;t.header->left=t.header->right=t.header;}
static void arrange(Tree& t,Node** p,unsigned count){
 t.count=count;t.header->parent=count?p[0]:0;t.header->left=count?p[0]:t.header;t.header->right=count?p[count-1]:t.header;
 for(unsigned i=0;i<count;++i){p[i]->color=1;p[i]->parent=i?p[i-1]:t.header;p[i]->left=0;p[i]->right=i+1<count?p[i+1]:0;}
}
static unsigned readTree(const Tree& t,Node** p){unsigned n=0;for(Node* v=t.header->parent;v;v=v->right){assert(n<16);p[n++]=v;}assert(t.count==n);return n;}
static void clearTree(Tree& t){Node* p[16];unsigned n=readTree(t,p);for(unsigned i=0;i<n;++i)::operator delete(p[i]);::operator delete(t.header);}
namespace std {
template<class T>class allocator {};
template<class T>struct less {};
template<class T,class A=allocator<T> >class vector {public:T* first;T* last;T* limit;};
template<class A,class B>struct pair {A first;B second;};
template<class T>struct _Rb_tree_node:Node {};
template<class T>struct _Identity {};
template<class T>struct _Select1st {};
template<class T>struct _Nonconst_traits {};
template<class V,class Traits>struct _Rb_tree_iterator {Node* at;_Rb_tree_iterator(Node* n=0):at(n){} _Rb_tree_iterator(const _Rb_tree_iterator& x):at(x.at){}};
template<class K,class V,class GetKey,class Compare,class A>class _Rb_tree {
private: void _M_erase(_Rb_tree_node<V>*);
public:~_Rb_tree(){clearTree(tree);}
 Tree tree;typedef _Rb_tree_iterator<V,_Nonconst_traits<V> > Iter;
 Iter insert_unique(Iter where,const V& value);void erase(Iter where);
};
template<class K,class V,class F,class C,class A>typename _Rb_tree<K,V,F,C,A>::Iter _Rb_tree<K,V,F,C,A>::insert_unique(Iter,const V& value){
 Node* nodes[16];unsigned n=readTree(tree,nodes),pos=0;while(pos<n && long(nodes[pos]->data[0])<value.first)++pos;
 if(pos<n && long(nodes[pos]->data[0])==value.first)return Iter(nodes[pos]);
 for(unsigned j=n;j>pos;--j)nodes[j]=nodes[j-1];nodes[pos]=node();memcpy(nodes[pos]->data,&value,sizeof(V));arrange(tree,nodes,n+1);return Iter(nodes[pos]);
}
template<class K,class V,class F,class C,class A>void _Rb_tree<K,V,F,C,A>::erase(Iter pos){
 Node* nodes[16];unsigned n=readTree(tree,nodes),i=0;while(i<n && nodes[i]!=pos.at)++i;assert(i<n);::operator delete(nodes[i]);for(;i+1<n;++i)nodes[i]=nodes[i+1];arrange(tree,nodes,n-1);
}
typedef pair<const long,CEnginePrimitiveHandle> Slot;
template class _Rb_tree<long,Slot,_Select1st<Slot>,less<long>,allocator<Slot> >;
typedef _Rb_tree<CCharString,CCharString,_Identity<CCharString>,less<CCharString>,allocator<CCharString> > NameTree;


template<class K,class V,class F,class C,class A>void _Rb_tree<K,V,F,C,A>::_M_erase(_Rb_tree_node<V>* p){
    while(p){_M_erase(reinterpret_cast<_Rb_tree_node<V>*>(p->right));Node* left=p->left;::operator delete(p);p=reinterpret_cast<_Rb_tree_node<V>*>(left);}
}
template void NameTree::_M_erase(_Rb_tree_node<CCharString>*);

template<class K,class V,class C=less<K>,class A=allocator<pair<const K,V> > >class map {
public:
 typedef pair<const K,V> Value;
 typedef _Rb_tree<K,Value,_Select1st<Value>,C,A> TreeType;
 TreeType data;
 V& operator[](const K& key) {
  Value entry={key,V()};
  typename TreeType::Iter it=data.insert_unique(typename TreeType::Iter(data.tree.header),entry);
  return reinterpret_cast<Value*>(it.at->data)->second;
 }
};
typedef map<long,CEnginePrimitiveHandle> HandleMap;
template CEnginePrimitiveHandle& HandleMap::operator[](const long&);

template<class T,class Compare=less<T>,class A=allocator<T> >class set {public:Tree tree;set(const set& o);};
template<class T,class C,class A>set<T,C,A>::set(const set& o){reset(tree);Node* in[16],*out[16];unsigned n=readTree(o.tree,in);for(unsigned i=0;i<n;++i){out[i]=node();out[i]->data[0]=in[i]->data[0];}arrange(tree,out,n);}
template class set<CCharString>;
template<unsigned N>class bitset {public:unsigned words[(N+31)/32];bool test(unsigned)const;};
template<unsigned N>bool bitset<N>::test(unsigned i)const{assert(i<N);return (words[i/32]&(1u<<(i%32)))!=0;}
template class bitset<274>;
}
class CEngineTextureMorph {public:long original,id;std::vector<CCompositeBlendDesc> blends;};
class CEngineTextureMorphSet {public:std::vector<CEngineTextureMorph> morphs;};
namespace NGraphicAppearance {class CMeshInfo {public:long index;float size;unsigned flags;};}
class CDefClassBase {public:void* table;long refs;};
template<class T>class CDefPointer { public:T* object;CDefPointer(T* p):object(p){}CDefPointer(const CDefPointer& h):object(h.object){}~CDefPointer(){} };
class CDefinitionManager {public:long GetGlobalIndexFromClassIndex(const CCharString&,long)const;CDefPointer<const CDefClassBase> GetPDefFromGlobalIndex(long)const;};
class CGameDefinitionManager:public CDefinitionManager {public:static CGameDefinitionManager& __fastcall Get();};
class CAnimateThing {public:void GetInterpolatedMeshAnim(C3DAnimationBlendState&,float)const;};
class CTCAnimationComplex {public:CAnimateThing& GetAnimation();};
class CTCSkeletalMorph {public:const CCountedPointer<C3DSkeletalMorph> GetPSkeletalMorph()const;};
class CTCHeroAttachableAppearanceModifiers {public:bool GetHiddenMaterialNames(std::set<CCharString>&)const;
 void GetMeshesAndMorphSets(std::vector<std::pair<NGraphicAppearance::CMeshInfo,CEngineTextureMorphSet> >&)const;};
class CEnginePrimitive2DMorphedAnimatingMesh {public:unsigned words[38];~CEnginePrimitive2DMorphedAnimatingMesh();};
namespace NUISystem {
class CUIScreenUnitConverter {static float DefaultBackBufferWidth,DefaultBackBufferHeight,BackBufferWidth,BackBufferHeight;static bool IsUsingRelativeCoords;
 public:static void configure(bool rel){IsUsingRelativeCoords=rel;DefaultBackBufferWidth=4;DefaultBackBufferHeight=2;BackBufferWidth=8;BackBufferHeight=6;}};
float CUIScreenUnitConverter::DefaultBackBufferWidth,CUIScreenUnitConverter::DefaultBackBufferHeight,CUIScreenUnitConverter::BackBufferWidth,CUIScreenUnitConverter::BackBufferHeight;
bool CUIScreenUnitConverter::IsUsingRelativeCoords;
class CManager {public:static CManager* __fastcall GetInstance();C2DVector GetUIScale()const;};
}
class CEnginePrimitivePrepareInfo {};
class CTCInventoryClothing {public:virtual void DrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo&);};
static Object clothing,thing,animation,morph,skel,modifier,mesh,misc,inventoryDef,render,prep,morphSet,animationObject;
static CGameDefinitionManager manager;static NUISystem::CManager ui;static C3DSkeletalMorph skeleton;
static bool initialHandles[40];
static unsigned stat[16],bits,draws,seenID[8],seenTexture[8],seenHide[8],expectedTag;static float tnow;
static void* heroV[30],*meshV[5],*engineV[24];static const char hiddenA[]="FACE";static const char hiddenB[]="HAIR";
static bool hasbit(unsigned i){return (bits&(1u<<i))!=0;}
static void check(bool okay){if(!okay)abort();}
inline CGameDefinitionManager& __fastcall CGameDefinitionManager::Get(){++stat[0];return manager;}
inline long CDefinitionManager::GetGlobalIndexFromClassIndex(const CCharString& s,long k)const{assert(this==&manager&&k==1&&!strcmp(s.text,"UI_MISC_THINGS_DEF"));return 7;}
inline CDefPointer<const CDefClassBase> CDefinitionManager::GetPDefFromGlobalIndex(long k)const{assert(this==&manager&&k==7);++misc.word[1];return CDefPointer<const CDefClassBase>((CDefClassBase*)&misc);}
inline CAnimateThing& CTCAnimationComplex::GetAnimation(){assert(this==(CTCAnimationComplex*)&animation);return *(CAnimateThing*)&animationObject;}
inline void CAnimateThing::GetInterpolatedMeshAnim(C3DAnimationBlendState& b,float t)const{assert(this==(CAnimateThing*)&animationObject&&b.tag==0&&t==tnow);++stat[1];++plainBlend.references;b.tag=reinterpret_cast<unsigned>(&plainBlend);}
inline const CCountedPointer<C3DSkeletalMorph> CTCSkeletalMorph::GetPSkeletalMorph()const{assert(this==(CTCSkeletalMorph*)&skel);++stat[2];return CCountedPointer<C3DSkeletalMorph>(&skeleton,0);}
inline void C3DAnimationBlendState::SetSkeletalMorph(const CCountedPointer<const C3DSkeletalMorph>& ptr){assert(tag==reinterpret_cast<unsigned>(&plainBlend) && ptr.data==&skeleton);++stat[3];dropBlend(tag);++skeletalBlend.references;tag=reinterpret_cast<unsigned>(&skeletalBlend);}
inline NUISystem::CManager* __fastcall NUISystem::CManager::GetInstance(){return &ui;}
inline C2DVector NUISystem::CManager::GetUIScale()const{assert(this==&ui);++stat[4];return C2DVector(2,3);}
template<class T>static void makeRange(std::vector<T>& v,unsigned n){v.first=n?(T*)::operator new(n*sizeof(T)):0;v.last=v.limit=n?v.first+n:0;if(n)memset(v.first,0,n*sizeof(T));}
inline bool CTCHeroAttachableAppearanceModifiers::GetHiddenMaterialNames(std::set<CCharString>& set)const{
 assert(this==(CTCHeroAttachableAppearanceModifiers*)&modifier);++stat[5];Node* names[2];unsigned n=hasbit(8)?2:hasbit(7)?1:0;
 for(unsigned i=0;i<n;++i){names[i]=node();names[i]->data[0]=reinterpret_cast<unsigned>(i?hiddenB:hiddenA);}arrange(set.tree,names,n);return n!=0;
}
static void texture(std::vector<CEngineTextureMorph>& v,long code,bool blend){
 makeRange(v,code?1:0);if(!code)return;v.first->original=code+100;v.first->id=code;makeRange(v.first->blends,blend?2:0);
 if(blend){for(unsigned i=0;i<2;++i)for(unsigned j=0;j<4;++j)v.first->blends.first[i].cells[j]=code+i*4+j;}
}
inline void CTCHeroAttachableAppearanceModifiers::GetMeshesAndMorphSets(std::vector<std::pair<NGraphicAppearance::CMeshInfo,CEngineTextureMorphSet> >& v)const{
 assert(this==(CTCHeroAttachableAppearanceModifiers*)&modifier);++stat[6];
 unsigned n=hasbit(5)?(hasbit(9)?2:1):0;makeRange(v,n);for(unsigned i=0;i<n;++i){v.first[i].first.index=i?31:(hasbit(13)?17:23);texture(v.first[i].second.morphs,hasbit(6)&&!i?47:0,hasbit(10));}
}
static Object* __fastcall heroSet(Object* self,void*){assert(self==&morph);++stat[7];return &morphSet;}
static void __fastcall meshes(void* self,void*,std::vector<NGraphicAppearance::CMeshInfo>& v){
 assert(self==(char*)&mesh+12);++stat[8];unsigned n=hasbit(4)?(hasbit(9)?2:1):0;makeRange(v,n);for(unsigned i=0;i<n;++i)v.first[i].index=i?19:17;
}
static void cleanup(std::vector<CEngineTextureMorph>& v){for(CEngineTextureMorph* p=v.first;p!=v.last;++p)::operator delete(p->blends.first);::operator delete(v.first);}
inline CEnginePrimitive2DMorphedAnimatingMesh::~CEnginePrimitive2DMorphedAnimatingMesh(){dropBlend(byteAt<unsigned>(this,0x60));dropBlend(byteAt<unsigned>(this,0x68));cleanup(byteAt<std::vector<CEngineTextureMorph> >(this,0x80));clearTree(byteAt<Tree>(this,0x8c));++stat[10];}
static void __fastcall submit(Object* self,void*,CEnginePrimitiveHandle& h,const CEnginePrimitive2DMorphedAnimatingMesh& p,unsigned flags){
 assert(self==&render && flags==0xc0&&draws<8);
 const void* o=&p;unsigned id=byteAt<unsigned>(o,0x1c);assert(id==17||id==19||id==23||id==31);assert(h.id==(initialHandles[id]?id+100:0));initialHandles[id]=true;h.id=id+100;
 assert(byteAt<unsigned>(o,0)==38 && byteAt<unsigned>(o,4)==1);
 assert(byteAt<unsigned char>(o,0x20)==255 && byteAt<unsigned>(o,0x7c)==0xffffffff);
 float left=hasbit(11)?8.f:6.f,top=hasbit(11)?19.f:15.f;
 const float* clip=&byteAt<float>(o,0xc);assert(clip[0]==left&&clip[1]==top&&clip[2]==left+8&&clip[3]==top+18);
 const float* sphere=&byteAt<float>(o,0x6c);assert(sphere[0]==3&&sphere[1]==-4&&sphere[2]==9&&sphere[3]==7);
 for(unsigned j=0;j<2;++j){const float* v=&byteAt<float>(o,0x28+j*24);assert(v[0]==0 && v[1]==-1 && v[2]==0 && v[3]==0 && v[4]==0 && v[5]==-1);}
 assert(byteAt<unsigned>(o,0x60)==expectedTag && byteAt<unsigned>(o,0x68)==expectedTag);
 const Tree& hidden=byteAt<Tree>(o,0x8c);unsigned nh=hasbit(8)?2:hasbit(7)?1:0;assert(hidden.count==nh);Node* ns[3];readTree(hidden,ns);if(nh)assert(!strcmp((const char*)ns[0]->data[0],hiddenA));if(nh>1)assert(!strcmp((const char*)ns[1]->data[0],hiddenB));
 const std::vector<CEngineTextureMorph>& tex=byteAt<std::vector<CEngineTextureMorph> >(o,0x80);unsigned n=tex.last-tex.first;
 unsigned baseDraws=hasbit(4)?(hasbit(9)?2:1):0;int want=draws==baseDraws && hasbit(5) && hasbit(6)?47:(hasbit(2)&&!hasbit(12)?29:0);assert(n==unsigned(want!=0));
 if(n){assert(tex.first->id==want && tex.first->original==want+100);assert(tex.first->blends.last-tex.first->blends.first== (hasbit(10)?2:0));if(hasbit(10))assert(tex.first->blends.first[1].cells[3]==unsigned(want+7));}
 seenID[draws]=id;seenHide[draws]=nh;seenTexture[draws++]=want;
}
struct Component {int type;Object* ptr;};
static Component components[5];
static void add(unsigned& n,int key,Object& obj){thing.word[8+key/32]|=1u<<(key%32);components[n].type=key;components[n++].ptr=&obj;}
static void scenario(unsigned mask,unsigned iteration) {
 bits=mask;memset(stat,0,sizeof stat);draws=0;
 memset(&thing,0,sizeof thing);unsigned n=0;if(hasbit(2))add(n,3,morph);add(n,90,animation);add(n,92,mesh);add(n,94,modifier);if(hasbit(3))add(n,120,skel);
 std::vector<Component>& cm=byteAt<std::vector<Component> >(&thing,0x44);cm.first=components;cm.last=cm.limit=components+n;
 byteAt<bool>(&clothing,0x58)=hasbit(0);byteAt<Object*>(&clothing,0x158)=hasbit(1)?&thing:0;
 byteAt<Object*>(&clothing,0x68)=&inventoryDef;inventoryDef.word[1]=misc.word[1]=1;
 float* sphere=&byteAt<float>(&inventoryDef,0xd8);sphere[0]=3;sphere[1]=-4;sphere[2]=9;
 float* miscFloat=&byteAt<float>(&misc,0x1e4);miscFloat[0]=2;miscFloat[1]=3;miscFloat[2]=6;miscFloat[3]=9;miscFloat[4]=7;miscFloat[5]=2;miscFloat[6]=2;miscFloat[7]=4.f/3.f;
 NUISystem::CUIScreenUnitConverter::configure(hasbit(11));tnow=.125f*(1+(iteration%6));byteAt<float>(&prep,0x14)=tnow;byteAt<Object*>(&prep,0x34)=&render;
 byteAt<void**>(&morph,0)=heroV;byteAt<void**>(&mesh,12)=meshV;byteAt<void**>(&render,0)=engineV;
 std::vector<CEngineTextureMorph>& morphTextures=byteAt<std::vector<CEngineTextureMorph> >(&morphSet,12);texture(morphTextures,hasbit(12)?0:29,hasbit(10));
 expectedTag=reinterpret_cast<unsigned>(hasbit(3)?&skeletalBlend:&plainBlend);
 Tree& map=byteAt<Tree>(&clothing,0x14c);reset(map);
 Node* initial[5];unsigned seedKeys[]={11,17,23,30,31};
 memset(initialHandles,0,sizeof initialHandles);n=0;for(unsigned k=0;k<5;++k)if((iteration>>(k+2))&1){initialHandles[seedKeys[k]]=true;initial[n]=node();initial[n]->data[0]=seedKeys[k];initial[n]->data[2]=seedKeys[k]+100;++n;}
 arrange(map,initial,n);bool active=hasbit(0)&&hasbit(1);
 reinterpret_cast<CTCInventoryClothing*>(&clothing)->CTCInventoryClothing::DrawPreparePrimitivesForRendering(*reinterpret_cast<CEnginePrimitivePrepareInfo*>(&prep));
 unsigned ids[4],expected=0;if(active&&hasbit(4)){ids[expected++]=17;if(hasbit(9))ids[expected++]=19;}if(active&&hasbit(5)){ids[expected++]=hasbit(13)?17:23;if(hasbit(9))ids[expected++]=31;}
 unsigned unique=expected-(active&&hasbit(4)&&hasbit(5)&&hasbit(13));assert(draws==expected&&stat[10]==expected && map.count==(active?unique:n));
 Node* result[16];readTree(map,result);for(unsigned i=0;i<expected;++i){assert(seenID[i]==ids[i]);bool match=false;for(unsigned j=0;j<unique;++j)if(result[j]->data[0]==ids[i] && result[j]->data[2]==ids[i]+100)match=true;assert(match);}
 if(!active)for(unsigned j=0;j<n;++j)assert(result[j]==initial[j]);
 assert(stat[0]==2*active&&stat[1]==unsigned(active)&&stat[2]==unsigned(active&&hasbit(3))&&stat[3]==unsigned(active&&hasbit(3))&&stat[4]==3*active);
 assert(stat[5]==unsigned(active)&&stat[6]==unsigned(active)&&stat[7]==unsigned(active&&hasbit(2))&&stat[8]==unsigned(active));
 assert(inventoryDef.word[1]==1&&misc.word[1]==1);
 assert(plainBlend.references==1 && skeletalBlend.references==1);clearTree(map);cleanup(morphTextures);
}
static void checkFixtureServices() {
 {
   CDefPointer<const CDefClassBase> def=manager.GetPDefFromGlobalIndex(7);
   assert(def.object==reinterpret_cast<CDefClassBase*>(&misc) && misc.word[1]==1);--misc.word[1];
   CTCAnimationComplex& component=*reinterpret_cast<CTCAnimationComplex*>(&animation);
   CAnimateThing& animated=component.GetAnimation();
   assert(&animated==reinterpret_cast<CAnimateThing*>(&animationObject));
   C3DAnimationBlendState state;animated.GetInterpolatedMeshAnim(state,tnow);
   const CCountedPointer<C3DSkeletalMorph> shape=reinterpret_cast<CTCSkeletalMorph*>(&skel)->GetPSkeletalMorph();
   CCountedPointer<const C3DSkeletalMorph> input(shape.data,shape.info);state.SetSkeletalMorph(input);
   assert(state.tag==reinterpret_cast<unsigned>(&skeletalBlend) && skeletalBlend.references==2);
 }
 assert(plainBlend.references==1 && skeletalBlend.references==1);

 CCharString key("UI_MISC_THINGS_DEF",-1);assert(CGameDefinitionManager::Get().GetGlobalIndexFromClassIndex(key,1)==7);
 CBaseClass base;C3DAnimationBlendState blend;++plainBlend.references;blend.tag=reinterpret_cast<unsigned>(&plainBlend);C3DAnimationInterpolator joined(blend,blend);assert(joined.states[1]==blend.tag && joined.states[3]==blend.tag && plainBlend.references==4);
 C3DVector up={0,-1,0},forward={0,0,-1};CRightHandedSet basis(up,forward);C3DOrientationInterpolator axes(basis,basis),copy(axes);assert(copy.last.forward.z==-1);
 unsigned cells[4]={0,0,38,0};const CCompositeBlendDesc& input=*reinterpret_cast<const CCompositeBlendDesc*>(cells);CCompositeBlendDesc output(input);assert(output.cells[2]==38);
 C2DVector scale=NUISystem::CManager::GetInstance()->GetUIScale();assert(scale.x==2 && scale.y==3);
 CTCHeroAttachableAppearanceModifiers* effects=reinterpret_cast<CTCHeroAttachableAppearanceModifiers*>(&modifier);
 Tree names;reset(names);assert(!effects->GetHiddenMaterialNames(*reinterpret_cast<std::set<CCharString>*>(&names)));clearTree(names);
 std::vector<std::pair<NGraphicAppearance::CMeshInfo,CEngineTextureMorphSet> > meshes;effects->GetMeshesAndMorphSets(meshes);assert(!meshes.first);
 struct PrimitiveFixture {
     CEnginePrimitive2DMorphedAnimatingMesh value;
     PrimitiveFixture(){memset(value.words,0,sizeof value.words);reset(byteAt<Tree>(&value,0x8c));}
 };
 { PrimitiveFixture sample; } assert(stat[10]==1);
}
int main(){
 checkFixtureServices();
 heroV[29]=(void*)&heroSet;meshV[2]=(void*)&meshes;engineV[23]=(void*)&submit;
 for(unsigned m=0;m<16384;++m)scenario(m,m);
 puts("005b9641_TEST PASS 16384 clothing previews");
}
