// CTCInventory::UseContextSensitiveItem(long quickSlot) -- for a positive quick-access def: if its context-sensitive sub-def is a type-6 item with a slot in [0, 6), remember the slot's previous item and put this one in it; then use the item held in the primary slot when it is alive and of that def, otherwise use the def itself
// Leaf: ?UseContextSensitiveItem@CTCInventory@@QAEXJ@Z
// Naming wave 18: the interface-presence stand-in CPresenceBits is std::bitset<274> (STLport 4.6); its test is ?test@?$bitset@$0BBC@@std@@QBE_NI@Z (name-only).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00583A92, 323 bytes, `ret 4`. Size TU with a frame pointer:
//   `#pragma optimize("y", off)` + `("s", on)` (`leave`, `push 46h ; pop ebx`).
// Callees: std::bitset<>::test @ 0x00410DE0 and CVectorMap<ETCInterfaceType, CTCBase*>::LowerBound const @ 0x004365B0
//   (inlined GetInterface for CTCCarrying, type 0x46), CTCBase::GetDefinitionManager const @ 0x006869D0,
//   CDefinitionManager::GetDef<CThingBaseDef> const @ 0x0042AF3C, CDefClassBase::GetSubDef<CContextSensitiveItemDef> const @ 0x005933C8
//   (landed), CTCCarrying::GetThingInPrimarySlot @ 0x006A1440, IS_THING_ALIVE<CThing*> @ 0x0040DCE0 (__fastcall), the
//   inventory's own virtual slots 33 (+0x84, use by def) and 34 (+0x88, use a thing), the defs' virtual slot 1.
// Layout: retail CTCInventory (engine/CTCInventory.h, STLport 4.6 12-byte vectors): ContextSensitiveItems begin +0x154, the slot item
//   arrays' begin words +0x1E4 / +0x1F0; CContextSensitiveItemDef +0x28 item type, +0x34 slot; retail CThing bitset
//   +0x20, interface map +0x44, def index +0x8C (unsigned short).
#include "fable_compiler.h"
#pragma optimize("y", off)
#pragma optimize("s", on)

class CTCBase;
namespace std {                                                       // STLport 4.6 <bitset>: _Base_bitset<9> words + bitset<274>
template <unsigned int _Nb> class bitset { public:
    // the row lays the 9 words (36 bytes) out itself: the stand-in was an empty class
    bool test(unsigned int __pos) const;                            // 0x00410DE0 ?test@?$bitset@$0BBC@@std@@QBE_NI@Z
};
}
// agentNF16: the stand-in CInterfaceMap struct is the explicit specialisation of CVectorMap<ETCInterfaceType, CTCBase*> (the landed
//   0x0074EE90 idiom); 0x004365B0 is its const LowerBound (both original PDBs, Codex pass 20 / queue land1011bu).
enum ETCInterfaceType { };
namespace std { template <class T1, class T2> struct pair { T1 first; T2 second; }; }
template <class K, class V> class CKeyPairCompareLess;
template <class K, class V, class C> class CVectorMap;
template <> class CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > { public:
    typedef std::pair<ETCInterfaceType, CTCBase*> value_type;
    value_type* _M_start;                                   // +0x00 (the STLport vector)
    value_type* _M_finish;                                  // +0x04
    const value_type* LowerBound(const ETCInterfaceType& key) const;   // 0x004365B0
};
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;
class CThing {
public:
    unsigned char _pad00[0x20];
    std::bitset<274> present;                                  // +0x20 std::bitset of interface types
    unsigned char _pad21[0x44 - 0x21];
    CInterfaceMap m_interfaces;                             // +0x44
    unsigned char _pad4c[0x8c - 0x4c];
    unsigned short DefIndex;                                // +0x8C
    unsigned char _pad8e[0x91 - 0x8e];
    bool Dead : 1;                                          // +0x91 bit 0 (engine/CThing.h)
    bool IsDead() const { return Dead; }                    // ?IsDead@CThing@@QBE_NXZ
    template<class T> FABLE_FORCEINLINE bool GetInterface(T** ppOut, long interfaceType)
    {
        if (present.test(interfaceType)) {
            ETCInterfaceType type = (ETCInterfaceType)interfaceType;
            const CInterfaceMap* map = &m_interfaces;
            const CInterfaceMap::value_type* it = map->LowerBound(type);
            if (it == map->_M_finish || interfaceType < it->first)
                it = map->_M_finish;
            *ppOut = (T*)it->second;
            return true;
        }
        return false;
    }
};

class CTCCarrying { public:
public:
    CThing* GetThingInPrimarySlot() const;   // 0x006A1440 (Ego_r.pdb QBE)
};

// Copy fix (PLAN3 S2_FC4, family (c)): HEAD's same-TU stand-in bodies defined ??$GetSubDef@VCContextSensitiveItemDef@@@CDefClassBase@@QBE_NPAV?$CDefPointer@$$CBVCContextSensitiveItemDef@@@@@Z
//   (home 0x005933C8) and ??$GetDef@VCThingBaseDef@@@CDefinitionManager@@QBE_NJPAV?$CDefPointer@$$CBVCThingBaseDef@@@@@Z (home 0x0042AF3C) with fake bytes
//   over made-up LookUpDef / LookUpSubDef callees, both referenced by the graded calls (home-first in catalog order: open copy defects). The def
//   side moves onto the shared engine/CContextSensitiveItemDef.h (FABLE_RETAIL_CCONTEXTSENSITIVEITEMDEF_CLASS: its in-class inline StatGetTypeName;
//   the landed ItemType +0x28 / Slot +0x34 are Ego_r's Type / ExtraData1), CThingBaseDef.h and CDefinitionManager.h: the visible noinline
//   GETSUBDEF_BODY and GETDEF_GLOBAL_BODY (REREAD SetDynamicCast) are the real bodies, and this TU's optimize("y", off) / ("s", on) gives both
//   instances the homes' size-mode forms. The TU's own LowerBound body stays as landed; IS_THING_ALIVE is the shared engine/ThingAlive.h body.
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_GLOBAL_BODY
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_CCONTEXTSENSITIVEITEMDEF_CLASS
#include "fable_string.h"
#include "engine/CThingBaseDef.h"
#include "engine/CContextSensitiveItemDef.h"
#include "engine/CDefinitionManager.h"
class CGameDefinitionManager : public CDefinitionManager
{
};

template <class T> struct CRetailVector {                   // STLport vector (12 bytes)
    T* _M_start;
    T* _M_finish;
    T* _M_end_of_storage;
    T* begin() const { return _M_start; }
    T& operator[](unsigned int n) { return *(begin() + n); }
};

// Same-TU stand-ins (see 0x00801A50): with these bodies visible VC7.1 sees that the key, def-pointer and thing
// addresses do not escape, and packs the frame as retail did (key in the carrying word, the item def and the held
// thing in the dead argument slot).
#pragma auto_inline(off)
// inline + noinline: this TU's copy is pick-any (COMDAT selection 2), as the owners 0x0040F020 / 0x004365B0 and every other landed copy emit it (was a strong selection-1 copy).
#pragma optimize("ty", on)   // the /O2 body of 0x0040F020 / 0x004365B0 (60 bytes), not this size-mode TU's
inline __declspec(noinline) const CInterfaceMap::value_type* CInterfaceMap::LowerBound(const ETCInterfaceType& key) const
{
    const value_type* it = _M_start;
    int len = int(_M_finish - _M_start);
    while (len > 0) {
        int half = len / 2;
        const value_type* middle = it + half;
        if (middle->first < key) {
            it = middle + 1;
            len = len - half - 1;
        } else
            len = half;
    }
    return it;
}
#pragma optimize("", on)
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_IS_THING_ALIVE_THING_SPEED_OWNER       // IS_THING_ALIVE<CThing*> 0x0040DCE0
#include "engine/ThingAlive.h"
#pragma optimize("y", off)
#pragma optimize("s", on)
#pragma auto_inline(on)

class CTCBase
{
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32();
    virtual void UseItemDef(long defIndex, bool& used);     // slot 33 (+0x84)
    virtual void UseItemThing(CThing* thing, bool& used);   // slot 34 (+0x88)
protected:
    const CGameDefinitionManager& GetDefinitionManager() const;   // 0x006869D0
};
namespace NInventory {
class CTCInventoryBase : public CTCBase
{
public:
};
}

class CTCInventory : public NInventory::CTCInventoryBase { public:

    CThing*       ParentThing;                              // +0x04 CTCBase
    unsigned char _pad008[0x154 - 0x08];
    CRetailVector<long> ContextSensitiveItems;                   // +0x154
    unsigned char _pad160[0x1e4 - 0x160];
    CRetailVector<long> SlotItems;                          // +0x1E4
    CRetailVector<long> PreviousSlotItems;                  // +0x1F0

    void UseContextSensitiveItem(long quickSlot);
};

void CTCInventory::UseContextSensitiveItem(long quickSlot)
{
    CTCCarrying* carrying = 0;
    ParentThing->GetInterface(&carrying, 0x46);
    if (ContextSensitiveItems[quickSlot] > 0) {
        CDefPointer<const CThingBaseDef> thingDef;
        if (GetDefinitionManager().GetDef(ContextSensitiveItems[quickSlot], &thingDef)) {
            CDefPointer<const CContextSensitiveItemDef> itemDef;
            if (thingDef->GetSubDef(&itemDef) && itemDef->Type == CONTEXT_SENSITIVE_OPINION_EXPRESSION && itemDef->ExtraData1 >= 0 && itemDef->ExtraData1 < 6) {
                PreviousSlotItems[itemDef->ExtraData1] = SlotItems[itemDef->ExtraData1];
                SlotItems[itemDef->ExtraData1] = ContextSensitiveItems[quickSlot];
            }
        }
        CThing* held = carrying->GetThingInPrimarySlot();
        if (IS_THING_ALIVE(held) && held->DefIndex == ContextSensitiveItems[quickSlot]) {
            bool used;
            UseItemThing(held, used);
        } else {
            bool used;
            UseItemDef(ContextSensitiveItems[quickSlot], used);
        }
    }
}