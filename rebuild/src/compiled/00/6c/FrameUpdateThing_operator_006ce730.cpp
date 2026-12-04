#define FABLE_RETAIL_STLP_VECTOR

// FrameUpdateThing::operator()(const CThing& thing) const -- (anonymous namespace) collect a nearby thing's steering agent: its navigator's agent for a creature, the obstacle's own agent otherwise; always continue
// Leaf: ??RFrameUpdateThing@
// Grade: RELOCATION_MATCH -- each lookup is the landed out-parameter `__forceinline bool GetInterface(type, T** out)` (0x007504E0
//        shape: presence bit test inside, `*out = it->second; return true;`) written `if (GetInterface(7, &nav)) ... else
//        { if (GetInterface(0xfe, &obs)) ... }`: the component chain then starts in eax as retail (`mov eax,[eax+4] ; mov
//        ecx,[eax+0Ch] ; mov edx,[ecx+20h]`). The shared const component map and STLport vector retain all 193 bytes and the three original call targets.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006CE730, length 193 bytes (+ int3 padding), thiscall `ret 4`. Single
// caller: CThingSearchTools::ForEachInRoughArea<CThing, CThingFilter_IsNot, (anonymous namespace)::FrameUpdateThing>
// 0x006CE800 (call at 0x006CE95A, `bl = 1` when it returns true). Ego_r.pdb names both
// (`??RFrameUpdateThing@?A0xd4ba0483@@QBE_NABVCThing@@@Z`; its ctor takes `vector<const CSteeringAgent*>&`).
// The manifest label "CTCInterface_InsertPropertyToVector" is descriptive.
// Callees: CVectorMap<ETCInterfaceType, CTCBase*>::LowerBound const @ 0x004365B0 (x2), vector<const CSteeringAgent*>::
// _M_insert_overflow(pos, x, const __true_type&, 1, true) @ 0x006CD680.
// Layout: FrameUpdateThing {vector<const CSteeringAgent*>* Agents} (Ego_r.pdb, 4 bytes; a reference member);
// retail CThing interface bitset +0x20 (TC 7 = CTCCreatureNavigation: byte +0x20 bit 7, `test cl,cl ; jns`; TC 0xFE =
// CTCObstacle: dword +0x3C bit 30), interface map +0x44; CTCCreatureNavigation::PNavigator +0x0C,
// CNavigatorBase::SteeringAgent +0x20, CTCObstacle::SteeringAgent +0x0C (Ego_r.pdb).
// Shape: two `if / else if` arms each with its own GetTC lookup (key homed in the dead `thing` argument slot) and its
// own inline STLport push_back; VC7.1 cross-jumps the two push_back tails (one in-place store block, one overflow
// call). The converted `const CSteeringAgent*` temporary and the empty `__true_type` tag share that same slot.
#include "fable_compiler.h"
#include "engine/ETCInterfaceType.h"
class CTCBase;
#include "engine/CVectorMap.h"
typedef CVectorMap<ETCInterfaceType,CTCBase*,CKeyPairCompareLess<ETCInterfaceType,CTCBase*> > CThingComponentMap;
class CThing {
public:
    unsigned char _pad0[0x20];
    unsigned long m_presentBits[9];                   // +0x20 interface-present bitset
    CThingComponentMap m_interfaces;                       // +0x44
    unsigned long HasTC(long type) const { return m_presentBits[type >> 5] & (1UL << (type & 31)); }
    template <class T> FABLE_FORCEINLINE T* GetTC(long type) const
    {
        ETCInterfaceType key=(ETCInterfaceType)type;
        const CThingComponentMap* map = &m_interfaces;
        CThingComponentMap::const_iterator it=map->LowerBound(key);
        return (T*)((it == map->end() || type < it->first) ? map->end() : it)->second;
    }
    template <class T> FABLE_FORCEINLINE bool GetInterface(long type, T** out) const   // the landed 0x007504E0 shape
    {
        if (m_presentBits[type >> 5] & (1UL << (type & 31))) {
            ETCInterfaceType key=(ETCInterfaceType)type;
            const CThingComponentMap* map = &m_interfaces;
            CThingComponentMap::const_iterator it=map->LowerBound(key);
            if (it == map->end() || type < it->first)
                it = map->end();
            *out = (T*)it->second;
            return true;
        }
        return false;
    }
};

class CSteeringAgent;

class CNavigatorBase {                                // Ego_r.pdb
public:
    unsigned char   _pad00[0x20];
    CSteeringAgent* SteeringAgent;                    // +0x20
};

class CTCCreatureNavigation {                         // TC 7
public:
    unsigned char   _pad00[0x0C];
    CNavigatorBase* PNavigator;                       // +0x0C
};

class CTCObstacle {                                   // TC 0xFE
public:
    unsigned char   _pad00[0x0C];
    CSteeringAgent* SteeringAgent;                    // +0x0C
};

namespace {
struct FrameUpdateThing {
    std::vector<const CSteeringAgent*>& Agents;       // +0x00
    FrameUpdateThing(std::vector<const CSteeringAgent*>& agents) : Agents(agents) { }
    bool operator()(const CThing& thing) const;
};

bool FrameUpdateThing::operator()(const CThing& thing) const
{
    CTCCreatureNavigation* navigation;
    if (thing.GetInterface(7, &navigation))
        Agents.push_back(static_cast<const CSteeringAgent*>(navigation->PNavigator->SteeringAgent));
    else {
        CTCObstacle* obstacle;
        if (thing.GetInterface(0xfe, &obstacle))
            Agents.push_back(static_cast<const CSteeringAgent*>(obstacle->SteeringAgent));
    }
    return true;
}
}

// Keeps the anonymous-namespace member alive in the object (retail reaches it from ForEachInRoughArea).
bool (FrameUpdateThing::*g_pfnFrameUpdateThing)(const CThing&) const = &FrameUpdateThing::operator();