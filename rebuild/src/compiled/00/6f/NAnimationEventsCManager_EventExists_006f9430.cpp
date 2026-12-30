// NAnimationEvents::CManager::EventExists(long,const CEvent&) const -- find same index, stop flag and nearby time.
// Leaf: ?EventExists@CManager@NAnimationEvents@@QBE_NJABVCEvent@2@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006F9430, length 146. Names: FableWin.pdb; engine/CManager.h is the unrelated GUI manager.
// Callees: CVectorMap<unsigned long, CSmallVector<CEvent, 32> >::LowerBound @ 0x006FAF80, const (unsigned key compare), inside the expanded Find.
// Layout: the map at +0x2c, the two flags at +0x3c. Float pool 0x0129ba3c=17b7d138=0.0001f.
#include <math.h>
#include "engine/CMeshDataBank.h"
#include "fable_string.h"
#define FABLE_RETAIL_CSMALLVECTOR_CONST_ACCESS
#define FABLE_RETAIL_EMBEDDED_ANIMATION_EVENTS_PASS33
#include "engine/CSmallVector.h"
#include "engine/CVectorMap.h"
namespace NAnimationEvents {
class CEvent { public: CEvent(); // FableWin PDB023f9630, fixture stub uses same signature
 unsigned int Index:30; unsigned int ExternallyImported:1; unsigned int StopEvent:1; float Time;
 bool operator==(const CEvent& b) const { return Index==b.Index && StopEvent==b.StopEvent && fabs(Time-b.Time)<0.0001f; }
};
typedef CSmallVector<CEvent, 32> CEventList;
typedef CVectorMap<unsigned long, CEventList> EventMap;
class CManager { public:
 CManager(const CMeshDataBank&,const CWideString&,bool); // FableWin023fa5c0
 unsigned char EventSymbolMapAndBank[0x2c]; EventMap AnimToExtraEventsMap; bool DifferentToSavedCopy,UseEmbeddedEvents;
 bool EventExists(long,const CEvent&) const;
};
bool CManager::EventExists(long key,const CEvent& event) const {
 EventMap::const_iterator i=AnimToExtraEventsMap.Find((unsigned long)key);
 if(i!=AnimToExtraEventsMap.end()) {
  const CEvent* e=i->second.begin();
  const CEvent* end=e+i->second.size();
  for(;e!=end;++e) if(*e==event) return true;
 }
 return false;
}
}
