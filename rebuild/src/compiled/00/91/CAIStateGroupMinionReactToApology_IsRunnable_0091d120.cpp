// CAIStateGroup_MinionReactToApology::IsRunnable() -- runnable when the creature's entity-events component holds an
// Leaf: ?IsRunnable@CAIStateGroup_MinionReactToApology@@UAE_NXZ
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: re-padded by-value maps +8.
// "apology received" event.
// Name fix (wfr3 C25): the callee 0x0091D0A0 is Ego_r.pdb / FableWin.pdb ??$GetEvent@VCEventApologyReceived@NEntityEvents@@VCEventFilter_None@2@@
//   CTCEntityEvents@@QBE_NPAPAVCEventApologyReceived@NEntityEvents@@ABVCEventFilter_None@2@@Z, the public const member template of
//   engine/CTCEntityEvents.h (FABLE_RETAIL_CTCENTITYEVENTS_GETEVENT_DECL, flattened layout) with the event and filter classes of the
//   landed sibling 0x0091D190 (the same instance); was the row-local non-template GetEvent(const CEventHitBy**, const CEventFilter_None&).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0091D120, length 104 bytes (+ int3 padding). Vtable slot 11.
// Callees: CVectorMap::LowerBound @ 0x0040F020 (inlined GetInterface, type 0x42 = CTCEntityEvents, bit 2 of the
// bitset dword at +0x28, read as a byte into cl before the frame is set up), CTCEntityEvents::GetEvent<
// NEntityEvents::CEventApologyReceived, NEntityEvents::CEventFilter_None> @ 0x0091D0A0 (`ret 8`).
// Shape: the interface miss returns false straight away (shared `xor al,al`); the out pointer is a null-
// initialised local homed in the dead key slot (`mov [esp+10h],0` after the pushes), the empty filter is a
// one-byte temporary in the high byte of the first slot (`lea edx,[esp+7]`, user constructor so no store);
// `if (pEvent) return true; return false;` (`mov al,1`). No engine header for this class.
// ---- shared AI state-group model (same shapes as the landed CAIStateGroup_* sources) ----
class CTCBase;
class CThing;
class CWorld;
class CThingAICreature;

// A thing's component table: the presence bitset at +0x20 (tested inline, bit N of dword N/32) and the sorted
// {type, component} vector map at +0x44 searched with CVectorMap::LowerBound @ 0x0040F020 -- the inlined
// GetInterface<T>() shape of the landed AI bodies (hit path: lookup result; miss path: the never-written slot).
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#include "engine/CThing.h"
#include "engine/CVectorMap.h"
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;

struct CBaseIntelligentPointer {
    virtual void v00();
    CThing* m_pItem;                            // +0x04
    CThing* GetPItem() const;                   // 0x00A01B50
};

// IS_THING_ALIVE(ptr): the pointer is set and the thing's dead bit (+0x91 bit 0) is clear (inlined).
inline bool IS_THING_ALIVE(const CBaseIntelligentPointer& p)
{
    if (p.GetPItem() != 0) {
        if (!p.GetPItem()->IsDead())
            return true;
    }
    return false;
}

class CAIBrain { public:
    unsigned char _pad[0x18];
    CThing* PCreature;                          // +0x18
};

class CAIStateGroupBase { public:
    virtual ~CAIStateGroupBase();               // slot 0
    virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05();
    virtual void v06(); virtual void v07(); virtual void v08();
    virtual void Cleanup();                     // slot 9  (+0x24)
    virtual void OnReplace();                   // slot 10 (+0x28)
    virtual bool IsRunnable();                  // slot 11 (+0x2c)
    virtual void Update();                      // slot 12 (+0x30)
    virtual void v13();
    virtual long GetTimeToInitiate();           // slot 14 (+0x38)
    virtual void v15(); virtual void v16(); virtual void v17();
    CAIBrain* PBrain;                           // +0x04
    long ScriptAIPriority;                      // +0x08
    void* Name_PStringData;                     // +0x0c
    unsigned char Terminated;                   // +0x10
    unsigned char Priority;                     // +0x11
    unsigned char Enabled;                      // +0x12
    unsigned char _pad_0x13;
    CWorld* GetPWorld();                        // 0x008FCFC0 (PBrain->+0x1c->+0x24; manifest "CPlayer::GetCurrentMode" is propagated)
    unsigned long* GetPWorldSeed();             // 0x008FCFD0 (world random seed)
};

long __fastcall GFGetCurrentFrame();            // 0x0049D870 (manifest "GFGetPreMainMemoryUsed" is propagated)
unsigned long __fastcall GFROR13(unsigned long value);   // 0x00497890

#define FABLE_RETAIL_CTCENTITYEVENTS_GETEVENT_DECL
#include "engine/CTCEntityEvents.h"                    // interface type 0x42
namespace NEntityEvents {
class CEventApologyReceived;
class CEventFilter_None {
public:
    CEventFilter_None() {}
};
}

struct CAIStateGroup_MinionReactToApology : CAIStateGroupBase {
    virtual bool IsRunnable();
};

bool CAIStateGroup_MinionReactToApology::IsRunnable()
{
    CTCEntityEvents* pEvents;
    if (PBrain->PCreature->GetTC(TCI_ENTITY_EVENTS, &pEvents)) {
        NEntityEvents::CEventApologyReceived* pEvent = 0;
        pEvents->GetEvent(&pEvent, NEntityEvents::CEventFilter_None());
        if (pEvent)
            return true;
    }
    return false;
}