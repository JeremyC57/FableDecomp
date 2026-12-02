// Leaf: ?HasHitsCausedRush@CAIStateGroup_JackOfBladesStage1@@IAE_NXZ
// CAIStateGroup_JackOfBladesStage1::HasHitsCausedRush() -- true when the boss's hit counter has reached the will-power indicator def's rush threshold (a zero threshold never rushes)
// Plan phase 2 (2026-11-04), CVectorMap wave (stand-in map): the local CInterfaceMap stand-in (and its same-TU LowerBound body) replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<ETCInterfaceType,CTCBase*,CKeyPairCompareLess<..> > derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D; the same-TU noinline LowerBound is the header's); entries read as pair first/second, the map end through end(). Spellings unified: 0040f020: ?LowerBound@CInterfaceMap@@QAEPAUSEntry@1@PBJ@Z -> ?LowerBound@?$CVectorMap@W4ETCInterfaceType@@PAVCTCBase@@V?$CKeyPairCompareLess@W4ETCInterfaceType@@PAVCTCBase@@@@@@QAEPAU?$pair@W4ETCInterfaceType@@PAVCTCBase@@@std@@ABW4ETCInterfaceType@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00972340, length 142 bytes (+ int3 padding).
// Callees: CVectorMap::LowerBound @ 0x0040F020 (inlined interface lookup, type 0xad = CTCBoss, `test ah,20h` on the
// presence dword at +0x34), CDefClassBase::GetSubDef<CJackOfBladesBattleDef> @ 0x008C33E0 (on the
// creature's def at +0x70), the sub-def's virtual slot 1 (destroy) on the last release.
//
// Shape: the creature is a named local (edi); the out-parameter GetInterface template with its result
// ignored (miss arm reads the never-written boss local from the key slot); the sub-def pointer is a
// zero-initialised local in the same frame slot, filled by GetSubDef(&def), and released BY HAND on the
// pointer local (`if (--def->IVRefCount == 0) def->Delete();`, no null test) on both exits: the zero
// threshold exit returns false, the other keeps `boss->m_hitCount == def->NumGetHitsBeforeRush` in bl across the
// release (`cmp [esi+10h],eax ; sete bl`). Member names of the boss/def fields are descriptive.
// Tried: release on the address-taken local (re-read from the frame each use, 166), this pointer copy (168; the
// lane spills into the wave-18 `mov esi,[eax+4] ; add eax,4 ; dec esi` release), a Release() member + hits local (168).
#include "fable_compiler.h"
class CTCBase;

enum ETCInterfaceType { };                                   // CTCBase interface type (values unused here)
#include "engine/CVectorMap.h"
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;

// Naming (wfr3 C27): the sub-def call is the member template's header body (engine/CDefClassBase_GetSubDef.h, out of line under
//   FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_NOINLINE as the landed 0x00973DC0) on the
//   PDB def class engine/CJackOfBladesBattleDef.h: ??$GetSubDef@VCJackOfBladesBattleDef@@@CDefClassBase@@QBE_NPAV?$CDefPointer@$$CBVCJackOfBladesBattleDef@@@@@Z,
//   the target 0x008C33E0's own self (was the stand-in ?GetSubDef@CDefClassBase@@QAE_NPAPAVCAICreatureWillPowerIndicatorDef@@@Z over a
//   same-TU stand-in body and a row-local CAICreatureWillPowerIndicatorDef; the manifest's instantiation name was a byte twin). The def
//   read at +0x40 is CJackOfBladesBattleDef::NumGetHitsBeforeRush (Ego_r.pdb +0x44 less the 4-byte smaller retail base). The pointer
//   local is the CDefPointer's single Object word, passed by a cast (the landed 0x0096F730 idiom), released by hand as before.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CJACKOFBLADESBATTLEDEF_TYPENAME_PASS26
#include "engine/CDefClassBase.h"
#include "engine/CDefPointer.h"
#include "engine/CJackOfBladesBattleDef.h"
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_NOINLINE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#include "engine/CDefClassBase_GetSubDef.h"

class CThing { public:
    unsigned char _pad0[0x20];
    unsigned long m_presentBits[9];             // +0x20 std::bitset of interface types
    CInterfaceMap m_interfaces;                 // +0x44
    unsigned char _pad54[0x1c];                 // +0x4c..+0x6f
    CDefClassBase* PDef;                        // +0x70
    template<class T> FABLE_FORCEINLINE bool GetInterface(T** ppOut, long interfaceType)
    {
        if (m_presentBits[interfaceType >> 5] & (1UL << (interfaceType & 31))) {
            long type = interfaceType;
            CInterfaceMap* map = &m_interfaces;
            CInterfaceMap::value_type* it = map->LowerBound((const ETCInterfaceType&)type);
            if (it == map->end() || interfaceType < it->first)
                it = map->end();
            *ppOut = (T*)it->second;
            return true;
        }
        return false;
    }
};

class CTCBoss { public:                                // interface type 0xad
    unsigned char _pad[0x10];
    long m_hitCount;                            // +0x10 (cleared by JackOfBladesBase::Initialise)
};

class CAIBrain { public:
    unsigned char _pad[0x18];
    CThing* PCreature;                          // +0x18
};

class CAIStateGroupBase { public:
    virtual ~CAIStateGroupBase();
    CAIBrain* PBrain;                           // +0x04
    unsigned char _pad[0x0c];                   // +0x08..+0x13
};

struct CAIStateGroup_JackOfBladesStage1 : CAIStateGroupBase {
    protected:
    bool HasHitsCausedRush();
    public:
};

bool CAIStateGroup_JackOfBladesStage1::HasHitsCausedRush()
{
    CThing* creature = PBrain->PCreature;
    CTCBoss* boss;
    creature->GetInterface(&boss, 0xad);
    const CJackOfBladesBattleDef* subDef = 0;
    creature->PDef->GetSubDef((CDefPointer<const CJackOfBladesBattleDef>*)&subDef);
    const CJackOfBladesBattleDef* def = subDef;
    if (def->NumGetHitsBeforeRush == 0) {
        if (--def->IVRefCount == 0)
            def->Delete();
        return false;
    }
    bool rushed = boss->m_hitCount == def->NumGetHitsBeforeRush;
    if (--def->IVRefCount == 0)
        def->Delete();
    return rushed;
}