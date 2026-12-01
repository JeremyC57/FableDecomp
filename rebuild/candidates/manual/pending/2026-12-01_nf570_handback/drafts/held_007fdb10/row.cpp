// 007fdb10 CThingSearchTools::GetAllThingsInRoughArea, 688 retail bytes.
// Leaf: ?GetAllThingsInRoughArea@CThingSearchTools_Calls@@QBEXABVC2DBoxI@@ABUFilters@@AAUThingVector@@@Z
// Layout: shared CThingSearchTools donor has a 16-byte debug vector at +0xc;
// retail uses the first three words (12-byte STLport vector). No trailing
// donor member is accessed. CThing's retail type flags are +0x6c (PDB +0x7c).
// Local helper/global names carrying addresses remain descriptive pending PDB proof.
#include "fable_compiler.h"
// Name fix (NF103, round 10): the rough-area search statics are CThingSearchTools members (Ego_d.pdb ?NoLookups@CThingSearchTools@@2KA
//   0x013B89A8, ?NoThingsScanned@CThingSearchTools@@2KA 0x013B89AC, ?SearchID@CThingSearchTools@@2KA 0x013B89B0), declared by the shared
//   header (opt-in FABLE_RETAIL_CTHINGSEARCHTOOLS_STATICS). They were the globals ?CThingSearchTools::NoLookups@@3JA / ?CThingSearchTools::NoThingsScanned@@3JA /
//   ?CThingSearchTools::SearchID@@3KA.
#define FABLE_RETAIL_CTHINGSEARCHTOOLS              // NF570: the retail class view, so the two protected members below are declared
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_CLIPAREA     // ClipAndConvertWorldMapAreaToLocalArea 0x0049C700
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_COUNTERS_PASS26   // the search statics + GetAllThingMapsInArea 0x0049C6F0
#include "engine/CThingSearchTools.h"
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
 FABLE_FORCEINLINE void clear(){Finish=(T*)CopyTrivial(Finish,Finish,Start);}
};
class CTCCreatureModeManager { public:
 class CModeBase { public:virtual ~CModeBase();virtual unsigned long GetType()const=0;};
 CModeBase& GetCurrentMode()const; // 0x0073a6e0
};
class CTCBase;
enum ETCInterfaceType { };                                   // CTCBase interface type (values unused here)
// NF570: std::pair is STLport's (stlport/fable_containers.h, through the retail engine/CThingSearchTools.h view)
template <class K, class V> class CKeyPairCompareLess;
template <class K, class V, class TCompare> class CVectorMap;
typedef std::pair<ETCInterfaceType, CTCBase*> InterfaceEntry;
template <> class CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > { public:
 InterfaceEntry* Start;InterfaceEntry* Finish;
 const InterfaceEntry* LowerBound(const ETCInterfaceType& key) const; // 0x004365b0
};
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > InterfaceMap;
class CThing { public:
 unsigned char BeforeComponents[0x20];unsigned long UsingComponents[9];InterfaceMap Components;unsigned char BeforeType[0x6c-0x4c];unsigned long ThingTypeFlags;
 enum {ThingTypeMask=0};
};
template<class T> FABLE_FORCEINLINE bool IsThingOfType(const CThing* thing){unsigned long mask=T::ThingTypeMask;return (thing->ThingTypeFlags&mask)==mask;}
class CThingCreatureBase;
// Same-TU non-inlined STLport overflow model. Only GetAllThingsInRoughArea
// is graded; this body gives RTM the original non-escaping value-reference fact.
extern "C" void* __cdecl malloc(unsigned int);
extern "C" void __cdecl free(void*);
struct ThingVector:RetailVector<CThingCreatureBase*> {
 void _M_insert_overflow(CThingCreatureBase**,CThingCreatureBase* const&,const FalseType&,unsigned int,bool); // 0x006f2680
 FABLE_FORCEINLINE void push_back(CThingCreatureBase* const& value){if(Finish!=End){new(Finish)CThingCreatureBase*(value);++Finish;}else _M_insert_overflow(Finish,value,FalseType(),1,true);}
};
#pragma auto_inline(off)
void ThingVector::_M_insert_overflow(CThingCreatureBase** position,CThingCreatureBase* const& value,const FalseType&,unsigned int count,bool atEnd){
 unsigned int size=Finish-Start;
 unsigned int capacity=size+(size<count?count:size);
 CThingCreatureBase** storage=capacity?(CThingCreatureBase**)malloc(capacity*sizeof(CThingCreatureBase*)):0;
 CThingCreatureBase** out=storage;
 for(CThingCreatureBase** p=Start;p!=position;++p,++out)new(out)CThingCreatureBase*(*p);
 for(unsigned int i=0;i<count;++i,++out)new(out)CThingCreatureBase*(value);
 if(!atEnd)for(CThingCreatureBase** p=position;p!=Finish;++p,++out)new(out)CThingCreatureBase*(*p);
 if(Start)free(Start);
 Start=storage;Finish=out;End=storage+capacity;
}
#pragma auto_inline(on)
class CThingCreatureBase:public CThing { public:enum {ThingTypeMask=15};};
class CThingAICreature:public CThingCreatureBase { public:};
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
 FABLE_FORCEINLINE CThingMapCell& GetCell(unsigned char layer,unsigned long x,unsigned long y) {
  const CMapwhoLevelInfo& info=MapwhoLevelInfo[layer];
  return Cells[layer][y*info.Extents.X+x];
 }
};
}
// Name fix (NF100, round 9, q11463 / q11282): the layer table is NThingMap::LayerInfo (Ego_d.pdb data symbol ?LayerInfo@NThingMap@@3QBVCLayerInfo@1@B, retail 0x0137DAD8;
//   element NThingMap::CLayerInfo, Ego_r.pdb 16 bytes, ScaleShift +4), declared by engine/NThingMap_CThingMap.h (opt-in FABLE_RETAIL_NTHINGMAP_LAYERINFO_ONLY:
//   the table alone, beside this row's local NThingMap model). It was the global stand-in ?LayerInfo_0137dad8@@3PAUCLayerInfo@@A.
#define FABLE_RETAIL_NTHINGMAP_LAYERINFO_ONLY
#include "engine/NThingMap_CThingMap.h"
namespace NThingMap {extern long MaxLayers;} // 0x013ba848 // agentNF16: NThingMap::MaxLayers 0x013BA848 (?MaxLayers@NThingMap@@3JA; shared engine/NThingMap_CThingMap.h)
class C3DVector;
class CThingFilter_IsNotList { public:void* NotList;void* NotList2;bool operator()(const CThing&)const;}; // 0x006a7eb0
class CThingFilter_IsWithinArea { public:C3DVector* StartPos;C3DVector* EndPos;float Radius;bool IncludeThingRad;bool operator()(const CThing&)const;}; // 0x007fd830
struct CThingFilter_IsAffectedByObstructions {
 FABLE_FORCEINLINE bool operator()(const CThing& thing)const{
  if(!(thing.UsingComponents[1]&(1UL<<17)))return true;
  const ETCInterfaceType type = (ETCInterfaceType)(0x31);const InterfaceMap& map=thing.Components;
  const InterfaceEntry* entry=map.LowerBound(type);
  if(entry==map.Finish || type<entry->first)entry=map.Finish;
  if(((CTCCreatureModeManager*)entry->second)->GetCurrentMode().GetType()==0x5f)return false;
  return true;
 }
};
struct Filters {CThingFilter_IsNotList* F1;CThingFilter_IsWithinArea* F2;CThingFilter_IsAffectedByObstructions* F3;
 FABLE_FORCEINLINE bool operator()(const CThingCreatureBase& p)const{return (*F1)(p)&&(*F2)(p)&&(*F3)(p);}
};
// Naming (NF570, 2026-12-01): callee-only rebind of the two protected CThingSearchTools members to their PDB spellings (T1 tracker; the
//   target self rows' Leaf; engine/CThingSearchTools.h declares both under its retail view): the row's search class derives the header
//   class (its own copies of the four members are the base's, same offsets), so the protected calls are made on `this`; the base's
//   AreaMaps std::vector is read through the row's raw three-word view for the loop and the clear (same address):
//   0x0049C6F0 ?GetAllThingMapsInArea@CThingSearchTools@@IBEXABVC2DBoxI@@AAV?$vector@PAVCThingMap@NThingMap@@V?$allocator@PAVCThingMap@NThingMap@@@std@@@std@@@Z
//     (was ?GetAllThingMapsInArea@CThingSearchTools_Calls@@QBEXABVC2DBoxI@@AAU?$RetailVector@PAVCThingMap@NThingMap@@@@@Z)
//   0x0049C700 ?ClipAndConvertWorldMapAreaToLocalArea@CThingSearchTools@@IBE?AVC2DBoxI@@ABVCThingMap@NThingMap@@ABV2@@Z
//     (was ?ClipAndConvertWorldMapAreaToLocalArea@CThingSearchTools_Calls@@QBE?AVC2DBoxI@@ABVCThingMap@NThingMap@@ABV2@@Z)
struct CThingSearchTools_Calls : CThingSearchTools {
 RetailVector<NThingMap::CThingMap*>& Maps()const{return *reinterpret_cast<RetailVector<NThingMap::CThingMap*>*>(const_cast<std::vector<NThingMap::CThingMap*>*>(&AreaMaps));}
 FABLE_FORCEINLINE C2DBoxI GetMapwhoArea(const NThingMap::CThingMap&,long layer,const C2DBoxI& box)const {
  long shift=NThingMap::LayerInfo[layer].ScaleShift;
  C2DBoxI out;out.TLX=box.TLX>>shift;out.TLY=box.TLY>>shift;
  out.BRX=((box.BRX-1)>>shift)+1;out.BRY=((box.BRY-1)>>shift)+1;return out;
 }
 void GetAllThingsInRoughArea(const C2DBoxI&,const Filters&,ThingVector&)const;
};
void CThingSearchTools_Calls::GetAllThingsInRoughArea(const C2DBoxI& area,const Filters& filter,ThingVector& result)const {
 GetAllThingMapsInArea(area,const_cast<std::vector<NThingMap::CThingMap*>&>(AreaMaps));
 ++CThingSearchTools::NoLookups;CThingSearchTools::NoThingsScanned=0;++CThingSearchTools::SearchID;
 for(RetailVector<NThingMap::CThingMap*>::iterator m=Maps().begin();m!=Maps().end();++m) {
  NThingMap::CThingMap* map=*m;C2DBoxI bounds=ClipAndConvertWorldMapAreaToLocalArea(*map,area);
  for(long layer=0;layer<NThingMap::MaxLayers;++layer) {
   C2DBoxI scaled=GetMapwhoArea(*map,layer,bounds);
   if(scaled.Width()!=0 && scaled.Height()!=0) {
    long y=scaled.TLY;
    if(y<scaled.BRY) {
     long offset=(unsigned char)layer*sizeof(NThingMap::CMapwhoLevelInfo);
     long cellsOffset=(unsigned char)layer*sizeof(RetailVector<CThingMapCell>);
     for(;y<scaled.BRY;++y) {
     long rowWidth=((NThingMap::CMapwhoLevelInfo*)((char*)map->MapwhoLevelInfo.Start+offset))->Extents.X;
     RetailVector<CThingMapCell>& rowCells=*(RetailVector<CThingMapCell>*)((char*)map->Cells.Start+cellsOffset);
     CThingMapCell* cell=&rowCells[y*rowWidth+scaled.TLX];
     for(long x=scaled.TLX;x<scaled.BRX;++x,++cell) {
      for(CMapwhoNode* node=cell->PFirstNode;node;node=node->PNext) {
       CTCMapwho* who=node->PMapwho;
       if(who->SearchID<CThingSearchTools::SearchID) {
        who->SearchID=CThingSearchTools::SearchID;
        CThing* thing=((CTCBase*)who)->ParentThing;
        if(IsThingOfType<CThingCreatureBase>(thing)){
         CThingCreatureBase* typed=static_cast<CThingCreatureBase*>(thing);
         if(filter(*typed))result.push_back(typed);
        }
       }
      }
     }
    }
   }
   }
  }
 }
 Maps().clear();
}