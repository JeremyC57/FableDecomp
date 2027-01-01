// CAIStateGroup_MinionMotherConsoleChild::Update() -- for each child-hurt-go-to-mother event (type 0x18) in the mother's entity events: look at the living child and, once it is within 3 units (or dead or gone), play the ST_BLOW_KISS_LOOP animation; stop when the look fails, the child is still too far away or the animation fails; then terminate
// Leaf: ?Update@CAIStateGroup_MinionMotherConsoleChild@@UAEXXZ
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: re-padded by-value maps +8.
//   loop instead of `break` (VC7.1 tail-merges it into the shared Terminate). With the break, the function has one exit path
//   through the loop and VC7.1 shrink-wraps the esi/edi pushes after the presence test and swaps this/child (ebp/edi); the
//   duplicated exit keeps all four pushes at entry with this in edi and the 0x18 predicate / child in ebp, as retail.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0091E750, length 432 bytes, plain `ret` (virtual).
// Callees: the const component-map LowerBound @ 0x004365B0 (inlined lookup 0x42 = CTCEntityEvents, bit 2 of +0x28),
// CTCEntityEvents::GetEvent<NEntityEvents::CEventChildHurtGoToMother, NEntityEvents::CIsEventOfType> @ 0x00915760,
// CBaseIntelligentPointer::GetPItem @ 0x00A01B50 (the event's child at +8), ctor @ 0x00A01B10 / SetPItem @ 0x00A01B90
// (CIntelligentPointer<const CThing> vtable 0x01237F1C, by value), AIAction_LookAtThing @ 0x0097D6F0,
// CThingCreatureBase::PeekPos @ 0x006A4D00, CThing::PeekPos @ 0x004C73D0, CCharString(const char*, long)
// @ 0x0099EBF0 ("ST_BLOW_KISS_LOOP" @ 0x0128FFB0) / ~CCharString @ 0x0099EAE0, CCreatureAction_PlayAnimation ctor
// @ 0x008424F0, AIAction_PerformAction @ 0x0097D8B0, ~CCreatureActionBase @ 0x00693EF0, Terminate @ 0x008FCF40.
// Data: 9.0f @ 0x0125EF98, 1/360 immediate.
// Shape: the PlayAnimation action is the landed 0x00958000 `&temporary` with the implicit CCharString conversion temporary
// built first; the event loop is `while (GetEvent(&event, CIsEventOfType(0x18)) && result != 1)`; GetEvent is the
// template of 0x00915760 with its body visible and out of line (it sits next to this function in retail's TU), so the predicate's re-store is hoisted
// out of the loop; GetInterface is a plain (not forced) inline returning its `present` local, which leaves the present
// byte stored in the frame; the distance test sums `X*X + (Y*Y + Z*Z)`.
// Layout: retail CThing interface bitset +0x20 / map +0x44; the event's child pointer +8.
// Naming (NF568, F567-4): the PlayAnimation constructor 0x008424F0 binds its PDB spelling (Ego_r 0x0051CA00 + FableWin 0x01DDEED0)
//   ??0CCreatureAction_PlayAnimation@@QAE@AAVCThingCreatureBase@@ABVCCharString@@ABVCSoundPair@@_N33JJ@Z (was the pointer stand-in); the
//   creature goes by reference as the PDB declares (R489-3).
// Pick-any: ??1?$CCountedPointer@VCEventBase@NEntityEvents@@@@QAE@XZ -- unreferenced (only its own .debug$F), comdat_cmp IDENTICAL to the landed emitter 0x00915760's copy (EXTRA_RULES 2026-12-18 pick-any debt).
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_REVERSE
#include "fable_compiler.h"
#include "engine/EAIAction.h"
class C3DVector { public:
    float X, Y, Z;
    C3DVector() { }
    C3DVector(float x, float y, float z) : X(x), Y(y), Z(z) { }
    C3DVector operator-(const C3DVector& o) const { return C3DVector(X - o.X, Y - o.Y, Z - o.Z); }
    float GetLengthSquared() const { return X * X + (Y * Y + Z * Z); }
};
class CTCBase;
enum ETCInterfaceType { };                                   // CTCBase interface type (values unused here)
#include "engine/CVectorMap.h"
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;
#define FABLE_RETAIL_BASE_OBJECT
#include "engine/CBaseObject.h"
class CThing : public CBaseObject { public:
    unsigned char _pad0[0x20 - 0x08];
    unsigned long m_presentBits[9];             // +0x20 std::bitset of interface types
    CInterfaceMap m_interfaces;                 // +0x44
    unsigned char _pad54[0x3d];
    unsigned char m_flags91;                    // +0x91 bit 0: dead
    const C3DVector& GetPos() const;    // 0x004C73D0
    bool HasTC(long interfaceType) const { return ((m_presentBits[interfaceType >> 5] >> (interfaceType & 31)) & 1) != 0; }
    template<class T> bool GetInterface(T** ppOut, long interfaceType) const
    {
        bool present = HasTC(interfaceType);
        if (present) {
            ETCInterfaceType type = (ETCInterfaceType)(interfaceType);
            const CInterfaceMap* map = &m_interfaces;
            const CInterfaceMap::value_type* it = map->LowerBound(type);
            *ppOut = (T*)((it == map->end() || interfaceType < it->first) ? map->end() : it)->second;
        }
        return present;
    }
};
class CThingPhysical : public CThing { public:
    const C3DVector& PeekPos() const;       // 0x006A4D00
};
class CThingCreatureBase : public CThingPhysical { public:
};

class CBaseObject;
#include "engine/CIntelligentPointer.h"

#include "engine/CCountedPointer.h"
#include "stlport/fable_containers.h"
#include "engine/NEntityEvents_EEventType.h"
#include "engine/NEntityEvents_CEventCreatureCharging.h"   // CEventBase, class table 0x0124F2C4
namespace NEntityEvents {
class CEventChildHurtGoToMother : public CEventBase { public:
    static EEventType __fastcall StatGetType() { return EVENT_CHILD_HURT_GO_TO_MOTHER; }
    CBaseIntelligentPointer PChild;             // +0x08
};
class CIsEventOfType { public:
    EEventType Type;
    CIsEventOfType(EEventType type) : Type(type) { }
    bool operator()(const CEventBase* event) const { return event->GetType() == Type; }
};
}
class CTCEntityEvents { public:                        // interface 0x42
    unsigned char _base[0x0c];                         // CTCBase
    std::list<CCountedPointer<NEntityEvents::CEventBase> > Events;              // +0x0C
    template<class E, class F> bool GetEvent(E** out, const F& filter) const;   // <CEventChildHurtGoToMother, CIsEventOfType>: 0x00915760
};
// The body of engine/CTCEntityEvents.h (FABLE_RETAIL_CTCENTITYEVENTS_GETEVENT_BODY), out of line as in retail's TU
template<class E, class F>
bool CTCEntityEvents::GetEvent(E** out, const F& filter) const
{
    for (std::list<CCountedPointer<NEntityEvents::CEventBase> >::const_reverse_iterator it = Events.rbegin(); it != Events.rend(); ++it) {
        CCountedPointer<NEntityEvents::CEventBase> event = *it;
        if (event->GetType() == E::StatGetType() && filter(event.Get())) {
            *out = static_cast<E*>(event.Get());
            return true;
        }
    }
    return false;
}

class CCharString { public:
    void* PStringData;
    CCharString(const char* text, long length = -1);   // 0x0099EBF0
    ~CCharString();                                      // 0x0099EAE0
};
class CSoundPair { public:
    long FirstSound;
    long LastSound;
    CSoundPair(long first, long last) : FirstSound(first), LastSound(last) { }
};
class CCreatureActionBase { public:
    virtual ~CCreatureActionBase();             // 0x00693EF0
    unsigned char _pad04[0xb0];
};
class CCreatureAction_PlayAnimation : public CCreatureActionBase { public:
    CCreatureAction_PlayAnimation(CThingCreatureBase& creature, const CCharString& animation,
        const CSoundPair& sound, bool a, bool b, bool c, long d, long e);   // 0x008424F0
};

class CAIBrain { public:
    unsigned char _pad[0x18];
    CThingCreatureBase* PCreature;              // +0x18
};
class CAIStateGroupBase { public:
    virtual ~CAIStateGroupBase();
    CAIBrain* PBrain;                           // +0x04
    unsigned char _pad08[0x0c];                 // +0x08..+0x13
    CThingCreatureBase* GetCreature() const { return PBrain->PCreature; }
    void Terminate();                           // 0x008FCF40
    protected: EAIActionReturn AIAction_LookAtThing(EAIActionRepeat repeat, CIntelligentPointer<const CThing> thing, long frames, float speed); public:   // 0x0097D6F0
protected:
    EAIActionReturn AIAction_PerformAction(const CCreatureActionBase& action);   // 0x0097D8B0 (NF35: Ego_r + FableWin IAE?AW4EAIActionReturn@@ABVCCreatureActionBase@@@Z)
public:
};
struct CAIStateGroup_MinionMotherConsoleChild : CAIStateGroupBase {
    virtual void Update();
};

void CAIStateGroup_MinionMotherConsoleChild::Update()
{
    CTCEntityEvents* events;
    if (GetCreature()->GetInterface(&events, 0x42)) {
        NEntityEvents::CEventChildHurtGoToMother* event = 0;
        long result = 4;
        while (events->GetEvent(&event, NEntityEvents::CIsEventOfType(NEntityEvents::EVENT_CHILD_HURT_GO_TO_MOTHER)) && result != 1) {
            CThing* child = ((CThing*)event->PChild.GetPItem());
            if (child != 0 && !(child->m_flags91 & 1)) {
                if (AIAction_LookAtThing(ACTION_REPEAT_UNTIL_FINISHED, CIntelligentPointer<const CThing>(child), 1, 0.0027777f) == 1) {
                    Terminate();
                    return;
                }
                if (!(child->m_flags91 & 1) &&
                    (child->GetPos() - GetCreature()->PeekPos()).GetLengthSquared() > 9.0f)
                    break;
            }
            result = AIAction_PerformAction(CCreatureAction_PlayAnimation(*GetCreature(), "ST_BLOW_KISS_LOOP",
                CSoundPair(0, 0), false, true, false, 0, 0));
        }
    }
    Terminate();
}
