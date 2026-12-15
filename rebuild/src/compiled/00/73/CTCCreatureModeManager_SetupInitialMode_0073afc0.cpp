// CTCCreatureModeManager::SetupInitialMode() -- from the creature's CCreatureModeDef: enter the weapon mode when the creature carries something in its primary slot, swap an idle front mode for a random available idle mode, then enter the def's initial mode
// Leaf: ?SetupInitialMode@CTCCreatureModeManager@@AAEXXZ
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: re-padded by-value maps +8.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0073AFC0, 271 bytes (+ int3 padding).
// Callees: CDefClassBase::GetSubDef<CCreatureModeDef>(CDefPointer<const CCreatureModeDef>*) @ 0x0073DBE0 (manifest
//   "GetSubDef<CAICreatureWillPowerIndicatorDef>" is a byte-twin propagation), CVectorMap<ETCInterfaceType,CTCBase*>::
//   LowerBound const @ 0x004365B0 (inlined GetInterface for type 0x46 = CTCCarrying, bit 6 of the presence word +0x28),
//   CTCCarrying::GetThingInPrimarySlot @ 0x006A1440, AddMode @ 0x0073AE10 (x3), RemoveMode @ 0x0073ABA0, the front
//   mode's virtual slots 8 (+0x20, a bool "may be replaced by an idle mode" test) and 1 (+0x04, GetType),
//   CTCBase::GetWorld @ 0x00686A70, CWorld::GetWorldSeed @ 0x0049D810, GFRandom(range, seed) @ 0x004CDAE0 (__fastcall),
//   the defs' virtual slot 1 (+0x04, delete at the last reference).
// Layout: CTCCreatureModeManager (Ego_r.pdb): PModes (list<CCountedPointer<CModeBase>>, retail 4-byte head) +0x0c;
//   CThing PDef +0x70, interface map +0x44; CCreatureModeDef (Ego_r.pdb 0x44): InitialCreatureMode +0x2c,
//   DefaultWeaponCreatureMode +0x30, AvailableIdleModes (vector<long>) +0x34.
// Shape: the thing's def copied into a counted holder (inline AddRef, release without a null test on the only path that
//   reaches it); the out CDefPointer is declared before the def test (its zero store sits above the `je`); the sub-def is
//   taken out of it into a holder right after GetSubDef (landed CTCChest 0x00750240 idiom); the idle-mode count is a
//   named local computed before GetWorld (the fastcall arguments would evaluate the seed first). GetSubDef needs the
//   same-TU stand-in body (out slot written inline, under auto_inline(off)): with only a declaration VC7.1 treats the
//   out pointer's address as escaping and gives the GetInterface key its own frame word (`sub esp,8`, this/holder swap
//   edi<->ebx); with the stand-in the key reuses the out pointer's `push ecx` word as in retail.
// Name fix (agentNF5 2026-11-10): CWorld 0x0049D810 is ?GetWorldSeed@CWorld@@QBEPAKXZ (Ego_r.pdb / FableWin.pdb; engine/CWorld.h), was GetPRandomSeed.
// Name fix (PLAN3 S2_SPLIT26D): the callee 0x0073DBE0 is Ego_r.pdb / FableWin.pdb
//   ??$GetSubDef@VCCreatureModeDef@@@CDefClassBase@@QBE_NPAV?$CDefPointer@$$CBVCCreatureModeDef@@@@@Z (was the row-local ?GetSubDef@CDefClassBase@@QAE_NPAV?$CDefPointer@VCCreatureModeDef@@@@@Z with a
//   same-TU stand-in body over a made-up FindDef_CDefClassBase_GetSubDef callee). The def side moves onto the shared engine/CCreatureModeDef.h (the inline
//   StatGetTypeName under FABLE_RETAIL_CCREATUREMODEDEF_TYPENAME_INLINE, FableWin.pdb), CThingBaseDef.h and CDefinitionManager.h, whose visible
//   noinline FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY does the stand-in's job (the out slot does not escape); its pick-any COMDAT is
//   object-identical to the home 0x0073DBE0's. The CThing / CTCCreatureModeManager models stay as landed, with the +0x70 word typed
//   CDefPointer<const CThingBaseDef> (CThing.h's member type).
#include "fable_compiler.h"
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY
#define FABLE_RETAIL_CCREATUREMODEDEF_TYPENAME_INLINE
#include "fable_string.h"
#include "engine/CThingBaseDef.h"
#include "engine/CCreatureModeDef.h"
#include "engine/CDefinitionManager.h"
class CTCBase;
class CThing;
enum ETCInterfaceType { };                                   // CTCBase interface type (values unused here)
#include "engine/CVectorMap.h"
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;
class CTCCarrying { public:
public:
    CThing* GetThingInPrimarySlot() const;   // 0x006A1440
};
class CThing { public:
    unsigned char  _pad00[0x20];
    unsigned long  m_presentBits[9];            // +0x20
    CInterfaceMap  m_interfaces;                // +0x44
    unsigned char  _pad54[0x1c];
    CDefPointer<const CThingBaseDef> PDef;      // +0x70 (retail PBaseDef; CThing.h's member type)
    unsigned long HasTC(long interfaceType) const { return m_presentBits[interfaceType >> 5] & (1UL << (interfaceType & 31)); }
    template<class T> FABLE_FORCEINLINE T* GetTC(long wanted) const
    {
        ETCInterfaceType type = (ETCInterfaceType)(wanted);
        const CInterfaceMap* map = &m_interfaces;
        const CInterfaceMap::value_type* it = map->LowerBound(type);
        return (T*)((it == map->end() || wanted < it->first) ? map->end() : it)->second;
    }
};
class CWorld { public:
    unsigned long* GetWorldSeed() const;            // 0x0049D810
};
unsigned long __fastcall GFRandom(unsigned long range, unsigned long* seed);   // 0x004CDAE0

struct CModeBase {
    virtual void v00();
    virtual long GetType();                     // slot 1 (+0x04)
    virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual bool CanBeReplacedByIdleMode();     // slot 8 (+0x20)
};
struct SModeNode {                              // list node: next, prev, CCountedPointer<CModeBase>
    SModeNode* m_pNext;
    SModeNode* m_pPrev;
    CModeBase* m_pMode;
    void*      m_pModeInfo;
};
class CTCBase
{
public:
    virtual void v00();
protected:
    CWorld& GetWorld() const;   // 0x00686A70
};

class CTCCreatureModeManager : public CTCBase { public:
    CThing*    ParentThing;                     // +0x04 (CTCBase)
    unsigned char _pad08[4];
    SModeNode* PModes;                          // +0x0c list head (the sentinel)
    void RemoveMode(unsigned long mode);        // 0x0073ABA0
    bool AddMode(unsigned long mode);           // 0x0073AE10
    CModeBase* FrontMode() const { return PModes->m_pNext->m_pMode; }
private:
    void SetupInitialMode();                    // private (AAE): Ego_r + FableWin; respelled at the chunk 710 landing
};

void CTCCreatureModeManager::SetupInitialMode()
{
    CDefPointer<const CThingBaseDef> thingDef(ParentThing->PDef);
    CDefPointer<const CCreatureModeDef> def;
    if (thingDef.Get()) {
        if (thingDef->GetSubDef(&def)) {
            if (ParentThing->HasTC(0x46)) {
                if (ParentThing->GetTC<CTCCarrying>(0x46)->GetThingInPrimarySlot())
                    AddMode(def->DefaultWeaponCreatureMode);
            }
            if (FrontMode()->CanBeReplacedByIdleMode() && !def->AvailableIdleModes.empty()) {
                RemoveMode(FrontMode()->GetType());
                unsigned long count = def->AvailableIdleModes.size();
                AddMode(def->AvailableIdleModes[GFRandom(count, GetWorld().GetWorldSeed())]);
            }
            if (def->InitialCreatureMode)
                AddMode(def->InitialCreatureMode);
        }
    }
}