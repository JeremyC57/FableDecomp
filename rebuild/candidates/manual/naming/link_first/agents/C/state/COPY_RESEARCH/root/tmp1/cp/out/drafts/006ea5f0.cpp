// CCombatManager::IsTargetOverriddenByAttemptedFacingDirection(const CThingCreatureBase&, const CThing&, const C3DVector&) const -- true when the target lies outside the cone (the controlling thing's combat override angle, default 60 degrees) around the direction the creature tries to face
// Leaf: IsTargetOverriddenByAttemptedFacingDirection
// Plan phase 4 (2026-11-05), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12). Also: local GetLengthSquared respelled GetSquaredMagnitude (the header / FableWin.pdb method, same computation).
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: map pointer made const (the row grades the const LowerBound) re-padded by-value maps +8.
// Naming wave 18: the shared const float 1e-4f at 0x0129BA3C is ?DELTA_NOTIONAL_ZERO@@3MB (raw Ego_r public + typed data record; was EPSILON).
// Retail: Fable.exe (TLC, VC7.1) @ 0x006EA5F0, 383 bytes (384 with padding). `ret 0Ch`.
// Callees: CThing::GetPos 0x004C73D0 (twice), C3DVector::AccurateNormalise @ 0x00A14440 (catalogued GetScaled),
//          CVectorMap::LowerBound 0x004365B0 (inlined GetInterface, type 0x46 = CTCCarrying, bit 6 of the bitset byte
//          +0x28), CTCCarrying::GetThingInPrimarySlot 0x006A1440, CDefClassBase::GetSubDef<CWeaponDef> 0x0042B1A6 (engine/
//          CDefinitionManager.h), the defs' virtual slot 1 on release; the fcos intrinsic. Globals: 1e-4f 0x0129BA3C,
//          1/360 0x01238E00, the double 2pi 0x0124F2B8.
//
// Shape: the target position is a named copy; the direction is built in memory (Normalise is out of line) and only
// normalised when longer than the epsilon. The thing whose definition decides is the creature, or the live thing in
// its primary carry slot; its PBaseDef is copied into a counted holder (add-ref) for GetSubDef and released; the
// sub-def pointer and the 60-degree angle sit in the dead argument slots (the angle is a variable overwritten by
// `if (found)`, which keeps its 60.0f in memory: a ternary on the literal reads the float pool), the sub-def is read
// once and released on both exits; the dot is compared with the double cos (a (float) cast adds an fxch pair).
// Layout: CThing interface bitset +0x20 and map +0x44 (landed GetInterface model), dead bit +0x91, PBaseDef +0x70
// (landed 0x006E3780); CWeaponDef MeleeTargetingArc +0xcc.
#include "fable_compiler.h"
#include <math.h>
#pragma intrinsic(cos)
extern const float DELTA_NOTIONAL_ZERO; // 0x0129BA3C (1e-4f)

#include "engine/C3DVector.h"
inline float Dot(const C3DVector& a, const C3DVector& b) { return a.X * b.X + a.Y * b.Y + a.Z * b.Z; }

#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFPOINTER_RELEASE_SELFDELETING_POINTEE
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_DELETES
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_GLOBAL_BODY
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY   // 0x00485033, 0x0048550C
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_CWEAPONDEF_SIZE_BODY   // the copy of GetSubDef<CWeaponDef> is its home 0x0042B1A6
#include "fable_string.h"
#include "engine/CDefClassBase.h"
#include "engine/CDefPointer.h"
#include "engine/CWeaponDef.h"
#include "engine/CThingBaseDef.h"
#include "engine/CGameDefinitionManager.h"

class CTCBase;
class CThing;
enum ETCInterfaceType { };                                   // CTCBase interface type (values unused here)
#include "engine/CVectorMap.h"
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;
class CTCCarrying { public:                        // interface type 0x46
public:
    CThing* GetThingInPrimarySlot() const;   // 0x006A1440
};
class CThing { public:
    unsigned char _pad0[0x20];
    unsigned long m_presentBits[9];         // +0x20 std::bitset of interface types
    CInterfaceMap m_interfaces;             // +0x44
    unsigned char _pad54[0x1c];
    CDefPointer<const CThingBaseDef> PBaseDef;   // +0x70
    unsigned char _pad74[0x1d];
    unsigned char m_flags91;                // +0x91 bit 0: dead
    const C3DVector& GetPos() const;   // 0x004C73D0
    template<class T> FABLE_FORCEINLINE bool GetInterface(T** ppOut, long interfaceType) const
    {
        if (m_presentBits[interfaceType >> 5] & (1UL << (interfaceType & 31))) {
            ETCInterfaceType type = (ETCInterfaceType)(interfaceType);
            const CInterfaceMap* map = (const CInterfaceMap*)&m_interfaces;
            const CInterfaceMap::value_type* it = map->LowerBound(type);
            if (it == map->end() || interfaceType < it->first)
                it = map->end();
            *ppOut = (T*)it->second;
            return true;
        }
        return false;
    }
};
class CThingCreatureBase : public CThing { public: };

class CCombatManager { public:
    bool IsTargetOverriddenByAttemptedFacingDirection(const CThingCreatureBase& creature, const CThing& target,
                                                      const C3DVector& facing) const;
};

bool CCombatManager::IsTargetOverriddenByAttemptedFacingDirection(const CThingCreatureBase& creature, const CThing& target,
                                                                  const C3DVector& facing) const
{
    C3DVector targetPosition = target.GetPos();
    C3DVector direction = targetPosition - creature.GetPos();
    if (direction.GetSquaredMagnitude() > DELTA_NOTIONAL_ZERO * DELTA_NOTIONAL_ZERO) {
        direction.AccurateNormalise();
        const CThing* controller = &creature;
        CTCCarrying* carrying;
        if (creature.GetInterface(&carrying, 0x46)) {
            CThing* carried = carrying->GetThingInPrimarySlot();
            if (carried && !(carried->m_flags91 & 1))
                controller = carried;
        }
        float angle = 60.0f;
        CDefPointer<const CWeaponDef> overrideDef;
        bool found;
        {
            CDefPointer<const CThingBaseDef> def = controller->PBaseDef;
            found = def->GetSubDef(&overrideDef);
        }
        if (found)
            angle = overrideDef->MeleeTargetingArc;
        if (Dot(direction, facing) < cos(angle * (1.0f / 360.0f) * 6.2831854820251465))
            return true;
    }
    return false;
}