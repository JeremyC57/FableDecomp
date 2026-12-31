// CTCActionUseBuyHouse::GlobalUpdate(bool) -- while waiting for the buy confirmation, take the most recent answer message (type 0x10); if this sign still belongs to a living buyable house, confirm the purchase on a yes, stop waiting, and after the buy question go on to the rent question once the player owns the house; the message is consumed
// Leaf: ?GlobalUpdate@CTCActionUseBuyHouse@@UAEX_N@Z
// Plan phase 2 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). By-value members re-padded to the header layout (re-padded by-value maps +8).
// Retail: Fable.exe (TLC, VC7.1) @ 0x0072EE30, 255 bytes (+17 int3 padding), `ret 4` (the argument is never read);
//   CTCActionUseBuyHouse vtable 0x01266A7C slot 26.
// Callees: CTCBase::GetWorld() 0x00686A70, CMessageEventManager::FindMostRecentMessage<CMessageEventFilter_IsOfType>
//   0x004AB8B0, CVectorMap<ETCInterfaceType,CTCBase*>::LowerBound 0x0040F020, CBaseIntelligentPointer::GetPItem 0x00A01B50,
//   CTCActionUseBuyHouse::ReceivedConfirmation(CTCBuyableHouse*) 0x0072EB40 / OnActionUseRent(CTCBuyableHouse*)
//   0x0072E810, CMessageEventManager::RemoveMessage(const CMessageEvent*) 0x00493B5B.
// Layout: as the OnActionUse sibling 0x0072ED10 (WaitingForConfirmation +0x18, HouseQuestion +0x1c); CWorld
//   PMessageEventManager +0x60 (landed CTCHeroPodium::FrameUpdate); the message's answer word +0x3c; the buyable house's
//   OwnedByPlayer +0x11 (engine/CTCBuyableHouse.h).
// Shape: the message manager is a named local spilled to the frame for the final RemoveMessage; the filter is a
//   temporary with a constructor; the owner lookup is the out-parameter GetInterface with a reference to the owner
//   pointer; WaitingForConfirmation is cleared between the HouseQuestion compare and its jump (statement order).
#include "fable_compiler.h"
class CTCBase;
enum ETCInterfaceType { };                                   // CTCBase interface type (values unused here)
#include "engine/CVectorMap.h"
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;
class CThing {
public:
    unsigned char _pad00[0x20];
    unsigned long m_presentBits[9];             // +0x20
    CInterfaceMap m_interfaces;                 // +0x44
    unsigned char _pad54[0x3d];
    unsigned char m_stateFlags;                 // +0x91 (bit 0: dead)
    FABLE_FORCEINLINE bool HasTC(long interfaceType) const
    {
        if (m_presentBits[interfaceType >> 5] & (1UL << (interfaceType & 31)))
            return true;
        return false;
    }
    template <class T> FABLE_FORCEINLINE T* GetTC(long interfaceType)
    {
        ETCInterfaceType type = (ETCInterfaceType)(interfaceType);
        CInterfaceMap* map = &m_interfaces;
        CInterfaceMap::value_type* it = map->LowerBound(type);
        return (T*)((it == map->end() || interfaceType < it->first) ? map->end() : it)->second;
    }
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
class CBaseIntelligentPointer {                       // vtable 0x0129C95C (Ego_r: vptr + PData, 8 bytes)
public:
    CBaseIntelligentPointer();                           // 0x00A01B10
    virtual ~CBaseIntelligentPointer();                  // 0x00A01C10
    CBaseObject* GetPItem() const;                       // 0x00A01B50
    void SetPItem(CBaseObject* item);                    // 0x00A01B90
private:
    CBaseObjectPointer* PData;                           // +0x04
};
template <class T> class CIntelligentPointer : public CBaseIntelligentPointer {
public:
    T* GetPItem() const { return (T*)CBaseIntelligentPointer::GetPItem(); }
    void SetPItem(T* item) { CBaseIntelligentPointer::SetPItem((CBaseObject*)item); }
};
#pragma pack(push, 1)
class CTCOwnedEntity { public:                         // interface 0x33
    unsigned char _pad00[0x0d];
    CIntelligentPointer<CThing> POwner;             // +0x0d
};
#pragma pack(pop)
class CTCBuyableHouse { public:                        // interface 0xD5
    unsigned char _pad00[0x10];
    bool IsScripted;                            // +0x10
    bool OwnedByPlayer;                         // +0x11
};
class CMessageEvent { public:
    unsigned char _pad00[0x3c];
    long m_answer;                              // +0x3c (1 = yes)
};
class CMessageEventFilter_IsOfType { public:
    long Type;
    CMessageEventFilter_IsOfType(long type) : Type(type) {}
};
class CMessageEventManager { public:
    template <class TFilter> const CMessageEvent* FindMostRecentMessage(const TFilter& filter) const;   // 0x004AB8B0
    void RemoveMessage(const CMessageEvent* message);   // 0x00493B5B
};
class CWorld { public:
    unsigned char         _pad00[0x60];
    CMessageEventManager* PMessageEventManager;  // +0x60
};
class CBuyHouseDef;
template <class T> class CDefPointer { public:
    T* Object;
    T* operator->() const { return Object; }
};

// P4A_R11B2: GlobalUpdate is the virtual override of CTCBase slot 26 at vftable 0x01266A7C (Ego_r + FableWin
// ?GlobalUpdate@CTCActionUseBuyHouse@@UAEX_N@Z; anchor 0x006869A0 ?GlobalUpdate@CTCBase@@UAEX_N@Z): the local CTCBase is polymorphic (retail's
// vptr at +0x00) in place of the old `void* __vftable` word, and the unread argument is the PDB's bool (was long).
class CTCBase
{
public:
    virtual ~CTCBase();
protected:
    CWorld& GetWorld() const;   // 0x00686A70
};

class CTCActionUseBase : public CTCBase {
public:
    CThing* ParentThing;                        // +0x04
    bool    ToBeRemoved;                        // +0x08
    bool    IsInGlobalUpdateTCs;                // +0x09
    void*   PActionUseDef;                      // +0x0c
    bool    Usable;                             // +0x10
};
enum EHouseQuestion { HOUSE_QUESTION_NONE = 0, HOUSE_QUESTION_BUY = 1, HOUSE_QUESTION_RENT = 2 };
class CTCActionUseBuyHouse : public CTCActionUseBase {
public:
    CDefPointer<const CBuyHouseDef> PDef;       // +0x14
    bool           WaitingForConfirmation;      // +0x18
    EHouseQuestion HouseQuestion;               // +0x1c
    void OnActionUseRent(CTCBuyableHouse* house);        // 0x0072E810
    virtual void GlobalUpdate(bool paused);
private:
    void ReceivedConfirmation(CTCBuyableHouse& house);   // 0x0072EB40 ?ReceivedConfirmation@CTCActionUseBuyHouse@@AAEXAAVCTCBuyableHouse@@@Z (Ego_r.pdb + FableWin.pdb, private, reference; name-fix 2026-11-12)
};

void CTCActionUseBuyHouse::GlobalUpdate(bool)
{
    if (WaitingForConfirmation) {
        CMessageEventManager* messages = GetWorld().PMessageEventManager;
        const CMessageEvent* answer = messages->FindMostRecentMessage(CMessageEventFilter_IsOfType(0x10));
        if (answer) {
            CTCOwnedEntity* owned;
            if (ParentThing->GetInterface(&owned, 0x33)) {
                CIntelligentPointer<CThing>& owner = owned->POwner;
                CThing* thing = owner.GetPItem();
                if (thing && !(thing->m_stateFlags & 1)) {
                    thing = owner.GetPItem();
                    if (thing->HasTC(0xd5)) {
                        CTCBuyableHouse* house = thing->GetTC<CTCBuyableHouse>(0xd5);
                        if (answer->m_answer == 1)
                            ReceivedConfirmation(*house);
                        WaitingForConfirmation = false;
                        if (HouseQuestion == HOUSE_QUESTION_BUY && house->OwnedByPlayer)
                            OnActionUseRent(house);
                    }
                }
            }
            messages->RemoveMessage(answer);
        }
    }
}