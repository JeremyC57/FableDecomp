// CCreatureAction_PlayerInteractionGreet::PerformAction() -- when both the creature and the greeted thing are alive: queue a CEventTalkedTo(creature) on the thing's entity events and a CEventTalkedToBy(thing) on the creature's, then post message 0x14 (flags 0x10) at the creature's position from the creature to the thing
// Leaf: ?PerformAction@CCreatureAction_PlayerInteractionGreet@@UAEXXZ
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: re-padded by-value maps +8.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00845900, length 356 bytes (+ int3 padding).
// Callees: CBaseIntelligentPointer::GetPItem @ 0x00A01B50 (PCreature +8, PTarget +0xa8), CVectorMap::LowerBound @ 0x0040F020 (inlined
// tested GetInterface 0x42 = CTCEntityEvents, bit 2 of +0x28, twice), operator new @ 0x00BFEA1A (0x10-byte events), the event ctors
// @ 0x0084AF90 and @ 0x0084B100 (both take one CThing*; manifest labels "CEventFiredShot" are propagated), CTCEntityEvents::AddEvent
// @ 0x008113C0, CCreatureActionBase::GetPWorld @ 0x00692940, CThing::GetPosition @ 0x006A4D00, CMessageEventManager::AddMessage
// @ 0x00687540 (the world's manager at +0x60).
// Layout: retail CCreatureActionBase is 0xa8 bytes: PCreature +0x08, PTarget +0xa8.
// Shape: the landed CCreatureAction_GiveItemToThing 0x00842F70 message model (creature fetched twice into named locals, the manager
// into a third before the arguments); IS_THING_ALIVE on both pointers; `this` spills to the frame (`mov [esp+0Ch],ebp`) because ebp
// walks on to &PTarget; the `new` null test selects 0 for AddEvent (the landed ShowItemToThing shape).
// Name fix (agentNF5 2026-11-10): CMessageEventManager::AddMessage 0x00687540 is ?AddMessage@CMessageEventManager@@QAEPAVCMessageEvent@@W4EMessageEventType@@KABVC3DVector@@PAVCThing@@2MMJ@Z (Ego_r.pdb / FableWin.pdb): EMessageEventType, a const C3DVector reference, CMessageEvent* result.
// agentNF164 (q5102): CCreatureActionBase::GetWorld 0x00692940 takes its PDB spelling ?GetWorld@CCreatureActionBase@@IAEAAVCWorld@@XZ (Ego_r.pdb +
//   FableWin.pdb protected, CWorld& return; engine/CCreatureActionBase.h FABLE_RETAIL_CCREATUREACTIONBASE_ACCESSORS), respelled in place on this
//   row's local CCreatureActionBase (was ?GetPWorld@CCreatureActionBase@@QBEPAVCWorld@@XZ).
// NF566 (2026-12-01; RN565-2, RN566-1 answered): the self onto engine/CCreatureAction_PlayerInteractionGreet.h (VIRTUAL_MODEL: slot 3
//   public virtual PerformAction; PTarget +0xA8 opaque, read through its CBaseIntelligentPointer view) over the retail CCreatureActionBase
//   (FULL_MEMBERS: PCreature +0x08; ACCESSORS: the protected GetWorld 0x00692940) and the shared engine/CIntelligentPointer.h (the row-local
//   CBaseIntelligentPointer / CIntelligentPointer<T> models dropped; the local IS_THING_ALIVE reads the base pointer). Ego_r.pdb / FableWin.pdb
//   ?PerformAction@CCreatureAction_PlayerInteractionGreet@@UAEXXZ at slot 3 (Ego_r vftable 0x01068C64; retail 0x012592D4 slot 3); slot 2
//   0x00692DB0 agree_pdb, slot 4 0x00694430 agree_pdb in the 0x008421C0 run (RN565-2). R499-2: the 0x0084B100 event now binds that row's
//   own self, the PDB ??0CEventTalkedToAnyone@NEntityEvents@@QAE@AAVCThing@@@Z (Ego_r / FableWin; landed row 0x0084B100), in place of the
//   stand-in ??0CEventTalkedToBy@NEntityEvents@@QAE@PAVCThing@@@Z (a narrowing; the pointer and the reference push the same word).
//   HEAD's CThing / event / world helper models stay (debt). Was ?PerformAction@CCreatureAction_PlayerInteractionGreet@@QAEXXZ.
enum EMessageEventType;                            // MS forward enum (CMessageEventManager::AddMessage 0x00687540 takes it)
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_CCREATUREACTIONBASE_ACCESSORS
#define FABLE_RETAIL_CCREATUREACTION_PLAYERINTERACTIONGREET_VIRTUAL_MODEL
#include "fable_compiler.h"
class C3DVector;
class CTCBase;
enum ETCInterfaceType { };                                   // CTCBase interface type (values unused here)
#include "engine/CVectorMap.h"
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;
class CThingPhysical { public:  // retail: CThingPhysical derives from CThing; modelled as its base here (empty insertion, layout unchanged) so CThing-typed callers resolve the call
    const C3DVector& PeekPos() const;       // 0x006A4D00
};
class CThing : public CThingPhysical { public:
    unsigned char _pad0[0x20];
    unsigned long m_presentBits[9];             // +0x20
    CInterfaceMap m_interfaces;                 // +0x44
    unsigned char _pad54[0x3d];
    unsigned char m_flags91;                    // +0x91 bit 0: dead
    template<class T> FABLE_FORCEINLINE bool GetInterface(T** ppOut, long interfaceType)
    {
        if (m_presentBits[interfaceType >> 5] & (1UL << (interfaceType & 31))) {
            ETCInterfaceType type = (ETCInterfaceType)(interfaceType);
            CInterfaceMap* map = &m_interfaces;
            CInterfaceMap::value_type* it = map->LowerBound(type);
            if (it == map->end() || interfaceType < it->first)
                it = map->end();
            *ppOut = (T*)it->second;
            return true;
        }
        return false;
    }
};
class CBaseObject;
class CBaseObjectPointer;
#include "engine/CIntelligentPointer.h"
inline bool IS_THING_ALIVE(const CBaseIntelligentPointer& p)
{
    if (p.GetPItem() != 0) {
        if (!(((CThing*)p.GetPItem())->m_flags91 & 1))
            return true;
    }
    return false;
}
namespace NEntityEvents {
class CEventBase { public: };
}
namespace NEntityEvents {
class CEventTalkedTo : public NEntityEvents::CEventBase { public:            // 0x10 bytes
    unsigned char _pad[0x10];
    CEventTalkedTo(CThing& talker);             // 0x0084AF90 ??0CEventTalkedTo@NEntityEvents@@QAE@AAVCThing@@@Z (Ego_r / FableWin)
};
class CEventTalkedToAnyone : public NEntityEvents::CEventBase { public:      // 0x10 bytes
    unsigned char _pad[0x10];
    CEventTalkedToAnyone(CThing& thing);        // 0x0084B100 ??0CEventTalkedToAnyone@NEntityEvents@@QAE@AAVCThing@@@Z (Ego_r / FableWin; the row's self)
};
}
class CTCEntityEvents { public:
    void AddEvent(NEntityEvents::CEventBase* event);           // 0x008113C0
};
class CMessageEvent;
class CMessageEventManager { public:
    CMessageEvent* AddMessage(EMessageEventType type, unsigned long flags, const C3DVector& position, CThing* thing1, CThing* thing2, float a, float b, long priority);   // 0x00687540
};
class CWorld { public:
    unsigned char _pad[0x60];
    CMessageEventManager* m_pMessageEventManager;   // +0x60
};
#include "engine/CCreatureActionBase.h"
#include "engine/CCreatureAction_PlayerInteractionGreet.h"

void CCreatureAction_PlayerInteractionGreet::PerformAction()
{
    if (IS_THING_ALIVE(PCreature) && IS_THING_ALIVE(reinterpret_cast<const CBaseIntelligentPointer&>(PTarget))) {
        CTCEntityEvents* events;
        if (((CThing*)reinterpret_cast<const CBaseIntelligentPointer&>(PTarget).GetPItem())->GetInterface(&events, 0x42))
            events->AddEvent(new NEntityEvents::CEventTalkedTo(*(CThing*)PCreature.GetPItem()));
        if (((CThing*)PCreature.GetPItem())->GetInterface(&events, 0x42))
            events->AddEvent(new NEntityEvents::CEventTalkedToAnyone(*(CThing*)reinterpret_cast<const CBaseIntelligentPointer&>(PTarget).GetPItem()));
        CThing* pCreatureThing = (CThing*)PCreature.GetPItem();
        CThing* pCreature = (CThing*)PCreature.GetPItem();
        CMessageEventManager* pManager = GetWorld().m_pMessageEventManager;
        pManager->AddMessage((EMessageEventType)(0x14), 0x10, pCreature->PeekPos(), pCreatureThing, (CThing*)reinterpret_cast<const CBaseIntelligentPointer&>(PTarget).GetPItem(), 0.0f, 0.0f, 0);
    }
}
