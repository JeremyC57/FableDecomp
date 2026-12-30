// public: bool __thiscall CThingCreatureBase::IsThingInFOV(CThing const &, bool) const
// Leaf: ?IsThingInFOV@CThingCreatureBase@@QBE_NABVCThing@@_N@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00665190, length 206 bytes, `ret 8`, bool in al.
// Name: as in the PDB name sets; the class is the one of the shared header.
#include "fable_compiler.h"
#include "engine/C3DVector.h"

class CTCBase;
enum ETCInterfaceType { };                                   // CTCBase interface type (values unused here)
#include "engine/CVectorMap.h"
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;

class CTCPerceiveThing { public:
    float GetSightRadius() const;               // 0x007448F0 ?GetSightRadius@CTCPerceiveThing@@QBEMXZ
    float GetFOV() const;                       // 0x007445D0 ?GetFOV@CTCPerceiveThing@@QBEMXZ
};

class CThing {
public:
    unsigned char _pad00[0x20];
    unsigned long UsingComponents[9];           // +0x20 bitset<274>
    CInterfaceMap Components;                   // +0x44
    const C3DVector& GetPos() const;       // 0x004C73D0
    template<class T> FABLE_FORCEINLINE T* GetTC(long interfaceType)
    {
        ETCInterfaceType type = (ETCInterfaceType)(interfaceType);
        const CInterfaceMap* map = &Components;
        const CInterfaceMap::value_type* it = map->LowerBound(type);
        if (it == map->end() || interfaceType < it->first)
            it = map->end();
        return (T*)it->second;
    }
};

class CThing;
class CThingCreatureBase : public CThing {
public:
    bool IsThingInViewAngle(const CThing& thing, float fieldOfView, bool flag) const;   // 0x00664E50 ?IsThingInViewAngle@CThingCreatureBase@@QBE_NABVCThing@@M_N@Z (Ego_r + FableWin; NF285, was IsThingInViewAngle_00664e50(CThing*, float, bool))
    public: bool IsThingInFOV(CThing const &, bool) const;
};

bool CThingCreatureBase::IsThingInFOV(CThing const & thing_, bool flag) const
{
    CThing* thing = (CThing*)&(thing_);
    float sightRadius = 10.0f;
    float fieldOfView = 0.5f;
    if (UsingComponents[0x34 >> 5] & (1UL << (0x34 & 31))) {
        CTCPerceiveThing* perceive = const_cast<CThingCreatureBase*>(this)->GetTC<CTCPerceiveThing>(0x34);
        sightRadius = perceive->GetSightRadius();
        fieldOfView = perceive->GetFOV();
    }
    if ((GetPos() - thing->GetPos()).GetSquaredMagnitude() <= sightRadius * sightRadius)
        return IsThingInViewAngle(*thing, fieldOfView, flag);
    return false;
}
