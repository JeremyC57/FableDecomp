// CAIStateGroup_WanderAroundShops::InitStateGroup(CAIBrain&, CThingAICreature&) -- reset the buy timer and register with the idle scheduler
// Leaf: ?InitStateGroup@CAIStateGroup_WanderAroundShops@@UAEXABVCWorld@@AAVCThingAICreature@@@Z
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end().
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00946E10, length 82 bytes (+ int3 padding).
// Callees: CVectorMap<ETCInterfaceType, CTCBase*>::LowerBound @ 0x0040F020 (on the creature
// argument's interface map at +0x44, key by address), CTCIdleScheduler::RegisterIdleStateGroup
// (CAIStateGroupBase*, EIdleStateGroup 10) @ 0x00801920.
// Shape: NextFrameBuy (+0x24, engine header CAIStateGroup_WanderAroundShops.h) is zeroed, then the
// creature's inlined `GetInterface(0xd3, &scheduler)` (presence bitset at +0x20 tested as a branch:
// dword word 6 bit 19 -> `test dword ptr [eax+38h],80000h`; the key in a named local; end-or-larger
// -> the end entry; out-pointer form) and, when present, the registration. The landed CleanHouse
// InitStateGroup @ 0x00917AF0 shape with idle type 10.
// Naming (NF491 sr491): self ?InitStateGroup@CAIStateGroup_WanderAroundShops@@UAEXAAVCAIBrain@@AAVCThingAICreature@@@Z -> ?InitStateGroup@CAIStateGroup_WanderAroundShops@@UAEXABVCWorld@@AAVCThingAICreature@@@Z (cls p0; SELF_EDIT_CLASSES signature_unique: the one PDB overload)
// wfr3 C22 (u8, the second emitter of the long-form stand-in): the row-local CTCIdleScheduler (RegisterIdleStateGroup(CAIStateGroupBase*, long))
//   is engine/CTCIdleScheduler.h, whose ?RegisterIdleStateGroup@CTCIdleScheduler@@QAEXPAVCAIStateGroupBase@@W4EIdleStateGroup@@@Z (Ego_r /
//   FableWin; retail 0x00801920, the target's own landed self) takes the MS forward enum EIdleStateGroup (no engine header defines its
//   enumerators: the value 10 is cast, as the landed witness 0x00914BC0 does); engine/ETCInterfaceType.h (included by the header) replaces
//   the row-local empty enum. Same recipe as 0x00917AF0.
#include "fable_compiler.h"
#define FABLE_RETAIL_CTCBASE
class CAIBrain;
#include "engine/CTCIdleScheduler.h"
#include "engine/CVectorMap.h"
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;

class CThingAICreature { public:
    unsigned char _pad0[0x20];
    unsigned long m_presentBits[9];             // +0x20 std::bitset of interface types
    CInterfaceMap m_interfaces;                 // +0x44
    FABLE_FORCEINLINE bool GetInterface(long type, CTCIdleScheduler** out)
    {
        if (m_presentBits[type / 32] & (1 << (type % 32))) {
            ETCInterfaceType key = (ETCInterfaceType)(type);
            CInterfaceMap* map = &m_interfaces;
            CInterfaceMap::value_type* it = map->LowerBound(key);
            if (it == map->end() || type < it->first)
                it = map->end();
            *out = ((CTCIdleScheduler*)it->second);
            return true;
        }
        return false;
    }
};

class CAIStateGroupBase { public:
    virtual ~CAIStateGroupBase();
    unsigned char _pad[0x10];                   // PBrain, ScriptAIPriority, Name, flags (+0x4..+0x13)
};

class CWorld;   // R489-3 class pilot: the PDB class by forward declaration only
struct CAIStateGroup_WanderAroundShops : CAIStateGroupBase {
    unsigned char Shop[8];                      // +0x14 CIntelligentPointer<CThing>
    unsigned char PrettyThing[8];               // +0x1c CIntelligentPointer<CThing>
    long NextFrameBuy;                          // +0x24
    virtual void InitStateGroup(const CWorld& brain, CThingAICreature& creature);
};

void CAIStateGroup_WanderAroundShops::InitStateGroup(const CWorld& brain, CThingAICreature& creature)
{
    NextFrameBuy = 0;
    CTCIdleScheduler* scheduler;
    if (creature.GetInterface(0xd3, &scheduler))
        scheduler->RegisterIdleStateGroup(this, (EIdleStateGroup)10);
}