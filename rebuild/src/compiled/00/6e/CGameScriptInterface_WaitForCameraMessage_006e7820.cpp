// CGameScriptInterface::WaitForCameraMessage(const CCharString& message) const -- block the calling script, a frame at a time, until a camera message event (type 0x2B) targets a live thing whose scripted camera spline (TC 0x3F) carries this message; the matching event is consumed
// Leaf: ?WaitForCameraMessage@CGameScriptInterface@@UBEXABVCCharString@@@Z
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006E7820, length 243 bytes (+ int3 padding), `ret 4`.
// Signature from Ego_r.pdb: ?WaitForCameraMessage@CGameScriptInterface@@UBEXABVCCharString@@@Z.
// Callees: CMessageEventFilter_IsOfType::operator() @ 0x006AF1C0 (the FindMostRecentMessage template inlined),
//   CBaseIntelligentPointer::GetPItem @ 0x00A01B50, the TC map lower bound @ 0x0040F020, CTCCameraPointScriptedSpline::
//   HasMessage(const CCharString&) @ 0x0075D2B0, CMessageEventManager::RemoveMessage @ 0x00493B5B, the script runner's
//   virtual slot 2 (yield one frame). Global: the script runner @ 0x013D2838 (stop byte +5).
// Layout and shape: the landed CheckForCameraMessage 0x006E7920 model (World +4, message manager +0x60, PTarget +0x48,
//   the zero-mask IsThingOfType that keeps `xor cl,cl ; jne` and the dead item store in the filter's frame word), wrapped
//   in a `do { ... yield; } while (!stop)` loop; here the message manager's FindMostRecentMessage template (landed
//   0x00746260 form) is inlined, so the list head is re-read every step and the event (node + 8) lives in ebp; the
//   GetInterface end/hit choice is one ternary so the spline lands straight in ecx for HasMessage.
#include "fable_compiler.h"
class CCharString;

class CTCBase;
// agentNF16: the stand-in CInterfaceMap_Retail struct is the explicit specialisation of CVectorMap<ETCInterfaceType, CTCBase*> (the landed
//   0x0074EE90 idiom); 0x0040F020 is its LowerBound (NF14 / established spelling).
enum ETCInterfaceType { };
namespace std { template <class T1, class T2> struct pair { T1 first; T2 second; }; }
template <class K, class V> class CKeyPairCompareLess;
template <class K, class V, class C> class CVectorMap;
template <> class CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > { public:
    typedef std::pair<ETCInterfaceType, CTCBase*> value_type;
    value_type* _M_start;                                   // +0x00 (the STLport vector)
    value_type* _M_finish;                                  // +0x04
    value_type* LowerBound(const ETCInterfaceType& key);    // 0x0040F020
};
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap_Retail;
class CThing { public:
    enum { ThingTypeMask = 0 };
    unsigned char _pad00[0x20];
    unsigned long m_presentBits[9];       // +0x20 std::bitset of the interface types present
    CInterfaceMap_Retail m_interfaces;                       // +0x44
    unsigned char _pad4c[0x20];
    unsigned long ThingTypeFlags;         // +0x6c
    unsigned char _pad70[0x21];
    unsigned char m_dead : 1;             // +0x91 bit 0
    unsigned char m_91_1 : 7;
    template<class T> FABLE_FORCEINLINE bool GetInterface(T** ppOut, long interfaceType)
    {
        if (m_presentBits[interfaceType >> 5] & (1UL << (interfaceType & 31))) {
            ETCInterfaceType type = (ETCInterfaceType)interfaceType;
            CInterfaceMap_Retail* map = &m_interfaces;
            CInterfaceMap_Retail::value_type* it = map->LowerBound(type);
            *ppOut = (T*)((it == map->_M_finish || interfaceType < it->first) ? map->_M_finish : it)->second;
            return true;
        }
        return false;
    }
};

template <class T> inline bool IsThingOfType(const CThing* const& thing)
{
    unsigned long mask = T::ThingTypeMask;
    return (thing->ThingTypeFlags & mask) == mask;
}

class CBaseObject;
struct CBaseIntelligentPointer {
    void* __vftable;
    void* Info;
    CBaseObject* GetPItem() const;                  // 0x00A01B50
};
template<class T> class CIntelligentPointer : public CBaseIntelligentPointer { public:
    T* GetPTypedItem() const
    {
        return (GetPItem() != 0 && IsThingOfType<T>((T*)GetPItem())) ? (T*)GetPItem() : 0;
    }
};

class CMessageEvent { public:
    unsigned char _pad[0x48];
    CIntelligentPointer<CThing> PTarget;            // +0x48
};
class CMessageEventFilter_IsOfType { public:
    long m_type;
    CMessageEventFilter_IsOfType(long type) : m_type(type) {}
    bool operator()(const CMessageEvent& event) const;    // 0x006AF1C0 Ego_r/FableWin ??RCMessageEventFilter_IsOfType@@QBE_NABVCMessageEvent@@@Z
};
struct SMessageNode {                               // list node: next, prev, then the event at +8
    SMessageNode* m_pNext;
    SMessageNode* m_pPrev;
    unsigned char m_value[0x58];
    const CMessageEvent* GetEvent() const { return (const CMessageEvent*)m_value; }
};
class CMessageEventManager { public:
    void*         World;                            // +0x00
    SMessageNode* m_pHead;                          // +0x04 list<CMessageEvent> sentinel
    template<class TFilter> const CMessageEvent* FindMostRecentMessage(const TFilter& filter) const   // Ego_r.pdb + FableWin.pdb: const, returns a const event
    {
        for (SMessageNode* node = m_pHead->m_pNext; node != m_pHead; node = node->m_pNext) {
            const CMessageEvent* event = node->GetEvent();
            if (filter(*event))
                return event;
        }
        return 0;
    }
    void RemoveMessage(const CMessageEvent* message);   // 0x00493B5B
};
#include "engine/CCountedPointer.h"
class CWorld { public:
    virtual void w000();
    unsigned char _pad04[0x5c];
    CCountedPointer<CMessageEventManager> PMessageEventManager;    // +0x60
};

class CTCCameraPointScriptedSpline { public:
    bool HasMessage(const CCharString& message);    // 0x0075D2B0
};


// NF52 (round 7): the running script process at 0x013D2838 is the established ?g_pScriptRunner@@3PAVCSuspendableProcessMicrothread@@A
// (descriptive, the spelling of the landed 0x00A44660 InternalSwitchToProcess / 0x00A44880 RunSuspendableProcess that store it) over
// engine/CSuspendableProcessMicrothread.h: StopRunning +0x05 (CASuspendableProcess) and the slot-2 virtual SuspendSuspendableProcess
// (the frame yield). Was the local CScriptRunner stand-in (m_bStopRequested / YieldFrame).
#include "engine/CSuspendableProcessMicrothread.h"
extern CSuspendableProcessMicrothread* g_pScriptRunner;   // 0x013D2838

// CGameScriptInterface is the retail game-script interface from the shared headers (FABLE_RETAIL_NSCRIPT opt-in:
//   CGameScriptInterface : CGameScriptInterfaceBase : CBaseClassNonCopyable : CBaseClass, vtable 0x01260F0C, 918 slots).
#define FABLE_RETAIL_NSCRIPT
#include "engine/CGameScriptInterface.h"

void CGameScriptInterface::WaitForCameraMessage(const CCharString& message) const
{
    do {
        const CMessageEvent* event = World->PMessageEventManager->FindMostRecentMessage(CMessageEventFilter_IsOfType(0x2b));
        if (event) {
            CThing* thing = event->PTarget.GetPTypedItem();
            CTCCameraPointScriptedSpline* spline;
            if (thing && !thing->m_dead && thing->GetInterface(&spline, 0x3f)) {
                if (spline->HasMessage(message) == true) {
                    World->PMessageEventManager->RemoveMessage(event);
                    return;
                }
            }
        }
        g_pScriptRunner->SuspendSuspendableProcess();
    } while (!g_pScriptRunner->StopRunning);
}