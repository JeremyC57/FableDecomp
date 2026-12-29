#ifndef FABLE_ENTITY_EVENT_FILTERS_H
#define FABLE_ENTITY_EVENT_FILTERS_H
#include "stlport/fable_containers.h"
// Original Ego_r types acfe/ad38/ad79/af43; donor02c4bd00 constructors and argument types.
namespace NEntityEvents {
class CEventBase;class CEventHitBase;class CEventHitBy;class CEventHitBySpecialAbility;
#ifdef FABLE_RETAIL_VILLAGER_INTERACTION_EVENT
template<class F> class CConvFilterToCP {                    // Ego_r.pdb: F* Filter +0
public:
    CConvFilterToCP(const F& filter) : Filter(&filter) {}
    bool operator()(const CCountedPointer<CEventBase>& event) const { return (*Filter)(event.Get()); }
private:
    const F* Filter;
};
class CIsEventOfType {
public:
    explicit CIsEventOfType(EEventType type) : Type(type) {}
    bool operator()(const CEventBase* event) const { return event->GetType() == Type; }
private:
    EEventType Type;
};
#endif
class CIsEventCreatedAfter {
public:explicit CIsEventCreatedAfter(long frame):WorldFrame(frame){} bool operator()(const CEventBase*)const;
private:long WorldFrame;
};
class CIsHitEventHitByShot {public:CIsHitEventHitByShot(){} bool operator()(const CEventHitBase*)const;};
class CIsHitEventHitByMelee {public:CIsHitEventHitByMelee(){} bool operator()(const CEventHitBase*)const;};
#ifdef FABLE_RETAIL_NENTITYEVENTS_FRAME_FILTERS
// LF12 opt-in (link-first, kit LF10_GETEVENT_1; callers 0x008D15B0 / 0x008D16D0 / 0x008D1890 of the CTCEntityEvents::GetEvent instances
// 0x008D4CD0 / 0x008D4D90 / 0x008D4ED0): the other frame / hit filters those instances take, Ego_r.pdb / FableWin.pdb class names (both record
// `class`): NEntityEvents::CIsEventCreatedBeforeOrOn (a long frame, as CIsEventCreatedAfter above) and CIsHitEventHasHitByThing (empty).
// Constructors and call-operator declarations only; no layout change to anything above.
class CIsEventCreatedBeforeOrOn {
public:explicit CIsEventCreatedBeforeOrOn(long frame):WorldFrame(frame){} bool operator()(const CEventBase*)const;
private:long WorldFrame;
};
class CIsHitEventHasHitByThing {public:CIsHitEventHasHitByThing(){} bool operator()(const CEventHitBase*)const;};
#ifdef FABLE_RETAIL_NENTITYEVENTS_SCRIPTNAME_FILTER
// Nested opt-in (same kit, caller 0x008D15B0): NEntityEvents::CIsHitEventHitByThingWithScriptName (Ego_r.pdb / FableWin.pdb: CCharString
// ScriptName +0; the call operator is 0x00811100). The includer supplies a complete CCharString before this header (fable_string.h or the
// row's own model); this header does not include one.
class CIsHitEventHitByThingWithScriptName {
public:explicit CIsHitEventHitByThingWithScriptName(const CCharString& name):ScriptName(name){} bool operator()(const CEventHitBase*)const;
private:CCharString ScriptName;
};
#endif
#endif
#ifdef FABLE_RETAIL_NENTITYEVENTS_CISHITEVENTHITBYEXPLOSION
// LF5 opt-in (link-first, row 0x00810F60): Ego_r.pdb 0x00807080 + FableWin.pdb 0x025A7730
// ??RCIsHitEventHitByExplosion@NEntityEvents@@QBE_NPBVCEventHitBase@1@@Z, out of line in retail at 0x00810F60, 0x10 before the
// CIsHitEventHitByShot operator 0x00810F70 (Ego_r 0x00807090), as declared above. Declaration only.
class CIsHitEventHitByExplosion {public:CIsHitEventHitByExplosion(){} bool operator()(const CEventHitBase*)const;};
#endif
#ifdef FABLE_RETAIL_NENTITYEVENTS_CISHITEVENTHITBY
// chunk Q15 (row 0x00738A80): Ego_r.pdb CIsHitEventHitBy (4 bytes: CThing* HitBy +0); operator() inline in retail
// (GetPHitBy 0x00810FC0, then `cmp eax,[HitBy]`). FableWin.pdb name set: CFilter_Bind2/3 instances with CIsHitEventHitBy@2.
}
class CThing;
namespace NEntityEvents {
// Ctor ??0CIsHitEventHitBy@NEntityEvents@@QAE@ABVCThing@@@Z; the PDB layout dump drops const, so HitBy's const is the ctor's.
class CIsHitEventHitBy {public:explicit CIsHitEventHitBy(const CThing& thing):HitBy(&thing){} bool operator()(const CEventHitBase* event)const;
private:const CThing* HitBy;
};
#endif
#ifdef FABLE_RETAIL_NENTITYEVENTS_CISHITEVENTHITANDKNOCKEDDOWNBY
// Opt-in (rows 0x0096F770, 0x00970190): Ego_r.pdb CIsHitEventHitAndKnockedDownBy (4 bytes: CThing* HitBy +0). FableWin.pdb / Ego_d.pdb:
// ??0CIsHitEventHitAndKnockedDownBy@NEntityEvents@@QAE@AAVCThing@@@Z and ??RCIsHitEventHitAndKnockedDownBy@NEntityEvents@@QBE_NPBVCEventHitBase@1@@Z
// (FableWin.exe 0x02BD2040: GetPHitBy, the compare, IsKnockDown), both inline in Fable.exe (0x00970190).
}
class CThing;
namespace NEntityEvents {
class CIsHitEventHitAndKnockedDownBy {public:CIsHitEventHitAndKnockedDownBy(CThing& thing):HitBy(&thing){} bool operator()(const CEventHitBase* event)const;
private:CThing* HitBy;
};
#endif
class CIsHitEventBlocked:public std::unary_function<const CEventHitBase*,bool> {public:CIsHitEventBlocked(){} bool operator()(const CEventHitBase*)const;};
}
#ifdef FABLE_RETAIL_NENTITYEVENTS_CISHITEVENTHITBY
#include "engine/NEntityEvents_CEventHitBase.h"
#ifdef FABLE_RETAIL_NENTITYEVENTS_CISHITEVENTHITBY_LOCAL
// Nested opt-in (hand3a w24, row 0x00738A80 GetEvent<const CEventHitBy, CFilter_Bind3<Melee, unary_negate<Blocked>, HitBy> >): the original
// body with its named local -- Ego_d.pdb ??RCIsHitEventHitBy locals pevent, phit_by (CThing*) and FableWin.pdb 0x0250E970 (GetPHitBy result
// stored to [ebp-4], then compared with HitBy). Same instructions; the local is one more candidate in the caller's block (c2 K), which
// gives retail's esi = event data / edi = count block there. Body only: default path unchanged.
inline bool NEntityEvents::CIsHitEventHitBy::operator()(const CEventHitBase* pevent)const{CThing* phit_by=pevent->GetPHitBy();return phit_by==HitBy;}
#else
inline bool NEntityEvents::CIsHitEventHitBy::operator()(const CEventHitBase* event)const{return event->GetPHitBy()==HitBy;}
#endif
#endif
#ifdef FABLE_RETAIL_NENTITYEVENTS_CISHITEVENTHITANDKNOCKEDDOWNBY   // needs FABLE_RETAIL_NENTITYEVENTS_CEVENTHITBASE_HITFLAGS (IsKnockDown)
#include "engine/NEntityEvents_CEventHitBase.h"
inline bool NEntityEvents::CIsHitEventHitAndKnockedDownBy::operator()(const CEventHitBase* event)const{return event->GetPHitBy()==HitBy&&event->IsKnockDown();}
#endif
#ifdef FABLE_RETAIL_NENTITYEVENTS_FRAME_FILTERS_INLINE
// LF12 opt-in (link-first, kit LF12_GETEVENT_2; rows 0x008D47A0 / 0x008D4840 / 0x008D0FB0): the frame filters' call operators, inline
// in retail. FableWin.pdb (debug) has them out of line (??RCIsEventCreatedAfter@NEntityEvents@@QBE_NPBVCEventBase@1@@Z 0x02B09880,
// ??RCIsEventCreatedBeforeOrOn@NEntityEvents@@QBE_NPBVCEventBase@1@@Z 0x02B098B0); Ego_r.pdb and Fable.exe have no copy, and retail
// GetEvent instances compare WorldFrame in place (0x008D47A0). Needs the complete CEventBase of the canonical event header.
#include "engine/NEntityEvents_CEventCreatureCharging.h"
inline bool NEntityEvents::CIsEventCreatedAfter::operator()(const CEventBase* event)const{return event->WorldFrame>WorldFrame;}
#ifdef FABLE_RETAIL_NENTITYEVENTS_FRAME_FILTERS
inline bool NEntityEvents::CIsEventCreatedBeforeOrOn::operator()(const CEventBase* event)const{return event->WorldFrame<=WorldFrame;}
#endif
#endif
#endif
