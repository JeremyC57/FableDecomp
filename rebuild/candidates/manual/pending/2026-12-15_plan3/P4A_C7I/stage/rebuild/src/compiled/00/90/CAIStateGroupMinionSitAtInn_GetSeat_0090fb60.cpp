// CAIStateGroup_MinionSitAtInn::GetSeat(CThing* owner) -- ask the owner building's tavern component for a free seat
// Leaf: ?GetSeat@CAIStateGroup_MinionSitAtInn@@MAEXPAVCThing@@@Z
// Naming (PLAN5 agent A, P4A_C7I): the callee 0x007BABE0 binds its PDB spelling ?GetFreeSeat@CTCTavern@@QAEPAVCThingObject@@PAVCThingAICreature@@@Z
//   (was ?GetFreeSeat@CTCTavern@@QAEPAVCThing@@PAV2@@Z); the creature and the seat are cast at the call (single inheritance, offset 0).
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: re-padded by-value maps +8.
// Grade: RELOCATION_MATCH (retry 10, RTM 3077) -- the interface lookup written as the ternary entry pick (`((it == last || type < it->type) ? last : it)->component`, the landed 0x00584157 idiom): the component loads straight into ecx
// for the creature and keep it in PSeat.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0090FB60, length 140 bytes (+ int3 padding), `ret 4`. Vtable slot 18.
// Callees: CVectorMap::LowerBound @ 0x0040F020 (inlined lookup on the ARGUMENT, type 0xAB = CTCTavern, bit 11 of the
// bitset dword at +0x34: `test dh,8`), CTCTavern::GetFreeSeat(CThingAICreature*) @ 0x007BABE0 (`ret 4`, called
// on the possibly-null tavern pointer), then the converting CIntelligentPointer temporary (vtable 0x0125A858 =
// CIntelligentPointer<CThingObject>): CBaseIntelligentPointer::CBaseIntelligentPointer @ 0x00A01B10, SetPItem
// @ 0x00A01B90 (twice), GetPItem @ 0x00A01B50, ~CBaseIntelligentPointer @ 0x00A01C10.
// Shape: the tavern is a local INITIALISED to null (`xor ecx,ecx`) and set from the pointer-returning lookup only
// when the bitset says so (HasTC + FindTC, the component lands straight in ecx as `this` of GetFreeSeat); then
// `PSeat = seat` through the temporary in the 8-byte frame. PSeat is +0x14 (CAIStateGroup_UsesSeat's pointer;
// the engine header flattens the base, so the layout is local).
// ---- shared AI state-group model (same shapes as the landed CAIStateGroup_* sources) ----
#include "fable_compiler.h"
class CTCBase;
class CThing;
class CWorld;
class CThingAICreature;

// A thing's component table: the presence bitset at +0x20 (tested inline, bit N of dword N/32) and the sorted
// {type, component} vector map at +0x44 searched with CVectorMap::LowerBound @ 0x0040F020 -- the inlined
// GetInterface<T>() shape of the landed AI bodies (hit path: lookup result; miss path: the never-written slot).
#define FABLE_RETAIL_CTHING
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

struct CBaseIntelligentPointerCtor {            // the full CBaseIntelligentPointer interface (converting temporaries)
    virtual void v00();
    CThing* m_pItem;                            // +0x04
    CBaseIntelligentPointerCtor();              // 0x00A01B10
    CThing* GetPItem() const;                   // 0x00A01B50
    void SetPItem(CThing* item);                // 0x00A01B90
    ~CBaseIntelligentPointerCtor();             // 0x00A01C10
};

// `PThing = thing` is the converting-temporary + inline `SetPItem(other.GetPItem())` assignment (the landed
// 0x00902045 shape): base constructor, the derived vtable store, SetPItem on the temporary, GetPItem from it,
// SetPItem on the member, destructor.
struct CIntelligentPointerThing : CBaseIntelligentPointerCtor {
    FABLE_FORCEINLINE CIntelligentPointerThing(CThing* item) : CBaseIntelligentPointerCtor() { SetPItem(item); }
    FABLE_FORCEINLINE CIntelligentPointerThing& operator=(const CIntelligentPointerThing& other) { SetPItem(other.GetPItem()); return *this; }
};

class CThingObject;
class CTCTavern { public:                              // interface type 0xAB
    CThingObject* GetFreeSeat(CThingAICreature* creature);   // 0x007BABE0 (Ego_r.pdb + FableWin.pdb)
};

struct CThingF : CThing {
    // the pointer-returning lookup
    template<class T> FABLE_FORCEINLINE T* FindTC(long interfaceType)
    {
        ETCInterfaceType type = (ETCInterfaceType)(interfaceType);
        CInterfaceMap* map = &m_interfaces;
        CInterfaceMap::value_type* it = map->LowerBound(type);
        return (T*)((it == map->end() || interfaceType < it->first) ? map->end() : it)->second;
    }
};

struct CAIStateGroup_MinionSitAtInn : CAIStateGroupBase {
    CIntelligentPointerThing PSeat;             // +0x14 CIntelligentPointer<CThingObject>
    protected:
    virtual void GetSeat(CThing* owner);
    public:
};

void CAIStateGroup_MinionSitAtInn::GetSeat(CThing* owner)
{
    CTCTavern* tavern = 0;
    if (owner->HasTC(TCI_TAVERN))
        tavern = ((CTCTavern*)&((CThingF*)owner)->GetTC(TCI_TAVERN));
    CThing* seat = (CThing*)tavern->GetFreeSeat((CThingAICreature*)PBrain->PCreature);
    PSeat = seat;
}