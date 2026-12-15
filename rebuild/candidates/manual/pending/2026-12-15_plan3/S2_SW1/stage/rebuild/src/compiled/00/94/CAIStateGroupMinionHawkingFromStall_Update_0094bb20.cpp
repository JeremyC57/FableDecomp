// CAIStateGroup_MinionHawkingFromStall::Update() -- walk to the stall (1.5m), shout the shop's hawking speech at it and pick up a new customer; schedule the next hawk 75..149 frames ahead and terminate
// Grade: RELOCATION_MATCH -- the presence test reads the bit word into a local and shifts it (`mov ecx,[eax+30h] ; shr ecx,10h ; and cl,1`; the masked form narrows to a byte load); the thing's def is a CDefPointer member (+0x70) reached through operator-> on a named shopThing local, which loads it into eax ahead of the holder's address
// Leaf: ?Update@CAIStateGroup_MinionHawkingFromStall@@UAEXXZ
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: re-padded by-value maps +8.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0094BB20, length 384 bytes (+ int3 padding).
// Callees: CVectorMap::LowerBound @ 0x0040F020 (inlined GetInterface 0x90 = CTCShopKeeper, bit 16 of +0x30 as a
//          bitset::test byte), CTCShopKeeper::GetShopTC @ 0x00798F50 / AcquireNewCustomer @ 0x00799900,
//          CDefClassBase::GetSubDef<...> @ 0x005130A0 on the shop thing's def (+0x04 -> +0x70), CBaseIntelligentPointer
//          ctor/GetPItem/SetPItem (by-value pointers: CIntelligentPointer<const CThing> vtable 0x01237F1C,
//          CIntelligentPointer<CThingCreatureBase> vtable 0x0123E7D8), CAIStateGroupBase::AIAction_MoveToThingProximity
//          @ 0x0097E380 / AIAction_SpeakAISpeechToTarget @ 0x009812C0, GetPWorld @ 0x008FCFC0, GetPWorldSeed @ 0x008FCFD0,
//          GFROR13 @ 0x00497890, CWorld::GetWorldFrame @ 0x0049D870 (static), Terminate @ 0x008FCF40; the def's virtual
//          slot 1 (destroy on the last release).
// Shape: the keeper out pointer shares the key's home; GetSubDef is the same-TU noinline stand-in of the landed CTCShop rows; the def holder is a function-scope CDefPointer whose
//          destructor releases without a null test after Terminate; the speech id is read once into a dead slot.
// Layout: no engine header for this class; modelled locally like the landed OnReplace 0x0094BAD0 (next hawk frame
//          +0x14, PStall +0x18); the sub-def's +0x2c speech id is descriptive.
#include "fable_compiler.h"
#include "engine/EAIAction.h"
#include "engine/EMovementType.h"
class CTCBase;
enum ETCInterfaceType { };                                   // CTCBase interface type (values unused here)
#include "engine/CVectorMap.h"
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;
struct CDefPointee {
    virtual void v00();
    virtual void Destroy();                     // slot 1
    long m_refCount;                            // +0x04
    void Release() { if (--m_refCount == 0) Destroy(); }
};
class CShopDef : public CDefPointee { public:
    unsigned char _pad08[0x2c - 0x08];
    unsigned long HawkSpeech;                   // +0x2c (descriptive)
};
// agentNF15: the pointee is held non-const whatever T is (engine/CDefPointer.h stores CDefPointeeBase*), so the
//   CDefPointer<const T> out slots of the const def lookups keep the landed member code.
template <class T> struct CDefNonConst { typedef T Type; };
template <class T> struct CDefNonConst<const T> { typedef T Type; };
template <class T> class CDefPointer { public:
    typename CDefNonConst<T>::Type* Object;
    CDefPointer() : Object(0) { }
    ~CDefPointer() { Object->Release(); }
    typename CDefNonConst<T>::Type* operator->() const { return Object; }
};
class CDefClassBase { public:
    template <class T> bool GetSubDef(CDefPointer<const T>* out) const;   // 0x005130A0 GetSubDef<CShopDef> (Ego_r.pdb member template)
};
void* Find_CDefClassBase_GetSubDef(const void* owner);   // stand-in callee of the stand-in body below
#pragma auto_inline(off)
template <> __declspec(noinline) bool CDefClassBase::GetSubDef<CShopDef>(CDefPointer<const CShopDef>* out) const
{
    void* def = Find_CDefClassBase_GetSubDef(this);
    if (!def)
        return false;
    out->Object = (CShopDef*)def;
    return true;
}
#pragma auto_inline(on)

class CThing { public:
    unsigned char _pad0[0x20];
    unsigned long m_presentBits[9];             // +0x20
    CInterfaceMap m_interfaces;                 // +0x44
    unsigned char _pad9[0x1c];
    CDefPointer<CDefClassBase> PDef;            // +0x70
    bool TestTC(long interfaceType) const       // a bool masked test: VC7.1 narrows it to `shr ; and cl,1`
    {
        unsigned long word = m_presentBits[interfaceType >> 5];
        return ((word >> (interfaceType & 31)) & 1) != 0;
    }
    template<class T> FABLE_FORCEINLINE bool GetInterfaceT(T** ppOut, long interfaceType)
    {
        bool has = TestTC(interfaceType);
        if (has) {
            ETCInterfaceType type = (ETCInterfaceType)(interfaceType);
            CInterfaceMap* map = &m_interfaces;
            CInterfaceMap::value_type* it = map->LowerBound(type);
            if (it == map->end() || interfaceType < it->first)
                it = map->end();
            *ppOut = (T*)it->second;
        }
        return has;
    }
};
class CTCShop { public:
    void* __vftable;
    CThing* PThing;                             // +0x04
};
class CTCShopKeeper { public:                          // interface 0x90
    CTCShop* GetShopTC() const;                       // 0x00798F50   // naming step 3: ?GetShopTC@CTCShopKeeper@@QBEPAVCTCShop@@XZ (PDB access/const)
    void AcquireNewCustomer();                  // 0x00799900
};
class CWorld { public:
    static long __fastcall GetFrame();                // 0x0049D870
};
long __fastcall GFROR13(unsigned long value);   // 0x00497890

class CBaseObject;
struct CBaseIntelligentPointer {
    virtual void v00();
    CThing* m_pItem;                            // +0x04
    CBaseIntelligentPointer();                  // 0x00A01B10
    virtual ~CBaseIntelligentPointer();                 // 0x00A01C10
    CBaseObject* GetPItem() const;                   // 0x00A01B50
    void SetPItem(CBaseObject*a0);                // 0x00A01B90
};
template <class T>
class CIntelligentPointer : public CBaseIntelligentPointer { public:
    virtual void v00();
    FABLE_FORCEINLINE CIntelligentPointer(T* item) { SetPItem((CBaseObject*)((CThing*)item)); }
    FABLE_FORCEINLINE CIntelligentPointer(const CBaseIntelligentPointer& other) { SetPItem((CBaseObject*)(((CThing*)other.GetPItem()))); }
};
class CThingCreatureBase;
class CAIBrain { public:
    unsigned char _pad[0x18];
    CThing* PCreature;                          // +0x18
};

class CAIStateGroupBase { public:
    virtual ~CAIStateGroupBase();
    CAIBrain* PBrain;                           // +0x04
    long ScriptAIPriority;                      // +0x08
    void* Name_PStringData;                     // +0x0c
    unsigned char Terminated;                   // +0x10
    unsigned char Priority;                     // +0x11
    unsigned char Enabled;                      // +0x12
    unsigned char _pad_0x13;
    CThing* GetCreature() const { return PBrain->PCreature; }
protected:
    CWorld& GetWorld() const;                        // 0x008FCFC0 ?GetWorld@CAIStateGroupBase@@IBEAAVCWorld@@XZ (Ego_r/FableWin, protected; agentNF16: was GetPWorld)
public:
    protected:
    unsigned long* GetPWorldSeed() const;             // 0x008FCFD0
    public:
    unsigned long Random(unsigned long range)
    {
        unsigned long* seed = GetPWorldSeed();
        *seed = *seed * 0x24A1U + 0x24DFU;
        *seed = GFROR13(*seed);
        return *seed % range;
    }
    protected: EAIActionReturn AIAction_MoveToThingProximity(EAIActionRepeat repeat, CIntelligentPointer<const CThing> target, float proximity,
        bool& reached, EMovementType movement, bool a, bool b, bool c, bool d, float speed); public:   // 0x0097E380
    long AIAction_SpeakAISpeechToTarget(long repeat, CIntelligentPointer<CThingCreatureBase> speaker,
        CIntelligentPointer<const CThing> target, unsigned long speech, bool interrupt, long priority);   // 0x009812C0
    void Terminate();                           // 0x008FCF40
};

struct CAIStateGroup_MinionHawkingFromStall : CAIStateGroupBase {
    long NextHawkFrame;                         // +0x14 (descriptive)
    CBaseIntelligentPointer PStall;             // +0x18
    virtual void Update();   // virtual: RTTI slot, Ego_r / FableWin `U` (plan 3 kit SW1)
};

void CAIStateGroup_MinionHawkingFromStall::Update()
{
    CTCShopKeeper* keeper;
    GetCreature()->GetInterfaceT(&keeper, 0x90);
    CTCShop* shop = keeper->GetShopTC();
    CThing* shopThing = shop->PThing;
    {
    CDefPointer<const CShopDef> def;
    shopThing->PDef->GetSubDef(&def);
    unsigned long speech = def->HawkSpeech;
    bool reached;
    if (AIAction_MoveToThingProximity(ACTION_REPEAT_UNTIL_FINISHED, CIntelligentPointer<const CThing>(PStall), 1.5f, reached, AI_MOVEMENT_WALKING,
            true, false, true, true, 0.0f) == 2) {
        AIAction_SpeakAISpeechToTarget(1, CIntelligentPointer<CThingCreatureBase>((CThingCreatureBase*)GetCreature()),
            CIntelligentPointer<const CThing>(PStall), speech, false, 0x93);
        keeper->AcquireNewCustomer();
    }
    NextHawkFrame = GetWorld().GetFrame() + Random(75) + 75;
    Terminate();
    }
}