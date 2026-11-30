// CThingFilter_IsAwareOfThing::operator()(const CThing& thing) const -- true when the thing has a perception component (kind 0x34) that is perceiving PThingToBeAwareOf with a non-zero awareness value
// Leaf: ??RCThingFilter_IsAwareOfThing@@QBE_NABVCThing@@@Z
// NF535 (2026-11-30; NF533-2, R489-3): the parameter retyped `T*` -> `const T&` (operator() const) inside the row-local
//   filter model (the filter class has no engine header; DEBT); the self is now its Ego_r.pdb + FableWin.pdb spelling. The row-local inline CThing::GetTC(long) made const (qualifier only, inline).
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: map pointer made const (the row grades the const LowerBound).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006A8630, length 109 bytes.
// Callees: CVectorMap<ETCInterfaceType,CTCBase*>::LowerBound @ 0x004365B0 (inlined GetTC of kind 0x34 = bit 20 of CThing+0x24),
// the CTCPerceiveThing perceived-thing getter @ 0x007446A0 (`add ecx,0Ch ; jmp CBaseIntelligentPointer::GetPItem`).
// Globals: float 0.0f @ 0x0122DEDC.
// Layout: PDB CThingFilter_IsAwareOfThing { CThing* PThingToBeAwareOf; }; retail CThing component bits at +0x20, the
// {kind, component} vector map at +0x44; the perception component's awareness float at +0x18 (local model).
// Shape: HasTC + GetTC (component a named local: `mov esi,[eax+4]`, the lookup key homed in the dead thing slot);
// the `&&` return materialises an int, the absent component returns the byte `xor al,al`; `!= 0.0f` gives
// `fucompp ; test ah,44h ; jnp`.
class CTCBase;
enum ETCInterfaceType { };                                   // CTCBase interface type (values unused here)
#include "engine/CVectorMap.h"
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;
class CThing {
public:
    unsigned char _pad00[0x20];
    unsigned long m_presentBits[9];             // +0x20
    CInterfaceMap m_interfaces;                 // +0x44
    bool HasTC(long interfaceType) const
    {
        if (m_presentBits[interfaceType >> 5] & (1UL << (interfaceType & 31)))
            return true;
        return false;
    }
    CTCBase* GetTC(long interfaceType) const
    {
        ETCInterfaceType type = (ETCInterfaceType)(interfaceType);
        const CInterfaceMap* map = &m_interfaces;
        const CInterfaceMap::value_type* it = map->LowerBound(type);
        if (it == map->end() || interfaceType < it->first)
            it = map->end();
        return it->second;
    }
};
class CTCPerceiveThing { public:
    unsigned char _pad00[0x18];
    float         m_awareness;                  // +0x18
    const CThing* GetPerceivedThing() const;          // 0x007446A0 Ego_r/FableWin ?GetPerceivedThing@CTCPerceiveThing@@QBEPBVCThing@@XZ (agentNF16)
};
class CThingFilter_IsAwareOfThing { public:
    CThing* PThingToBeAwareOf;                  // +0x00
    bool operator()(const CThing& thing) const;
};

bool CThingFilter_IsAwareOfThing::operator()(const CThing& thing) const
{
    if (thing.HasTC(0x34)) {
        CTCPerceiveThing* perceive = (CTCPerceiveThing*)thing.GetTC(0x34);
        return perceive->GetPerceivedThing() == PThingToBeAwareOf && perceive->m_awareness != 0.0f;
    }
    return false;
}