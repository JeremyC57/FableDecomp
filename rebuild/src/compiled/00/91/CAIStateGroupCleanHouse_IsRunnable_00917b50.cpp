// Leaf: ?IsRunnable@CAIStateGroup_CleanHouse@@MAE_NXZ
// Binder respell (agent BEH12, run rsA; R522-7 rename: access only): the row-local model's CAIStateGroup_Clean::IsRunnable 0x00917A10 is protected
//   (Ego_r + FableWin ?IsRunnable@CAIStateGroup_Clean@@MAE_NXZ, the respelled self of 0x00917A10 in this run), so this row's base call binds MAE; nothing else changed.
// CAIStateGroup_CleanHouse::IsRunnable() -- defer to the idle scheduler, then the generic clean test
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end().
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00917B50, length 89 bytes (+ int3 padding).
// Callees: CVectorMap<ETCInterfaceType, CTCBase*>::LowerBound @ 0x0040F020 (creature interface
// map at +0x44), CTCIdleScheduler::IsPreferredIdle(CAIStateGroupBase*) @ 0x00801BE0,
// CAIStateGroup_Clean::IsRunnable @ 0x00917A10 (the base test).
// The creature comes from PBrain (+0x4) -> Creature (+0x18). The interface lookup for type 0xd3
// (CTCIdleScheduler) is the __forceinline `GetInterface(type, &out)` helper: presence bitset at
// +0x20 tested as a branch (`test dword ptr [eax+38h],80000h`), then the sorted map's lower bound
// with the key copied to a frame slot (`push ecx`) and compared as an immediate. If a scheduler
// exists and does not prefer this idle, the group is not runnable; otherwise the base decides.
#include "fable_compiler.h"
class CAIStateGroupBase;

class CTCIdleScheduler { public:
    bool IsPreferredIdle(CAIStateGroupBase* group);     // 0x00801BE0
};

class CTCBase;
enum ETCInterfaceType { };                                   // CTCBase interface type (values unused here)
#include "engine/CVectorMap.h"
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;

class CThingAICreature { public:
    unsigned char _pad0[0x20];
    unsigned long m_presentBits[9];         // +0x20 std::bitset of interface types
    CInterfaceMap m_interfaces;             // +0x44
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

class CAIBrain { public:
    unsigned char _pad[0x18];
    CThingAICreature* Creature;             // +0x18
};

class CAIStateGroupBase { public:
    virtual ~CAIStateGroupBase();
    CAIBrain* PBrain;                       // +0x04
    unsigned char _pad[0xc];                // +0x08..+0x13
};

struct CAIStateGroup_Clean : CAIStateGroupBase {
protected:
    virtual bool IsRunnable();              // 0x00917A10
public:
};

struct CAIStateGroup_CleanHouse : CAIStateGroup_Clean {
    protected:
    virtual bool IsRunnable();
    public:
};

bool CAIStateGroup_CleanHouse::IsRunnable()
{
    CTCIdleScheduler* scheduler;
    if (PBrain->Creature->GetInterface(0xd3, &scheduler)) {
        if (!scheduler->IsPreferredIdle(this))
            return false;
    }
    return CAIStateGroup_Clean::IsRunnable();
}