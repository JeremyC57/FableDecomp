// 0078954d CThingSearchTools::GetAllThingsInRoughArea, 354 retail bytes.
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Layout: shared CThingSearchTools donor has a 16-byte debug vector at +0xc;
// retail uses the first three words (12-byte STLport vector). No trailing
// donor member is accessed. CThing's retail type flags are +0x6c (PDB +0x7c).
// Local helper/global names carrying addresses remain descriptive pending PDB proof.
#include "fable_compiler.h"
// Name fix (NF103, round 10): the rough-area search statics are CThingSearchTools members (Ego_d.pdb ?NoLookups@CThingSearchTools@@2KA
//   0x013B89A8, ?NoThingsScanned@CThingSearchTools@@2KA 0x013B89AC, ?SearchID@CThingSearchTools@@2KA 0x013B89B0), declared by the shared
//   header (opt-in FABLE_RETAIL_CTHINGSEARCHTOOLS_STATICS). They were the globals ?CThingSearchTools::NoLookups@@3JA / ?CThingSearchTools::NoThingsScanned@@3JA /
//   ?CThingSearchTools::SearchID@@3KA.
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_STATICS
#include "engine/CThingSearchTools.h"
#include "engine/CBaseObject.h"
#include "engine/CTCMapwho.h"
#include "engine/CTCBase.h"
#include <stddef.h>
#include <new>
struct FalseType {FalseType(){}};
extern "C" void* __cdecl memmove(void*,const void*,size_t); // 0x00bfeae6
FABLE_FORCEINLINE void* CopyTrivial(const void* first,const void* last,void* result) {
 return last==first ? result : (char*)memmove(result,first,(const char*)last-(const char*)first)+((const char*)last-(const char*)first);
}
template<class T> struct RetailVector {
 T* Start;T* Finish;T* End;
 struct iterator {
  T* Ptr;
  explicit iterator(T* p):Ptr(p){}
  iterator(const iterator& other):Ptr(other.Ptr){}
  FABLE_FORCEINLINE T& operator*()const{return *Ptr;}
  FABLE_FORCEINLINE iterator& operator++(){++Ptr;return *this;}
  FABLE_FORCEINLINE bool operator!=(const iterator& other)const{return Ptr!=other.Ptr;}
  FABLE_FORCEINLINE iterator& operator+=(int n){Ptr+=n;return *this;}
  FABLE_FORCEINLINE iterator operator+(int n)const{iterator r(*this);r+=n;return r;}
 };
 FABLE_FORCEINLINE iterator begin()const{return iterator(Start);}
 FABLE_FORCEINLINE iterator end()const{return iterator(Finish);}
 FABLE_FORCEINLINE T& operator[](unsigned int n)const{return Start[n];}
 void _M_insert_overflow(T*,const T&,const FalseType&,unsigned int,bool); // 0x0049c370 for CThing*
 FABLE_FORCEINLINE void push_back(const T& value){if(Finish!=End){new(Finish)T(value);++Finish;}else _M_insert_overflow(Finish,value,FalseType(),1,true);}
 T* erase(T*,T*); // 0x00436a80 for AreaMaps
 FABLE_FORCEINLINE void clear(){erase(Start,Finish);}
};
class CThing:public CBaseObject { public:
 unsigned char BeforeType[0x6c-sizeof(CBaseObject)];unsigned long ThingTypeFlags;
 enum {ThingTypeMask=0};
};
template<class T> FABLE_FORCEINLINE bool IsThingOfType(const CThing* thing){unsigned long mask=T::ThingTypeMask;return (thing->ThingTypeFlags&mask)==mask;}
class CThingGameObject;
// Same-TU non-inlined STLport overflow model. Only GetAllThingsInRoughArea
// is graded; this body gives RTM the original non-escaping value-reference fact.
extern "C" void* __cdecl malloc(unsigned int);
extern "C" void __cdecl free(void*);
// CBaseIntelligentPointer/CBaseObjectPointer names and members recovered from PDB;
// a genuine virtual destructor supplies the vptr. No hand-written vtable slots.
struct CBaseObjectPointer {CBaseObject* object;unsigned long refcount;};
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"
struct ThingVector:RetailVector<CIntelligentPointer<CThing> > {
 void push_back(const CIntelligentPointer<CThing>&); // 0x004ad520
 void clear(){while(Finish!=Start){--Finish;Finish->~CIntelligentPointer<CThing>();}}
};
class CThingPhysical:public CThing { public:enum {ThingTypeMask=3};};
class CThingGameObject:public CThingPhysical { public:enum {ThingTypeMask=7};};
class CThingCreatureBase:public CThingGameObject { public:enum {ThingTypeMask=15};};
class CThingAICreature:public CThingCreatureBase { public:enum {ThingTypeMask=31};};
class CThingObject:public CThingGameObject { public:enum {ThingTypeMask=0x807};};
class C2DBoxI { public:
 long TLX,TLY,BRX,BRY;
 C2DBoxI(){}
 C2DBoxI(const C2DBoxI& v):TLX(v.TLX),TLY(v.TLY),BRX(v.BRX),BRY(v.BRY){}
 FABLE_FORCEINLINE long Width()const{return BRX-TLX;}
 FABLE_FORCEINLINE long Height()const{return BRY-TLY;}
};
struct CMapwhoNode {CTCMapwho* PMapwho;CMapwhoNode* PNext;CMapwhoNode* PPrevious;CThingMapCell* PCell;};
struct CThingMapCell {CMapwhoNode* PFirstNode;};
namespace NThingMap {
struct C2DExtentsI {long X,Y;};
class CMapwhoLevelInfo { public:long Size;C2DExtentsI Extents;long ScaleShift;long NoThings;};
class CThingMap { public:
 long Padding;RetailVector<CMapwhoLevelInfo> MapwhoLevelInfo;
 CThingMapManager* Manager;RetailVector<RetailVector<CThingMapCell> > Cells;
 C2DBoxI Area;long NoThings;
 CThingMapCell& GetCell(unsigned char,unsigned long,unsigned long); // 0x00436830
};
}
struct CLayerInfo {long Size;long ScaleShift;unsigned long UsedColour,UnusedColour;};
// Naming (NF485 hand): 0x013BA848 ?MaxLayers@NThingMap@@3JA (was ?g_NoMapwhoLevels@NThingMap@@3JA, DATA, long both)
namespace NThingMap {extern long MaxLayers;} // 0x013ba848
extern CLayerInfo LayerInfo_0137dad8[]; // Original variable spelling unrecovered.
class CThingFilter_None { public:FABLE_FORCEINLINE bool operator()(const CThing&)const{return true;}};
class CThingFilter_IsThingAbleToBeEngagedInCombat { public:bool operator()(const CThing&)const;}; // 0x006a7580
struct Filters {CThingFilter_None* F0;CThingFilter_IsThingAbleToBeEngagedInCombat* F1;
 FABLE_FORCEINLINE bool operator()(const CThingCreatureBase& p)const{return (*F0)(p)&&(*F1)(p);}
};
struct CThingSearchTools_Calls {
 CWorldMap* WorldMap;
 CThingMapManager* PThingMapManager;
 CThingManager* ThingManager;
 mutable RetailVector<NThingMap::CThingMap*> AreaMaps;
 void GetAllThingMapsInArea(const C2DBoxI&,RetailVector<NThingMap::CThingMap*>&)const;
 C2DBoxI ClipAndConvertWorldMapAreaToLocalArea(const NThingMap::CThingMap&,const C2DBoxI&)const;
 C2DBoxI GetMapwhoArea(const NThingMap::CThingMap&,long,const C2DBoxI&)const; // 0x00436500
 void GetAllThingsInRoughArea(const C2DBoxI&,const Filters&,ThingVector&)const;
};
// Actual out-of-line helper body exposes its non-escaping result and input references.
// This helper is a semantic dependency; only the assigned search leaf is graded.
#pragma auto_inline(off)
C2DBoxI CThingSearchTools_Calls::GetMapwhoArea(const NThingMap::CThingMap&,long layer,const C2DBoxI& b)const{
 long shift=LayerInfo_0137dad8[layer].ScaleShift;C2DBoxI r;r.TLX=b.TLX>>shift;r.TLY=b.TLY>>shift;r.BRX=((b.BRX-1)>>shift)+1;r.BRY=((b.BRY-1)>>shift)+1;return r;
}
#pragma auto_inline(on)
void CThingSearchTools_Calls::GetAllThingsInRoughArea(const C2DBoxI& area,const Filters& filter,ThingVector& result)const {
 GetAllThingMapsInArea(area,AreaMaps);
 ++CThingSearchTools::NoLookups;CThingSearchTools::NoThingsScanned=0;++CThingSearchTools::SearchID;
 for(RetailVector<NThingMap::CThingMap*>::iterator m=AreaMaps.begin();m!=AreaMaps.end();++m) {
  NThingMap::CThingMap* map=*m;C2DBoxI bounds=ClipAndConvertWorldMapAreaToLocalArea(*map,area);
  for(long layer=0;layer<NThingMap::MaxLayers;++layer) {
   const C2DBoxI scaled=GetMapwhoArea(*map,layer,bounds);
   if(scaled.Width()!=0 && scaled.Height()!=0) {
    for(long y=scaled.TLY;y<scaled.BRY;++y) {
     CThingMapCell* cell=&map->GetCell((unsigned char)layer,scaled.TLX,y);
     for(long x=scaled.TLX;x<scaled.BRX;++x,++cell) {
      for(CMapwhoNode* node=cell->PFirstNode;node;node=node->PNext) {
       CTCMapwho* who=node->PMapwho;
       if(who->SearchID<CThingSearchTools::SearchID) {
        who->SearchID=CThingSearchTools::SearchID;
        CThing* thing=((CTCBase*)who)->ParentThing;
        if(IsThingOfType<CThingCreatureBase>(thing)){
         CThingCreatureBase* typed=static_cast<CThingCreatureBase*>(thing);if(filter(*typed)){CIntelligentPointer<CThing> pointer(typed);result.push_back(pointer);}
        }
       }
      }
     }
    }
   }
  }
 }
 AreaMaps.clear();
}