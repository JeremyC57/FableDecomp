// CTCPerceiveThing::ReactToAlerts() -- find the most recent alert message (type 0xC) the owner can see or hear;
// Leaf: ?ReactToAlerts@CTCPerceiveThing@@AAEXXZ
// when its sender is alive, an ally of the owner, and the script thing the event names is our tracked thing (+0x0c),
// become directly aware of the perceived thing.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00744D00, length 162 bytes (+ int3 padding).
// Identity: ?ReactToAlerts@CTCPerceiveThing@@AAEXXZ (Ego_r.pdb and FableWin.pdb); the caller CTCPerceiveThing::UpdateHearing 0x00744FB0 (landed) ends with it on
// its own `this`, and the callee 0x007449B0 is CTCPerceiveThing::SetAsDirectlyAwareOfPerceivedThing (landed). PerceivedThing is the class's member at +0x0c.
// Callees: CTCBase::PeekWorld() const @ 0x00686A80 (`[0x013B8A1C]+24h`, +0x60 = PMessageEventManager),
// CMessageEventManager::FindMostRecentMessage<CFilter_Bind2<IsOfType, CanBeSeenOrHeard>> @ 0x00746260,
// CBaseIntelligentPointer::GetPItem @ 0x00A01B50, AreThingsAllies @ 0x0076D4F0 (__fastcall),
// CGameScriptThing::GetPThing @ 0x006AF520, SetAsDirectlyAwareOfPerceivedThing @ 0x007449B0.
// Shape: the filter chain `IsOfType(0xc) && CanBeSeenOrHeard(owner)` as temporaries (two one-word filters and the Bind2
//   {&first, &second} pair in the 0x10 frame) the manager through an inline
//   accessor (the filter address is pushed after the world call); the sender goes through the landed 0x008D04E0 typed-item
//   test (`GetPItem() != 0 && IsThingOfType<CThing>(GetPItem())`: the rvalue bound to the const reference is the dead frame
//   store, the zero mask the constant `xor al,al ; jne`), then a named alive sender for AreThingsAllies and a named
//   GetPThing() result compared with PerceivedThing (GetPThing is called before its GetPItem).
#include "fable_compiler.h"
#define FABLE_RETAIL_CTCPERCEIVETHING_SMELL
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_STATTYPEFLAGS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CThing.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CTCPerceiveThing.h"
#include "engine/CFilter_Bind2.h"

class CMessageEventFilter_IsOfType { public: long Type; CMessageEventFilter_IsOfType(long type) : Type(type) { } };
class CMessageEventFilter_CanBeSeenOrHeard { public: const CThing* PPerceiver; CMessageEventFilter_CanBeSeenOrHeard(const CThing* perceiver) : PPerceiver(perceiver) { } };
template<class A, class B> inline CFilter_Bind2<A, B> operator&&(const A& a, const B& b) { return CFilter_Bind2<A, B>(a, b); }

class CThingCreatureBase;
class CGameScriptThing { public:
};
class CMessageEvent : public CGameScriptThing { public:
    template <class T> T* GetPTarget() const;               // 0x006AF520
    unsigned char _pad[0x48];
    CIntelligentPointer<CThing> PSender;        // +0x48
};
class CMessageEventManager { public:
    template<class TFilter> const CMessageEvent* FindMostRecentMessage(const TFilter& filter) const;   // 0x00746260
};
class CWorld { public:
    unsigned char _pad[0x60];
    CMessageEventManager* PMessageEventManager; // +0x60
    CMessageEventManager* GetPMessageEventManager() const { return PMessageEventManager; }
};

// the landed 0x008D04E0 / 0x008941A0 typed-item test: the rvalue GetPItem() binds to the const reference through a frame
// temporary (the dead store) and the zero mask folds the test to a constant (`xor al,al ; jne`)
template <class T> inline bool IsThingOfType(const CThing* const& thing)
{
    unsigned long mask = T::StatGetTypeFlags();
    return (thing->GetTypeFlags() & mask) == mask;
}

// Naming (NF443 gen, 2026-11-25): callee-only rebind of this row's calls to their PDB spellings (T1 tracker; the target
//   self rows' Leaf / PDB name sets), through a bodiless declaration or the row's own model (no layout; rulings r2/r3, NF438 q1 friend):
//   0x0076D4F0 ?AreThingsAllies@CTCEnemy@@SI_NABVCThing@@0@Z (was ?AreThingsAllies@@YI_NPAVCThing@@0@Z)
class CTCEnemy { public: static bool __fastcall AreThingsAllies(CThing const&, CThing const&); };
void CTCPerceiveThing::ReactToAlerts()
{
    CThing* owner = ParentThing;
    const CMessageEvent* ev = PeekWorld().GetPMessageEventManager()->FindMostRecentMessage(
        CMessageEventFilter_IsOfType(0xc) && CMessageEventFilter_CanBeSeenOrHeard(owner));
    if (ev != 0) {
        const CIntelligentPointer<CThing>& sender = ev->PSender;
        if (sender.Get() != 0 && IsThingOfType<CThing>(sender.Get())) {
            CThing* thing = sender.Get();
            if (thing != 0 && !thing->IsDead() && CTCEnemy::AreThingsAllies(*(thing), *(owner))) {
                CThing* perceived = (CThing*) ev->GetPTarget<CThingCreatureBase>();
                if (PerceivedThing.Get() == perceived)
                    SetAsDirectlyAwareOfPerceivedThing();
            }
        }
    }
}
