#ifndef FABLE_ENGINE_NENTITYEVENTS_CEVENTKICKED_H
#define FABLE_ENGINE_NENTITYEVENTS_CEVENTKICKED_H
// New shared header (chunk 2053, row 0x0087F3A0 CCombatAction_KickThingOnGround::PerformAction): NEntityEvents::CEventKicked, the
// 8-byte event the kick posts on the target's CTCEntityEvents (`push 8 ; call operator new` then `mov [eax+4],0 ; mov [eax],01277B5Ch`,
// 0x0087F48C..0x0087F49D). RTTI: vtable 0x01277B5C is .?AVCEventKicked@NEntityEvents@@ (rtti-vtables.tsv: slot 0 the scalar deleting
// destructor 0x0087FEA0, slot 1 GetType 0x0087E760). FableWin.pdb ??0CEventKicked@NEntityEvents@@QAE@XZ, ??1CEventKicked@..@UAE@XZ,
// ?GetType@CEventKicked@..@UBE?AW4EEventType@2@XZ and ??0CEventBase@NEntityEvents@@QAE@XZ (WorldFrame = 0: the +4 store; the base vptr
// store is dead). Not combinable with engine/NEntityEvents_CEventHitBase.h (which declares CEventBase's dtor out of line).
#ifdef FABLE_RETAIL_CEVENTKICKED_CANONICAL_BASE
// LF10 opt-in (link-first, kit LF10_EVTBASE_1, row 0x0087FEA0): NEntityEvents::CEventBase from the canonical event header, with its five
// slots (retail vtable 0x0124F2C4: the deleting destructor, GetType _purecall, OnAdd 0x0057A4FC, GetLifeTime 0x00810E60, IsReadyToDie
// 0x0057A4FF) and the inline empty destructor (FABLE_RETAIL_CEVENTCREATURECHARGING_INLINE_DTOR, set here only while CEventBase is still
// undefined), in place of the two-slot model below, whose ??_7CEventBase@NEntityEvents@@6B@ copy differs from retail's table. The
// canonical header's region ends with optimize("", on).
#ifndef FABLE_ENGINE_NENTITYEVENTS_CEVENTBASE_DEFINED
#ifndef FABLE_RETAIL_CEVENTCREATURECHARGING_INLINE_DTOR
#define FABLE_RETAIL_CEVENTCREATURECHARGING_INLINE_DTOR
#endif
#endif
#include "engine/NEntityEvents_CEventCreatureCharging.h"
#endif
namespace NEntityEvents {
enum EEventType;
#ifndef FABLE_RETAIL_CEVENTKICKED_CANONICAL_BASE
class CEventBase {
public:
    CEventBase() : WorldFrame(0) {}
    virtual ~CEventBase() {}
    virtual EEventType GetType() const = 0;
    long WorldFrame;                                                     // +0x04
};
#endif
class CEventKicked : public CEventBase {
public:
    CEventKicked() {}
    virtual EEventType GetType() const;                                  // 0x0087E760
};
}
#endif
