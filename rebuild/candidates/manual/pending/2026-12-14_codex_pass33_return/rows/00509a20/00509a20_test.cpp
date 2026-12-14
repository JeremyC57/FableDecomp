// Define FABLE_TEST_WITH_NAVIGATION_OWNERS when linking the native service group.
#ifdef FABLE_TEST_WITH_NAVIGATION_OWNERS
#define FABLE_RETAIL_STLP_STRING_ERASE_RANGE_ABI
#include <math.h>
#define FABLE_RETAIL_STLP_VSYNC_LIST
#define FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_ONE_DECL
#define FABLE_RETAIL_CSTRINGPARSER_DTOR_OUTOFLINE
#define FABLE_RETAIL_SKELETAL_MORPH_FILE_PASS30
#define FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN
#else
#define FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_STLP_VECTOR_C
#endif
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_ASSIGN_BODY

#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ALLTHINGSBODY
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CCLASSFACTORY
#define FABLE_RETAIL_CTHING_TYPE_IDS
#define FABLE_RETAIL_C2DBOXI
#define FABLE_RETAIL_MINIMAP_AREA_FILTER_PASS31
// CWorldMap::GetMapNavigationAreaUpdateInfo(long,const C2DBoxI&,const CCharString&,CNavigationAreaUpdate&) const -- collect map navigation geometry and topology weights.
// Leaf: ?GetMapNavigationAreaUpdateInfo@CWorldMap@@QBEXJABVC2DBoxI@@ABVCCharString@@AAVCNavigationAreaUpdate@@@Z
// Flags: /Gr
#define FABLE_RETAIL_CWORLDMAP_NAVIGATION_AREA_UPDATE_PASS31
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CPHYSICSMESHOBJECT_HELPERPOINTS
#define FABLE_RETAIL_CNAVIGATIONTRANSITIONPOINT_CTOR
#define FABLE_RETAIL_C2DVECTOR_TOC2DCOORDI
#define FABLE_RETAIL_C2DVECTOR_FROM3D
#define FABLE_RETAIL_CSTRINGPARSER
#define FABLE_RETAIL_C2DBOXI_GETWIDTH
#define FABLE_RETAIL_C2DBOXI_GETHEIGHT
#define FABLE_RETAIL_STLP_BACK_INSERTER
#define FABLE_RETAIL_STLP_ORIGINAL_COPY_DISPATCH_PASS22
#define FABLE_RETAIL_STLP_COPY_NOINLINE
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_DUMMYOBJECTNAMES
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_DUMMYOBJECT
#define FABLE_RETAIL_CCHARSTRING_SUBSTRING
#define FABLE_RETAIL_CWORLDMAP
#define FABLE_RETAIL_FILTER_BIND3_FUNCTION
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#define FABLE_RETAIL_CTHINGPHYSICAL_NAVCOLLISIONLINES
#define FABLE_RETAIL_MAP_CACHED_VOLUMES_PASS26
#define FABLE_RETAIL_CNAVQUADTREE
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_CNAVIGATIONPOSITION_CTORS
#define FABLE_RETAIL_CWORLDMAP_HEIGHTAREA
#define FABLE_RETAIL_STLP_COPY_GENERIC_INLINE
#include <string.h>
#include "fable_string.h"
#include "rebuild_abi.h"
#include "engine/C2DCoordI.h"
#include "engine/C2DBoxI.h"
#include "engine/CNavigationAreaUpdate.h"
#include "engine/CNavigationPosition.h"
#include "engine/CNavQuadTree.h"
#include "engine/CWorldMap.h"
#include "engine/CWorld.h"
#include "engine/CThingSearchTools.h"
#include "engine/CThingPhysical.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/NGraphicAppearance_CTCGraphicAppearance.h"
#include "engine/CPhysicsMeshObject.h"
#include "engine/CRightHandedSet.h"
#include "engine/CStringParser.h"
#include "engine/CMap.h"
#include "engine/CFilter_Bind3.h"
#include "engine/CThingFilter_OverlappingArea.h"
#include "engine/CThingFilter_HasNavigationInformation.h"
#include "engine/CThingFilter_IsInQuestOrNullQuest.h"
#ifdef FABLE_TEST_WITH_NAVIGATION_OWNERS
namespace std {template<> void __fastcall _Destroy(CNavigationAreaUpdate::CNavigationLayerUpdate*,CNavigationAreaUpdate::CNavigationLayerUpdate*); }
#endif
extern const CCharString NAVIGATION_TRANSITION_POINT;
extern const CCharString ACTION_POINT;
CCharString __fastcall operator+(const CCharString&,const char*);


#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifdef FABLE_TEST_WITH_NAVIGATION_OWNERS
static const char* str(const CCharString& value) {
    const char* const* const block=*reinterpret_cast<const char* const* const*>(&value);
    return block ? *block : "";
}
const CCharString NAVIGATION_TRANSITION_POINT("NAVIGATION_TRANSITION_POINT",-1);
const CCharString ACTION_POINT("ACTION_POINT",-1);
static unsigned wm[128],world[128],search[10],actor[128],gfx[30],physics[42],mapdata[0x1a80/4],mapSlots[30],physicsSlots[120];static unsigned which,passMask,navLayers,baseLayer,meshPresent,switchable,linesPer,actionMode,transitionMode,seed;
static unsigned visits[3],lookups[2],dummyLookups,helperLookups,mapCalls,baseCalls,meshCalls,actionCalls,parserCalls;
static C3DVector& actorPos = *reinterpret_cast<C3DVector*>(physics+3);
static float boundX,boundY,boundRadius;
static unsigned navCalls,actorSlots[80];
#else
struct Text {char* chars;unsigned length,capacity,fast,ref;char storage[80];};
static Text strings[256];static unsigned top;
static Text*& text(CCharString& s){return reinterpret_cast<Text*&>(s);}
static const Text* text(const CCharString& s){return reinterpret_cast<Text* const&>(s);}
static const char* str(const CCharString& s){return text(s)?text(s)->chars:"";}
static void init(CCharString& s,const char* p,unsigned n){assert(n<80&&top<256);Text* t=strings+top++;memcpy(t->storage,p,n);t->storage[n]=0;t->chars=t->storage;t->length=n;t->ref=1;t->capacity=n+1;t->fast=0;text(s)=t;}
inline CCharString::CCharString(){text(*this)=0;}
inline CCharString::CCharString(const CCharString& s){text(*this)=const_cast<Text*>(text(s));}
inline CCharString::CCharString(const char* s,long n){init(*this,s,n<0?strlen(s):n);}
inline CCharString::~CCharString(){}
inline const CCharString& CCharString::operator=(const CCharString& s){text(*this)=const_cast<Text*>(text(s));return *this;}
inline bool CCharString::operator!=(const CCharString& s)const{return strcmp(str(*this),str(s))!=0;}
inline CCharString CCharString::GetSubString(unsigned long first,unsigned long count)const{return CCharString(str(*this)+first,count);}
inline CCharString __fastcall operator+(const CCharString& s,const char* more){char buf[80];sprintf(buf,"%s%s",str(s),more);return CCharString(buf,-1);}
template<> inline long __fastcall CBasicString<char>::Compare(const char* a,const char* b){return strcmp(a,b);}
template<> inline bool CBasicString<char>::operator==(const char* b)const{return Compare(reinterpret_cast<const Text*>(this)->chars,b)==0;}
const CCharString NAVIGATION_TRANSITION_POINT("NAVIGATION_TRANSITION_POINT",-1);
const CCharString ACTION_POINT("ACTION_POINT",-1);
inline CBaseClass::CBaseClass(){}
inline CBaseClass::~CBaseClass(){}
static unsigned wm[128],world[128],search[10],actor[128],gfx[10],physics[4],mapdata[72],mapSlots[30],physicsSlots[120];static unsigned which,passMask,navLayers,baseLayer,meshPresent,switchable,linesPer,actionMode,transitionMode,seed;
static unsigned visits[3],lookups[2],dummyLookups,helperLookups,mapCalls,baseCalls,meshCalls,actionCalls,parserCalls;
static C3DVector actorPos;
static float boundX,boundY,boundRadius;
static unsigned navCalls,actorSlots[80];
inline void CTCPhysicsBase::GetBoundingInfo(C3DVector& centre,float& radius) const {
    assert(this==reinterpret_cast<const CTCPhysicsBase*>(physics));
    ++visits[0]; centre.X=boundX; centre.Y=boundY; centre.Z=7; radius=boundRadius;
}
#endif
struct HasNavigationVirtual {
    virtual bool layers() const {assert((const void*)this==physics);++navCalls;return (seed&16)!=0;}
};
struct BlockNavigationVirtual {
    virtual bool canBlock() const {assert((const void*)this==actor);++visits[1];return (passMask&2)!=0;}
};
static HasNavigationVirtual hasNav;
static BlockNavigationVirtual canBlock;

static C2DBoxI requested,mapArea;
struct ClassNode{ClassNode* next,*prev;CClass* value;};
static ClassNode classHead,classEntry,classEntry2;
#ifdef FABLE_TEST_WITH_NAVIGATION_OWNERS
static unsigned manager[10],heightmap[0x210/4];
struct TestTerrainCell { float height; unsigned char blend[5],flags,pad[2]; };
static TestTerrainCell landCells[9*6];
static void updateTerrain(unsigned scenario) {
    heightmap[0x10/4]=reinterpret_cast<unsigned>(landCells);
    heightmap[0x204/4]=8; heightmap[0x208/4]=5;
    mapdata[0x1a7c/4]=reinterpret_cast<unsigned>(heightmap);
    for(unsigned y=0;y<=5;++y) for(unsigned x=0;x<=8;++x)
        landCells[(5-y)*9+x].flags=((x+y+scenario)%3?2:0)|((x+scenario)%2==0?16:0);
}
template<class T>struct Vec{T *first,*last,*end;};
template<class T>static void push(std::vector<T>& dst,const T& val){Vec<T>& v=reinterpret_cast<Vec<T>&>(dst);unsigned n=v.last-v.first;if(v.last==v.end){unsigned capacity=2*n+1;T* p=static_cast<T*>(malloc(capacity*sizeof(T)));if(n)memcpy(p,v.first,n*sizeof(T));free(v.first);v.first=p;v.last=p+n;v.end=p+capacity;}new(v.last++) T(val);}
static const char* actionNames[]={"X","ACTION_POINT","ACTION_POINT_HOOK","ACTION_POINT","LONG_IGNORED_STRING"};

static unsigned listHead[3],listEntry[3],componentObject[1],componentSlots[4],stats[2][40],statsEntries[2][6][14];
static const char packedA[]="\x03\x00\x00X\x00" "ACTION_POINT\x00" "ACTION_POINT_HOOK\x00";
static const char packedB[]="\x03\x00\x00" "ACTION_POINT\x00" "LONG_IGNORED_STRING\x00";
static unsigned navCRC(const char* text) {
    unsigned value=0;while(*text){value^=(unsigned char)*text++;for(int bit=0;bit<8;++bit)value=(value>>1)^((value&1)?0xedb88320:0);}
    return value;
}
struct GraphicsComponentSlot {
    virtual void append(void* out)const {
        assert((const void*)this==componentObject);++lookups[0];
        unsigned** span=(unsigned**)out;
        assert(span[0]==span[1] && span[2]-span[0]>=12);
        if(actionMode) {
            for(unsigned i=0;i<3;++i){unsigned* dst=span[1];dst[0]=i;dst[1]=0x3f800000;dst[2]=0;span[1]+=3;}
        }
    }
};
static GraphicsComponentSlot graphicsComponentSlot;
static unsigned graphicsBank[240],graphicsBankRows[3],graphicsInfo[3][26],dataLOD[3][8],meshLOD[3][12];
extern "C" void* navGraphicsMeshBank(){return graphicsBank;}
unsigned long GFastOneOverSqrtTable[128];
static void configureGraphicNames(){
    for(unsigned i=0;i<2;++i) {
        const char* packed=i?packedB:packedA;stats[i][0x74/4]=(unsigned)packed;
        stats[i][0x4c/4]=(unsigned)statsEntries[i];unsigned distinct=i?2:3, count=0;
        const char* text=packed+3;
        for(unsigned k=0;k<distinct;++k) {
            bool base=!strcmp(text,"ACTION_POINT"),hook=!strcmp(text,"ACTION_POINT_HOOK");
            unsigned copies=(actionMode==1&&!i&&base)?3:1;
            for(unsigned t=0;t<copies;++t) {
                unsigned* entry=statsEntries[i][count++];
                entry[0]=navCRC(text);float* mat=(float*)(entry+1);memset(mat,0,48);mat[0]=mat[4]=mat[8]=1;
                mat[9]=hook?(actionMode==3?60.0f:3.0f):float(2+t);mat[10]=2.0f;
            }
            text+=strlen(text)+1;
        }
        stats[i][0x50/4]=count;
        for(unsigned j=0;j<count;++j)for(unsigned k=count-1;k>j;--k)if(statsEntries[i][k][0]<statsEntries[i][k-1][0]) {
            unsigned temp[14];memcpy(temp,statsEntries[i][k-1],56);memcpy(statsEntries[i][k-1],statsEntries[i][k],56);memcpy(statsEntries[i][k],temp,56);
        }
    }
}
static unsigned graphicStatsRefs[3][3];
static unsigned renderActor[96],renderPhysics[96],renderSlots[120];
struct RenderOrientation {
    virtual const void* axes()const{assert((const void*)this==renderPhysics);static const float orientation[]={0,0,1,0,-1,0};return orientation;}
};
static RenderOrientation renderOrientation;
static void setupGraphicMeshes(){
    gfx[1]=(unsigned)renderActor; *(float*)(gfx+0x34/4)=100.0f;renderActor[0x60/4]=(unsigned)renderPhysics;
    renderPhysics[0]=(unsigned)renderSlots;renderSlots[72]=(*reinterpret_cast<unsigned**>(&renderOrientation))[0];

    gfx[0x3c/4]=(unsigned)listHead;listHead[0]=listHead[1]=(unsigned)listEntry;listEntry[0]=listEntry[1]=(unsigned)listHead;listEntry[2]=(unsigned)componentObject;
    componentObject[0]=(unsigned)componentSlots;componentSlots[2]=(*reinterpret_cast<unsigned**>(&graphicsComponentSlot))[0];
    graphicsBank[0x380/4]=(unsigned)graphicsBankRows;graphicsBank[0x384/4]=graphicsBank[0x388/4]=(unsigned)(graphicsBankRows+3);
    for(unsigned m=0;m<3;++m){graphicsBankRows[m]=(unsigned)graphicsInfo[m];graphicsInfo[m][3]=(unsigned)dataLOD[m];graphicsInfo[m][20]=1;dataLOD[m][2]=(unsigned)meshLOD[m];dataLOD[m][6]=(unsigned)meshLOD[m];meshLOD[m][7]=(unsigned)stats[m?m-1:0];graphicStatsRefs[m][0]=32;graphicStatsRefs[m][2]=meshLOD[m][7];meshLOD[m][8]=(unsigned)graphicStatsRefs[m];}
    for(unsigned i=0;i<128;++i){float a=(i<64?2.0f:1.0f)*(1.0f+((i&63)+0.5f)/64.0f);
        float value=1.0f/(float)sqrt(a);unsigned bits;memcpy(&bits,&value,4);GFastOneOverSqrtTable[i]=(bits>>15)&255;}
}
static const char* transitionNames[]={"X","NAVIGATION_TRANSITION_POINT","NAVIGATION_TRANSITION_POINT","NAVIGATION_TRANSITION_POINT_2_3","NAVIGATION_TRANSITION_POINT_2_3","A_STRING_THAT_IS_NOT_A_TRANSITION_POINT"};
struct NavigationMeshPoint { CCharString name; float position[3]; long bone; };
static NavigationMeshPoint helperPoints[6];
static unsigned meshLayers[4][3];
static C2DLineF meshLines[4][2];
static unsigned meshData[0xc0/4];
static unsigned meshBank[256],bankInfo[8],bankData[16],bankRows[1];
extern "C" void* worldMeshThingManager(){return manager;}
struct OrientationSlot {
    virtual const void* axes() const {
        assert((const void*)this==physics);++meshCalls;
        static const float identity[6]={0,0,1,0,-1,0};
    meshData[4]=reinterpret_cast<unsigned>(helperPoints);
    meshData[5]=reinterpret_cast<unsigned>(helperPoints+(transitionMode?6:0));
    meshData[6]=reinterpret_cast<unsigned>(helperPoints+6);
    for(unsigned i=1;i<5;++i){
        helperPoints[i].position[0]=(transitionMode==2&&i==3)?60.0f:float(i);
        helperPoints[i].position[0]-=actorPos.X;
        helperPoints[i].position[1]=2.0f-actorPos.Y;helperPoints[i].position[2]=-actorPos.Z;
    }
        meshData[0x48/4]=(unsigned)meshLayers;
        meshData[0x4c/4]=(unsigned)(meshLayers+navLayers);
        meshData[0x50/4]=(unsigned)(meshLayers+4);
        for(unsigned level=0;level<navLayers;++level) {
            meshLayers[level][0]=(unsigned)(meshLines[level]);
            meshLayers[level][1]=(unsigned)(meshLines[level]+linesPer);
            meshLayers[level][2]=(unsigned)(meshLines[level]+2);
            for(unsigned j=0;j<linesPer;++j) {
                C2DLineF& line=meshLines[level][j];
                line.Point1.X=float(level)-actorPos.X;line.Point1.Y=float(j)-actorPos.Y;
                line.Point2.X=float(j+1)-actorPos.X;line.Point2.Y=float(level+2)-actorPos.Y;
            }
        }
        return identity;
    }
};
static OrientationSlot orientationSlot;
static void setupMeshBank(){
    manager[9]=(unsigned)world;
    world[15]=(unsigned)meshBank;
    meshBank[0x380/4]=(unsigned)bankRows;
    meshBank[0x384/4]=meshBank[0x388/4]=(unsigned)(bankRows+1);
    bankRows[0]=(unsigned)bankInfo;bankInfo[3]=(unsigned)bankData;bankData[9]=(unsigned)meshData;
    physicsSlots[72]=(*reinterpret_cast<unsigned**>(&orientationSlot))[0];
}
extern bool g_bMapNavigationLayers;
static unsigned currentGame[1],gameSlots[10],cachedVolumes[4],twoLayerKeys[2][3],layerVolumes[2][4];
static float leftPlane[4]={-1,0,0,-3},rightPlane[4]={1,0,0,2};
extern "C" void* navMainGame(){return currentGame;}
extern "C" long navSearchLayer(const CThingSearchTools* tools,const CThing* owner,const C3DVector& pos,const C2DBoxI& area) {
    assert(tools==reinterpret_cast<const CThingSearchTools*>(search));
    assert(area.TLX==long(pos.X)-1 && area.TLY==long(pos.Y)-1 && area.BRX==long(pos.X)+1 && area.BRY==long(pos.Y)+1);
    if(owner){assert(owner==reinterpret_cast<const CThing*>(actor));++baseCalls;return baseLayer;}
    ++actionCalls;return pos.X<3?2:3;
}
struct MapVirtual {virtual const CMap& getMap(long n)const {assert((n==0 || n==1)&&reinterpret_cast<const void*>(this)==wm);return *reinterpret_cast<const CMap*>(mapdata);} };
struct LayerMapSlots {
  virtual long number(const C3DVector&) const {assert((const void*)this==wm);++actionCalls;return 1;}
  virtual bool loaded(long n) const {assert((const void*)this==wm && n==1);return true;}
  virtual bool editor() const {assert((const void*)this==currentGame);return false;}
};
static LayerMapSlots layerMapSlots;
static void setupLayerMap() {
    unsigned* f=*reinterpret_cast<unsigned**>(&layerMapSlots);
    mapSlots[16]=f[0];mapSlots[10]=f[1];gameSlots[9]=f[2];
    currentGame[0]=(unsigned)gameSlots;mapdata[2]=(unsigned)cachedVolumes;cachedVolumes[0]=(unsigned)twoLayerKeys;
    cachedVolumes[1]=cachedVolumes[2]=(unsigned)(twoLayerKeys+2);
    twoLayerKeys[0][0]=2;twoLayerKeys[1][0]=3;
    for(unsigned i=0;i<2;++i){twoLayerKeys[i][1]=(unsigned)layerVolumes[i];layerVolumes[i][1]=(unsigned)(i?rightPlane:leftPlane);layerVolumes[i][2]=1;}
}
struct SphereData { unsigned long type[2]; C3DVector offset; float radius; };
static SphereData sphere;
struct PhysicsVirtual {virtual const void* getMesh() const {assert(reinterpret_cast<const void*>(this)==physics);++visits[0];*reinterpret_cast<float*>(sphere.type+1)=100.0f;return meshPresent?&sphere:0;}};
static MapVirtual mapVirtual;static PhysicsVirtual physicsVirtual;
struct StandaloneSearch : CThingSearchTools {
    using CThingSearchTools::PeekClassList;
};
int main(){setupGraphicMeshes();setupLayerMap();setupMeshBank();meshData[1]=32;for(unsigned j=0;j<6;++j)helperPoints[j].name=CCharString(transitionNames[j],-1);mapSlots[19]=(*reinterpret_cast<unsigned**>(&mapVirtual))[0];physicsSlots[93]=(*reinterpret_cast<unsigned**>(&physicsVirtual))[0];
    physicsSlots[42]=(*reinterpret_cast<unsigned**>(&hasNav))[0]; actorSlots[55]=(*reinterpret_cast<unsigned**>(&canBlock))[0];
    unsigned mapInfo[20]={0};wm[0]=reinterpret_cast<unsigned>(mapSlots);wm[2]=reinterpret_cast<unsigned>(world);wm[8]=reinterpret_cast<unsigned>(mapInfo);world[8]=reinterpret_cast<unsigned>(search);physics[0]=reinterpret_cast<unsigned>(physicsSlots);
    actor[0x60/4]=reinterpret_cast<unsigned>(physics);search[2]=reinterpret_cast<unsigned>(manager);manager[6]=reinterpret_cast<unsigned>(&classHead);updateTerrain(0);new(actor+0x58/4) CCharString();assert(meshData[1]==32);for(seed=0;seed<8192;++seed){g_bMapNavigationLayers=(seed&4)!=0;updateTerrain(seed);
        requested.Initialise(0,0,8,5);long trim=long(seed%3);mapArea.Initialise(-1,-1,8-trim,5-trim);memcpy(mapInfo,&mapArea,16);int width=8-trim,height=5-trim;
        memset(actor,0,sizeof(actor));actor[0x60/4]=reinterpret_cast<unsigned>(physics);actor[0x64/4]=reinterpret_cast<unsigned>(gfx);actor[6]=0xa4234512;actor[7]=0xfefe0012;
        ((unsigned char*)actor)[0x91]=((seed%5)?0x0c:static_cast<unsigned char>(seed%64));switchable=(seed>>3)&1;if(switchable)actor[0x2c/4]=0x2000000;
        bool included=((((unsigned char*)actor)[0x91]&0x2d)==0xc);bool hasActor=seed%9!=0;classHead.next=classHead.prev=hasActor?&classEntry:&classHead;classEntry.next=classEntry.prev=&classHead;classEntry.value=reinterpret_cast<CClass*>(actor);unsigned actors=hasActor?1+unsigned((seed&32)!=0):0;if(actors==2){classEntry2.value=classEntry.value;classEntry.next=&classEntry2;classEntry2.prev=&classEntry;classEntry2.next=&classHead;classHead.prev=&classEntry2;}
        passMask=seed%7?7:((seed/7)%8);actor[0]=reinterpret_cast<unsigned>(actorSlots);*reinterpret_cast<CCharString*>(actor+0x58/4)=CCharString((passMask&4)?((seed%3==0)?"":(seed%3==1)?"NULL":"Quest"):"OTHER",-1);
#else
static ClassNode* headPtr=&classHead;
inline const std::list<CClass*>& CThingSearchTools::PeekClassList()const{assert(this==reinterpret_cast<CThingSearchTools*>(search));return reinterpret_cast<const std::list<CClass*>&>(headPtr);}
inline bool CThingFilter_IsInQuestOrNullQuest::operator()(const CThing& p)const{assert(&p==reinterpret_cast<CThing*>(actor));++visits[2];return (passMask&4)!=0;}
inline const C3DVector& CThing::GetPos()const{assert(this==reinterpret_cast<const CThing*>(actor));return actorPos;}
inline long CWorldMap::GetNavigationLayerAt(const C3DVector& p,const CThing* owner)const{assert(this==reinterpret_cast<const CWorldMap*>(wm));if(owner){assert(owner==reinterpret_cast<CThing*>(actor));++baseCalls;return baseLayer;}++actionCalls;return p.X<3?2:3;}
inline long CThingPhysical::GetNoNavCollisionLineLists()const{assert(this==reinterpret_cast<CThingPhysical*>(actor));return navLayers;}
template<class T>struct Vec{T *first,*last,*end;};
template<class T>static void push(std::vector<T>& dst,const T& val){Vec<T>& v=reinterpret_cast<Vec<T>&>(dst);unsigned n=v.last-v.first;if(v.last==v.end){unsigned capacity=2*n+1;T* p=static_cast<T*>(malloc(capacity*sizeof(T)));if(n)memcpy(p,v.first,n*sizeof(T));free(v.first);v.first=p;v.last=p+n;v.end=p+capacity;}new(v.last++) T(val);}
inline void CThingPhysical::GetNavCollisionLineList(std::vector<C2DLineF>& v,long layer)const{assert(this==reinterpret_cast<const CThingPhysical*>(actor));for(unsigned j=0;j<linesPer;++j){C2DLineF line;line.Point1.X=float(layer);line.Point1.Y=float(j);line.Point2.X=float(j+1);line.Point2.Y=float(layer+2);push(v,line);}}
static const char* actionNames[]={"X","ACTION_POINT","ACTION_POINT_HOOK","ACTION_POINT","LONG_IGNORED_STRING"};
static const char* transitionNames[]={"X","NAVIGATION_TRANSITION_POINT","NAVIGATION_TRANSITION_POINT","NAVIGATION_TRANSITION_POINT_2_3","NAVIGATION_TRANSITION_POINT_2_3","A_STRING_THAT_IS_NOT_A_TRANSITION_POINT"};
inline void NGraphicAppearance::CTCGraphicAppearance::GetAllDummyObjectNames(std::vector<CCharString>& v)const{assert(this==reinterpret_cast<CTCGraphicAppearance*>(gfx));++lookups[0];for(unsigned j=0;j<(actionMode?5u:0u);++j)push(v,CCharString(actionNames[j],-1));}
inline bool NGraphicAppearance::CTCGraphicAppearance::GetDummyObject(const CCharString& s,long index,unsigned long offset,C3DVector& pos,CRightHandedSet&,float scale)const{assert(!offset&&scale==1);unsigned j=dummyLookups++%3;assert(index==long(j==2?2:0));bool suffixed=j==1;assert(!strcmp(str(s),actionNames[suffixed?2:1]));pos.X=(actionMode==3&&j==1)?60.0f:float(2+j);pos.Y=2;pos.Z=0;return actionMode!=2||j!=2;}
inline CPhysicsMeshObject::~CPhysicsMeshObject(){}
inline CPhysicsMeshObject CTCPhysicsBase::GetPhysicsMeshObject()const{assert(this==reinterpret_cast<const CTCPhysicsBase*>(physics));++meshCalls;unsigned raw[16]={0};return *reinterpret_cast<CPhysicsMeshObject*>(raw);}
inline void CPhysicsMeshObject::GetAllHelperPointNames(std::vector<CCharString>& v)const{++lookups[1];for(unsigned j=0;j<(transitionMode?6u:0u);++j)push(v,CCharString(transitionNames[j],-1));}
inline C3DVector CPhysicsMeshObject::GetHelperPointPositionStatic(const CCharString& s,long index)const{unsigned j=helperLookups++%4;assert(j<4&&index==long(j%2)&&!strcmp(str(s),transitionNames[j+1]));C3DVector p;p.X=(transitionMode==2&&j==2)?60:float(j+1);p.Y=2;p.Z=0;return p;}
inline CStringParser::CStringParser(const CCharString& s,void (__fastcall* callback)(const CCharString&),const CCharString&,long){assert(!callback);String=str(s);++parserCalls;}
inline bool CStringParser::SkipPastString(const CCharString& s){const char* p=strstr(String,str(s));if(!p)return false;String=p+strlen(str(s));return true;}
inline long CStringParser::ReadAsInteger(){char* next;long n=strtol(String,&next,10);String=next;return n;}
inline bool CMap::IsPassableAt(const C2DCoordI& pt)const{++mapCalls;return (pt.X+pt.Y+seed)%3!=0;}
inline bool CMap::IsPrefNavAt(const C2DCoordI& pt)const{return (pt.X+seed)%2==0;}
namespace std {
template<> inline void vector<unsigned char>::_M_fill_insert(unsigned char* pos,unsigned n,const unsigned char& val){assert(pos==_M_finish);for(unsigned j=0;j<n;++j)push(*this,val);}
template<> inline void vector<CNavigationAreaUpdate::CNavigationLayerUpdate>::_M_fill_insert(CNavigationAreaUpdate::CNavigationLayerUpdate* pos,unsigned n,const CNavigationAreaUpdate::CNavigationLayerUpdate& val){assert(pos==_M_finish);typedef CNavigationAreaUpdate::CNavigationLayerUpdate Layer;Vec<Layer>& v=reinterpret_cast<Vec<Layer>&>(*this);unsigned count=v.last-v.first;if(v.end-v.last<int(n)){Layer* p=(Layer*)malloc((n+count)*sizeof(Layer));if(count)memcpy(p,v.first,count*sizeof(Layer));free(v.first);v.first=p;v.last=p+count;v.end=v.last+n;}for(unsigned i=0;i<n;++i)new(v.last++)Layer;}
}
namespace std {
template<> inline list<C2DLineF>::iterator list<C2DLineF>::erase(iterator first,iterator last) {
    while(first!=last) erase(first++);
    return last;
}
typedef CNavigationAreaUpdate::CNavigationLayerUpdate TestedLayer;
template<> TestedLayer* __fastcall __copy(TestedLayer*, TestedLayer*, TestedLayer*,const random_access_iterator_tag&,int*);
template vector<C2DLineF>& vector<C2DLineF>::operator=(const vector<C2DLineF>&);
template vector<CNavigationAreaUpdate::CSwitchableBlockage>& vector<CNavigationAreaUpdate::CSwitchableBlockage>::operator=(const vector<CNavigationAreaUpdate::CSwitchableBlockage>&);
}
static void checkLayerCopies(unsigned scenario) {
    typedef CNavigationAreaUpdate::CNavigationLayerUpdate Layer;
    typedef CNavigationAreaUpdate::CSwitchableBlockage Block;
    Layer source[2], destination[2];
    unsigned count=scenario%3;
    for(unsigned i=0;i<2;++i) {
        for(unsigned k=0;k<(scenario+i)%6;++k) {
            C2DLineF line;
            line.Point1.X=float(k+13*i);
            line.Point1.Y=float(scenario);
            line.Point2=line.Point1;
            push(source[i].LineList,line);
        }
        for(k=0;k<(scenario/5+i)%4;++k) {
            Block block;
            block.UniqueID=0x1122334400000000ui64+scenario+k;
            for(unsigned n=0;n<(scenario+k)%4;++n) {
                C2DLineF line;
                line.Point1.X=float(n+k);
                line.Point1.Y=float(scenario);
                line.Point2=line.Point1;
                block.LineList.push_back(line);
            }
            push(source[i].SwitchableBlockages,block);
        }
        if(scenario&4) destination[i]=source[i];
        if(scenario&8) destination[i]=source[0];
    }
    Layer* end=std::__copy(source,source+count,destination,std::random_access_iterator_tag(),(int*)0);
    assert(end==destination+count);
    for(i=0;i<count;++i) {
        const Layer& src=source[i];
        Layer& out=destination[i];
        assert(out.LineList.size()==src.LineList.size());
        for(unsigned k=0;k<out.LineList.size();++k) {
            assert(out.LineList[k].Point1.X==src.LineList[k].Point1.X);
            out.LineList[k].Point1.X+=31;
            assert(out.LineList[k].Point1.X!=src.LineList[k].Point1.X);
        }
        assert(out.SwitchableBlockages.size()==src.SwitchableBlockages.size());
        for(k=0;k<out.SwitchableBlockages.size();++k) {
            Block& left=out.SwitchableBlockages[k];
            const Block& right=src.SwitchableBlockages[k];
            assert(left.UniqueID==right.UniqueID);
            std::list<C2DLineF>::iterator l=left.LineList.begin();
            std::list<C2DLineF>::const_iterator v=right.LineList.begin();
            for(;l!=left.LineList.end() && v!=right.LineList.end();++l,++v) {
                assert(l->Point1.X==v->Point1.X);
                l->Point1.X+=27;
                assert(l->Point1.X!=v->Point1.X);
            }
            assert(l==left.LineList.end() && v==right.LineList.end());
        }
    }
}
struct MapVirtual {virtual const CMap& getMap(long n) const {assert(n==0&&reinterpret_cast<const void*>(this)==wm);return *reinterpret_cast<const CMap*>(mapdata);}};
struct PhysicsVirtual {virtual const void* getMesh() const {assert(reinterpret_cast<const void*>(this)==physics);return meshPresent?physics:0;}};
static MapVirtual mapVirtual;static PhysicsVirtual physicsVirtual;
struct StandaloneSearch : CThingSearchTools {
    using CThingSearchTools::PeekClassList;
};
static void checkFixtures() {
    unsigned start=top;
    {
        CCharString action("ACTION_POINT",-1),copy(action),empty;
        empty=copy;
        assert(!(empty!=action));
        assert(!strcmp(str(action.GetSubString(0,6)),"ACTION"));
        assert(!strcmp(str(action+"_TEST"),"ACTION_POINT_TEST"));
        assert(*reinterpret_cast<CBasicString<char>*>(text(action))=="ACTION_POINT");
        CCharString parserText("Quest17",-1);
        CStringParser parser(parserText,0,empty,0);
        assert(parser.SkipPastString(CCharString("Quest",-1)) && parser.ReadAsInteger()==17);
        assert(&reinterpret_cast<StandaloneSearch*>(search)->PeekClassList()==reinterpret_cast<std::list<CClass*>*>(&headPtr));
        passMask=4;
        CThingPhysical& physical=*reinterpret_cast<CThingPhysical*>(actor);
        assert(CThingFilter_IsInQuestOrNullQuest(empty)(physical));
        assert(&physical.GetPos()==&actorPos);
        const CWorldMap& map=*reinterpret_cast<CWorldMap*>(wm);
        assert(map.GetNavigationLayerAt(actorPos,&physical)==(long)baseLayer);
        navLayers=1; linesPer=2;
        std::vector<C2DLineF> lines;
        assert(physical.GetNoNavCollisionLineLists()==1);
        physical.GetNavCollisionLineList(lines,3);assert(lines.size()==2 && lines[1].Point1.Y==1);
        C3DVector centre; float radius=0;
        const CTCPhysicsBase& phys=*reinterpret_cast<CTCPhysicsBase*>(physics);
        phys.GetBoundingInfo(centre,radius);assert(radius==boundRadius);
        NGraphicAppearance::CTCGraphicAppearance& graphics=*reinterpret_cast<NGraphicAppearance::CTCGraphicAppearance*>(gfx);
        std::vector<CCharString> names;
        actionMode=1;dummyLookups=0;graphics.GetAllDummyObjectNames(names);assert(names.size()==5);
        C3DVector point; float frame[16]={0};
        assert(graphics.GetDummyObject(action,0,0,point,*reinterpret_cast<CRightHandedSet*>(frame),1));
        CPhysicsMeshObject mesh=phys.GetPhysicsMeshObject();
        std::vector<CCharString> helpers;
        transitionMode=1;helperLookups=0;mesh.GetAllHelperPointNames(helpers);assert(helpers.size()==6);
        assert(mesh.GetHelperPointPositionStatic(helpers[1],0).X==1);
        C2DCoordI pos;pos.X=1;pos.Y=1;
        const CMap& terrain=*reinterpret_cast<CMap*>(mapdata);
        assert(terrain.IsPassableAt(pos) && !terrain.IsPrefNavAt(pos));
        CNavigationAreaUpdate tmp;
        tmp.TopologyWeights.resize(1);tmp.NavigationLayers.resize(1);
        assert(tmp.TopologyWeights[0]==0 && tmp.NavigationLayers.size()==1);
    }
    top=start;
}
int main(){mapSlots[19]=(*reinterpret_cast<unsigned**>(&mapVirtual))[0];physicsSlots[93]=(*reinterpret_cast<unsigned**>(&physicsVirtual))[0];
    physicsSlots[42]=(*reinterpret_cast<unsigned**>(&hasNav))[0]; actorSlots[55]=(*reinterpret_cast<unsigned**>(&canBlock))[0];
    unsigned mapInfo[20]={0};wm[0]=reinterpret_cast<unsigned>(mapSlots);wm[2]=reinterpret_cast<unsigned>(world);wm[8]=reinterpret_cast<unsigned>(mapInfo);world[8]=reinterpret_cast<unsigned>(search);physics[0]=reinterpret_cast<unsigned>(physicsSlots);
    checkFixtures();unsigned fixed=top;for(seed=0;seed<8192;++seed){top=fixed;checkLayerCopies(seed);
        requested.Initialise(0,0,8,5);long trim=long(seed%3);mapArea.Initialise(-1,-1,8-trim,5-trim);memcpy(mapInfo,&mapArea,16);int width=8-trim,height=5-trim;
        memset(actor,0,sizeof(actor));actor[0x60/4]=reinterpret_cast<unsigned>(physics);actor[0x64/4]=reinterpret_cast<unsigned>(gfx);actor[6]=0xa4234512;actor[7]=0xfefe0012;
        ((unsigned char*)actor)[0x91]=((seed%5)?0x0c:static_cast<unsigned char>(seed%64));switchable=(seed>>3)&1;if(switchable)actor[0x2c/4]=0x2000000;
        bool included=((((unsigned char*)actor)[0x91]&0x2d)==0xc);bool hasActor=seed%9!=0;classHead.next=classHead.prev=hasActor?&classEntry:&classHead;classEntry.next=classEntry.prev=&classHead;classEntry.value=reinterpret_cast<CClass*>(actor);unsigned actors=hasActor?1+unsigned((seed&32)!=0):0;if(actors==2){classEntry2.value=classEntry.value;classEntry.next=&classEntry2;classEntry2.prev=&classEntry;classEntry2.next=&classHead;classHead.prev=&classEntry2;}
        passMask=seed%7?7:((seed/7)%8);actor[0]=reinterpret_cast<unsigned>(actorSlots);
#endif
        bool typeMatches=seed%13!=0;
        actor[0x6c/4]=typeMatches?3u:unsigned(seed%3);
        bool hasPhysics=seed%17!=0;
        if(!hasPhysics)actor[0x60/4]=0;
        boundRadius=float((seed/3)%3)+((seed&8)?0.25f:0.0f);
        long grow=long(boundRadius)+((seed&8)?1:0);
        boundX=2.0f; boundY=2.0f;
        if(passMask&1) {
            if(seed&64) boundX=float(-grow);
            if(seed&128) boundY=float(4+grow);
        } else {
            if(seed&1) boundX=float(8+grow);
            else boundY=float(-grow-1);
        }
#ifdef FABLE_TEST_WITH_NAVIGATION_OWNERS
        actorPos.X=boundX; actorPos.Y=boundY; actorPos.Z=7.0f-boundRadius;
        *reinterpret_cast<float*>(physics+0x34/4)=boundRadius;
        sphere.offset.X=0.0f; sphere.offset.Y=0.0f; sphere.offset.Z=boundRadius; sphere.radius=boundRadius;
        bool overlap=boundX>=-grow && boundX<8+grow && boundY>=-grow && boundY<5+grow;
        bool selected=hasActor && included && typeMatches && hasPhysics && overlap && ((passMask&6)==6);navLayers=seed%4;baseLayer=(seed/4)%3;meshPresent=(seed%4)!=0;linesPer=(seed/5)%3;actionMode=(seed/3)%4;transitionMode=(seed/11)%3;configureGraphicNames();
        memset(visits,0,sizeof(visits));memset(lookups,0,sizeof(lookups));navCalls=dummyLookups=helperLookups=baseCalls=mapCalls=meshCalls=actionCalls=parserCalls=0;
        CNavigationAreaUpdate output;unsigned prior=seed%3,existingWeights=(seed%3)*24;
        output.NavigationLayers.resize(prior);for(unsigned i=0;i<prior;++i){C2DVector at;at.X=-5;at.Y=-6;push(output.ActionPoints,CNavigationPosition(at,-8));push(output.TransitionPoints,CNavigationTransitionPoint(at,-5,-9));}
        for(i=0;i<existingWeights;++i)push(output.TopologyWeights,static_cast<unsigned char>(31));
        CCharString section("Quest",-1);reinterpret_cast<const CWorldMap*>(wm)->GetMapNavigationAreaUpdateInfo(0,requested,section,output);
        unsigned tested=actors*unsigned(included&&typeMatches&&hasPhysics);
        assert(visits[0]==tested+actors*unsigned(selected)*(2+navLayers)+meshCalls && navCalls==tested*unsigned(overlap));
        assert(visits[1]==navCalls);
        assert(meshData[1]==32);assert(baseCalls==actors*unsigned(selected)&&lookups[0]==actors*unsigned(selected)*(1+(actionMode==1?5:actionMode?3:0))&&meshCalls==actors*unsigned(selected&&meshPresent)*(1+navLayers+unsigned(!switchable)));

#else
        bool overlap=boundX>=-grow && boundX<8+grow && boundY>=-grow && boundY<5+grow;
        bool selected=hasActor && included && typeMatches && hasPhysics && overlap && ((passMask&6)==6);navLayers=seed%4;baseLayer=(seed/4)%3;meshPresent=(seed%4)!=0;linesPer=(seed/5)%3;actionMode=(seed/3)%4;transitionMode=(seed/11)%3;
        memset(visits,0,sizeof(visits));memset(lookups,0,sizeof(lookups));navCalls=dummyLookups=helperLookups=baseCalls=mapCalls=meshCalls=actionCalls=parserCalls=0;
        CNavigationAreaUpdate output;unsigned prior=seed%3,existingWeights=(seed%3)*24;
        for(unsigned i=0;i<prior;++i){CNavigationAreaUpdate::CNavigationLayerUpdate old;push(output.NavigationLayers,old);C2DVector at;at.X=-5;at.Y=-6;push(output.ActionPoints,CNavigationPosition(at,-8));push(output.TransitionPoints,CNavigationTransitionPoint(at,-5,-9));}
        for(i=0;i<existingWeights;++i)push(output.TopologyWeights,static_cast<unsigned char>(31));
        CCharString section("Quest",-1);reinterpret_cast<const CWorldMap*>(wm)->GetMapNavigationAreaUpdateInfo(0,requested,section,output);
        unsigned tested=actors*unsigned(included&&typeMatches&&hasPhysics);
        assert(visits[0]==tested && navCalls==tested*unsigned(overlap));
        assert(visits[1]==navCalls && visits[2]==navCalls*unsigned((passMask&2)!=0));
        assert(baseCalls==actors*unsigned(selected)&&lookups[0]==actors*unsigned(selected)&&meshCalls==actors*unsigned(selected&&!switchable&&meshPresent)&&lookups[1]==meshCalls);
        assert(dummyLookups==3*actors*unsigned(selected&&actionMode)&&helperLookups==4*meshCalls*unsigned(transitionMode!=0));
#endif
        unsigned expectedLayers=selected?navLayers+baseLayer:0;assert(output.NavigationLayers.size()==expectedLayers);
        for(unsigned i=0;i<expectedLayers;++i){const CNavigationAreaUpdate::CNavigationLayerUpdate& l=output.NavigationLayers[i];bool active=i>=baseLayer;
            assert(l.LineList.size()==(active&&!switchable?actors*linesPer:0));assert(l.SwitchableBlockages.size()==actors*unsigned(active&&switchable));
            if(active&&!switchable)for(unsigned k=0;k<l.LineList.size();++k){assert(l.LineList[k].Point1.X==float(i-baseLayer)&&l.LineList[k].Point1.Y==float(k%linesPer));}
            if(active&&switchable)for(unsigned k=0;k<actors;++k){const CNavigationAreaUpdate::CSwitchableBlockage& block=l.SwitchableBlockages[k];unsigned count=0;for(std::list<C2DLineF>::const_iterator it=block.LineList.begin();it!=block.LineList.end();++it){assert(it->Point1.X==float(i-baseLayer)&&it->Point1.Y==float(count));++count;}assert(count==linesPer&&block.UniqueID==0x12a4234512ui64);}}
#ifdef FABLE_TEST_WITH_NAVIGATION_OWNERS
        unsigned actionPer=selected?(actionMode==1?4:actionMode==2?2:actionMode==3?1:0):0,transitionPer=selected&&!switchable&&meshPresent&&transitionMode?4-unsigned(transitionMode==2):0;
        assert(output.ActionPoints.size()==prior+actors*actionPer&&output.TransitionPoints.size()==prior+actors*transitionPer);
        assert(actionCalls==actors*actionPer);
        for(i=0;i<prior;++i){assert(output.ActionPoints[i].Layer==-8&&output.TransitionPoints[i].Layer1==-5);}
        for(unsigned k=0;k<actors;++k){
            unsigned jOut=0;unsigned j;
            for(j=0;j<actionPer;++j){const CNavigationPosition& result=output.ActionPoints[prior+k*actionPer+j];float xpos=(j==3?3.0f:2.0f+float(j));if(!(result.Position.X==xpos&&result.Position.Y==2&&result.Layer==(xpos<3?2:3))){fprintf(stderr,"seed=%u mode=%u j=%u actual=%f,%f,%d expected=%f\n",seed,actionMode,j,(double)result.Position.X,(double)result.Position.Y,(int)result.Layer,(double)xpos);abort();};}
            jOut=0;for(j=0;j<4&&transitionPer;++j){if(transitionMode==2&&j==2)continue;const CNavigationTransitionPoint& result=output.TransitionPoints[prior+k*transitionPer+jOut++];assert(result.Position.X==float(1+j)&&result.Position.Y==2&&result.Layer1==(j<2?0:1)&&result.Layer2==(j<2?1:2));}}
        assert(output.TopologyWeights.size()==40);
        for(long y=0;y<5;++y)for(long x=0;x<8;++x){long lx=x+1,ly=y+1;unsigned expected=(x>=width||y>=height)?(unsigned(y*8+x)<existingWeights?31:0):((lx+ly+seed)%3==0?255:((lx+seed)%2==0?0:128));assert(output.TopologyWeights[y*8+x]==expected);}
    }printf("8192 independent native filtered-scan, map topology, switchable collision, action and transition scenarios\n00509a20_TEST PASS\n");return 0;}
#else
        unsigned actionPer=selected&&actionMode?3-unsigned(actionMode>=2):0,transitionPer=meshCalls&&transitionMode?4-unsigned(transitionMode==2):0;
        assert(output.ActionPoints.size()==prior+actors*actionPer&&output.TransitionPoints.size()==prior+actors*transitionPer);
        assert(actionCalls==actors*actionPer&&parserCalls==meshCalls*(transitionMode?2-unsigned(transitionMode==2):0));
        for(i=0;i<prior;++i){assert(output.ActionPoints[i].Layer==-8&&output.TransitionPoints[i].Layer1==-5);}
        for(unsigned k=0;k<actors;++k){
            unsigned jOut=0;for(unsigned j=0;j<3&&actionPer;++j){if((actionMode==2&&j==2)||(actionMode==3&&j==1))continue;
                const CNavigationPosition& result=output.ActionPoints[prior+k*actionPer+jOut++];assert(result.Position.X==float(2+j)&&result.Position.Y==2&&result.Layer==(j?3:2));}
            jOut=0;for(j=0;j<4&&transitionPer;++j){if(transitionMode==2&&j==2)continue;const CNavigationTransitionPoint& result=output.TransitionPoints[prior+k*transitionPer+jOut++];assert(result.Position.X==float(1+j)&&result.Position.Y==2&&result.Layer1==(j<2?0:1)&&result.Layer2==(j<2?1:2));}}
        assert(output.TopologyWeights.size()==40&&mapCalls==unsigned(width*height));
        for(long y=0;y<5;++y)for(long x=0;x<8;++x){long lx=x+1,ly=y+1;unsigned expected=(x>=width||y>=height)?(unsigned(y*8+x)<existingWeights?31:0):((lx+ly+seed)%3==0?255:((lx+seed)%2==0?0:128));assert(output.TopologyWeights[y*8+x]==expected);}
    }printf("8192 independent deep-copy and native filtered-scan, map topology, switchable collision, action and transition scenarios\n00509a20_TEST PASS\n");return 0;}
#endif
