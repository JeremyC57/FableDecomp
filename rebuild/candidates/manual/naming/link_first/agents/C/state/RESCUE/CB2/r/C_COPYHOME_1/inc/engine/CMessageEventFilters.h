#ifndef FABLE_ENGINE_CMESSAGEEVENTFILTERS_H
#define FABLE_ENGINE_CMESSAGEEVENTFILTERS_H
// New (chunk 1016, row 0x00934E50): the AI message-event filters, Ego_r.pdb layouts:
//   CMessageEventFilter_IsOfType { EMessageEventType Type; } (4 bytes), ??RCMessageEventFilter_IsOfType@@QBE_NABVCMessageEvent@@@Z out of
//   line at 0x006AF1C0 (`[event+8] == Type`);
//   CMessageEventFilter_ThingSearchFilter<T> { T* Filter; } (4 bytes; ctor ??0?$CMessageEventFilter_ThingSearchFilter@V..@@@@QAE@ABV..@@@Z),
//   ??R?$CMessageEventFilter_ThingSearchFilter@V..@@@@QBE_NABVCMessageEvent@@@Z inline in retail: the originator as an AI creature
//   (CMessageEvent::GetPOriginator<CThingAICreature>), then the thing filter on it (0x00934E82..0x00934EB1);
//   CThingFilter_In2DRange { C3DVector Pos; float Range; } (16 bytes), ??RCThingFilter_In2DRange@@QBE_NABVCThing@@@Z out of line at
//   0x006A76B0 (the physics position's XY distance squared against Range squared).
// Opt-in: FABLE_RETAIL_CMESSAGEEVENTFILTERS (needs FABLE_RETAIL_CMESSAGEEVENT and a complete CThingAICreature with
// FABLE_RETAIL_CTHINGAICREATURE_STATTYPEFLAGS for the ThingSearchFilter body).
#ifdef FABLE_RETAIL_CMESSAGEEVENTFILTERS
#include "engine/CMessageEvent.h"
#include "engine/C3DVector.h"
class CThing; class CThingAICreature;
#ifdef FABLE_RETAIL_VISITED_REGIONS_PASS32
// Ego_r, Ego_d and FableWin agree on the base and the two frame bounds.
class CMessageEventFilter_OccuredBetween : public std::unary_function<CMessageEvent,bool> {
public:
    CMessageEventFilter_OccuredBetween(long min_frame, long max_frame)
        : MinFrame(min_frame), MaxFrame(max_frame) {}
    bool operator()(const CMessageEvent&) const;
private:
    long MinFrame;
    long MaxFrame;
};
#endif
class CMessageEventFilter_IsOfType
#if defined(FABLE_RETAIL_CMESSAGEEVENTFILTERS_PAYMENT) || defined(FABLE_RETAIL_CMESSAGEEVENTFILTERS_ORIGINAL_GUARD) || defined(FABLE_RETAIL_YELLFORHELP_UPDATE)
 : public std::unary_function<CMessageEvent,bool>
#endif
{
public:
#if defined(FABLE_RETAIL_CMESSAGEEVENTFILTERS_PAYMENT) || defined(FABLE_RETAIL_YELLFORHELP_UPDATE)
    CMessageEventFilter_IsOfType(EMessageEventType type):Type(type){}
#endif
#if defined(FABLE_RETAIL_CMESSAGEEVENTFILTERS_ISOFTYPE_CTOR) && !defined(FABLE_RETAIL_CMESSAGEEVENTFILTERS_PAYMENT) && !defined(FABLE_RETAIL_YELLFORHELP_UPDATE)
    // Opt-in (wf13, row 0x00492973 CSubtitleRenderer::SetText): the inline converting constructor alone (the filter built in a
    // frame slot, `mov dword ptr [ebp+14h],11h`), with the out-of-line operator() below. (Also w22 agent2007, row 0x006DEEE0
    // CTCTrophy::GlobalUpdate: the 4-byte filter built in place, `mov [esp+10h],10h`, and passed to FindMostRecentMessage 0x004AB8B0.)
    CMessageEventFilter_IsOfType(EMessageEventType type):Type(type){}
#endif
#ifdef FABLE_RETAIL_CMESSAGEEVENTFILTERS_PAYMENT
#ifdef FABLE_RETAIL_MINION_GOSSIP_PREDICATES_PASS29
    bool operator()(const CMessageEvent& event) const;
#else
    bool operator()(const CMessageEvent& event) const{return Type==event.Type;}
#endif
#else
    bool operator()(const CMessageEvent& event) const;
#endif                   // 0x006AF1C0
private:
    EMessageEventType Type;                                              // +0x00
};
#ifdef FABLE_RETAIL_CMESSAGEEVENTFILTERS_PAYMENT
// Both original PDB complete types: unary_function base, private UID word pair.
class CMessageEventFilter_IsTargettedAtThing:public std::unary_function<CMessageEvent,bool> {
public:
#ifdef FABLE_RETAIL_CMESSAGEEVENTFILTERS_TARGETTED_CTOR_DECL
 // Opt-in (row 0x009226B0): the constructor declared only, for a TU that calls the strong home
 // ??0CMessageEventFilter_IsTargettedAtThing@@QAE@ABVCThing@@@Z 0x006AF290 without emitting a pick-any copy of it.
 CMessageEventFilter_IsTargettedAtThing(const CThing& thing);                                       // 0x006AF290
#else
#ifdef _MSC_VER
 __declspec(noinline)
#endif
 CMessageEventFilter_IsTargettedAtThing(const CThing& thing):UID(thing.GetUniqueID()){}
#endif
#ifdef FABLE_RETAIL_APPRENTICE_PRACTICE_PASS29
 bool operator()(const CMessageEvent& event)const;
#else
#ifdef FABLE_RETAIL_MINION_SINGLE_TARGET_PREDICATE_PASS29
 bool operator()(const CMessageEvent& event)const;
#else
 bool operator()(const CMessageEvent& event)const{return UID==event.TargetUID;}
#endif
#endif
private:
#ifdef _MSC_VER
 unsigned __int64 UID;
#else
 unsigned long long UID;
#endif
};
class CMessageEventFilter_IsOriginatedByThing:public std::unary_function<CMessageEvent,bool> {
public:
#ifdef FABLE_RETAIL_CMESSAGEEVENTFILTERS_ORIGINATED_CTOR_DECL
 // Opt-in (B3, row 0x00947E20): the constructor declared only, for a TU that calls the strong home
 // ??0CMessageEventFilter_IsOriginatedByThing@@QAE@ABVCThing@@@Z 0x006AF2B0 without emitting a pick-any copy of it.
 CMessageEventFilter_IsOriginatedByThing(const CThing& thing);                                       // 0x006AF2B0
#elif defined(FABLE_RETAIL_CMESSAGEEVENTFILTERS_ORIGINATED_CTOR_INLINE)
 // Opt-in (row 0x009415B0 CAIStateGroup_KidPlayHopscotch::Cleanup): both constructors of the class. FableWin.pdb has the one that takes the id itself,
 // ??0CMessageEventFilter_IsOriginatedByThing@@QAE@_K@Z, in the header (message_event_filters.hpp line 75) and in the object of that function, which
 // expands it in retail (0x0094163A `mov ecx,[eax+18h]` .. 0x00941650); the other one stands in message_event_filters.cpp (line 74), so it is a call.
 CMessageEventFilter_IsOriginatedByThing(const CThing& thing);                                       // 0x006AF2B0
#ifdef _MSC_VER
 CMessageEventFilter_IsOriginatedByThing(unsigned __int64 uid):UID(uid){}
#else
 CMessageEventFilter_IsOriginatedByThing(unsigned long long uid):UID(uid){}
#endif
#else
#ifdef _MSC_VER
 __declspec(noinline)
#endif
 CMessageEventFilter_IsOriginatedByThing(const CThing& thing):UID(thing.GetUniqueID()){}
#endif
#ifdef FABLE_RETAIL_MINION_GOSSIP_PREDICATES_PASS29
    bool operator()(const CMessageEvent& event) const;
#else
 bool operator()(const CMessageEvent& event)const{return UID==event.OriginatorUID;}
#endif
private:
#ifdef _MSC_VER
 unsigned __int64 UID;
#else
 unsigned long long UID;
#endif
};
#endif
#ifdef FABLE_RETAIL_YELLFORHELP_UPDATE
class CMessageEventFilter_IsOriginatorAlive:public std::unary_function<CMessageEvent,bool>{
public:
 bool operator()(const CMessageEvent & p0) const;
};
class CMessageEventFilter_CanBeSeenOrHeard:public std::unary_function<CMessageEvent,bool>{
public:
 CMessageEventFilter_CanBeSeenOrHeard(const CThingAICreature & p0):Creature(p0){}
 bool operator()(const CMessageEvent & p0) const;
private:
 const CThingAICreature & Creature;
};
#endif
template<class T> class CMessageEventFilter_ThingSearchFilter
#ifdef FABLE_RETAIL_CMESSAGEEVENTFILTERS_ORIGINAL_GUARD
 : public std::unary_function<CMessageEvent,bool>
#endif
{
public:
    CMessageEventFilter_ThingSearchFilter(const T& filter) : Filter(&filter) { }
    bool operator()(const CMessageEvent& event) const {
        CThingAICreature* thing = event.GetPOriginator<CThingAICreature>();
#ifdef FABLE_RETAIL_CMESSAGEEVENTFILTERS_ORIGINAL_GUARD
        // Original02b69e10 returns false on the null originator before applying the bound predicate.
        if(!thing)return false;
        return (*Filter)(*thing);
#else
        return thing && (*Filter)(*thing);
#endif
    }
private:
    const T* Filter;                                                     // +0x00
};
class CThingFilter_In2DRange
#ifdef FABLE_RETAIL_CMESSAGEEVENTFILTERS_ORIGINAL_GUARD
 : public std::unary_function<CThing,bool>
#endif
{
public:
#if defined(FABLE_RETAIL_CTHINGFILTER_IN2DRANGE_CTOR) || defined(FABLE_RETAIL_CMESSAGEEVENTFILTERS_IN2DRANGE_CTOR)
    // Retail opt-in (Codex pass22,row0090E5D0): original02B659D8 constructor call and both class records.
    // Overlay opt-in (wfD4, row 0x0090D030 CAIStateGroup_MinionGossip::Update): the inline member-initialiser constructor of the
    // engine/CThingFilter_In2DRange.h class (same layout, Ego_r ??0CThingFilter_In2DRange@@QAE@ABVC3DVector@@M@Z), built in place in
    // retail (0x0090D0C3..0x0090D0F9: Pos copied to [esp+70h], Range 16.0f to [esp+7Ch]).
    CThingFilter_In2DRange(const C3DVector& pos,float range):Pos(pos),Range(range){}
#endif
    bool operator()(const CThing& thing) const;                          // 0x006A76B0
private:
    C3DVector Pos;                                                       // +0x00
    float Range;                                                         // +0x0c
};
#endif
#endif // FABLE_ENGINE_CMESSAGEEVENTFILTERS_H
