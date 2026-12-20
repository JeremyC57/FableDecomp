#ifndef FABLE_ENGINE_NENTITYEVENTS_CEVENTSHOTSTRUCK_H
#define FABLE_ENGINE_NENTITYEVENTS_CEVENTSHOTSTRUCK_H
// Layout and names: both original PDBs; donor026fd4f0 and native007c1000.
#include "engine/NEntityEvents_CEventHitBase.h"
namespace NEntityEvents {class CEventShotStruck:public CEventBase {public:
 CEventShotStruck(C3DVector& pos):StrikePos(pos){}
 static EEventType FABLE_FASTCALL StatGetType(){return EVENT_SHOT_STRUCK;}
#ifdef FABLE_RETAIL_CEVENTSHOTSTRUCK_GETTYPE_DECL
 // LF10 opt-in (link-first, kit LF10_EVTBASE_1, row 0x007C28A0): GetType is out of line in retail, the strong home 0x007BEB10
 // (?GetType@CEventShotStruck@NEntityEvents@@UBE?AW4EEventType@2@XZ, landed). An includer that emits the vtable but no GetType of its
 // own (the deleting destructor row) declares it, so its object adds no pick-any copy of a strong spelling. Declaration only.
 virtual EEventType GetType()const;                                    // 0x007BEB10
#else
 virtual EEventType GetType()const{return StatGetType();}
#endif
private:C3DVector StrikePos;
};}
FABLE_STATIC_ASSERT_AT(11, sizeof(NEntityEvents::CEventShotStruck)==20);   // pinned at its HEAD line (kit LF10_EVTBASE_1: the opt-in above moves it)
#endif
