// CThingCreatureBase::UnsheatheWeapon(long weaponDefIndex, bool useActiveSlot) -- take the weapon of that def out of the carrying component (or create one at the creature's position) and put it in the carryable def's active or secondary-active carry slot
// Leaf: ?UnsheatheWeapon@CThingCreatureBase@@IAEXJ_N@Z
// NF249 (q12690): UnsheatheWeapon (0x006648D0) is protected in Ego_r.pdb / FableWin.pdb / Ego_d.pdb (?UnsheatheWeapon@CThingCreatureBase@@IAEXJ_N@Z;
//   bsim: Ego_r 0x00540710 = retail 0x006648D0); the self row and its binders 0x006649C0 / 0x00664A50 / 0x00664A10 move to IAE as one unit.
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Plan phase 2 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). By-value members re-padded to the header layout (re-padded by-value maps +8).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006648D0, length 233 bytes, `ret 8`.
// Callees: CInterfaceMap::LowerBound @ 0x0040F020 (TC 0x46 = CTCCarrying), CTCCarrying::IsCarryingThing(long) @ 0x006A10A0,
//   CTCCarrying::GetCarriedThing(long) @ 0x006A1120, CTCCarrying::RemoveThing(CThing*) @ 0x006A19B0,
//   CTCCarrying::PutThingInCarrySlot(CThing&, long, bool) @ 0x006A1F80, CThing::GetPos @ 0x004C73D0,
//   CThingObject::Create @ 0x00703210 (`__fastcall`; declared as the landed callers spell it, CreateObject),
//   CDefClassBase::GetSubDef<CCarryableDef> @ 0x005CC10E, CCharString(const char*, long) @ 0x0099EBF0 /
//   ~CCharString @ 0x0099EAE0, the def's virtual Destroy (slot 1).
// Literal: 0x0122D70E = "" (the new object's script name).
// Layout: retail CThing interface bitset +0x20 (TC 0x46 = word +0x28 bit 6), interface map +0x44, PBaseDef +0x70,
//   PlayerNumber +0x90; CCarryableDef ActiveCarrySlot +0x28, SecondaryActiveCarrySlot +0x2c.
// Shape: the carrying component comes from an inline accessor whose result is left unset when the TC is absent (the
//   absent arm reads the never-written local from its dead argument slot); the "" name is an implicit conversion
//   temporary (built before the other arguments); the def out pointer sits in the dead index slot and is released
//   without a null test.
#include "fable_compiler.h"
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCARRYABLEDEF
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_NOINLINE   // the template body kept out of line (0x005CC10E), visible to the TU
#include "fable_string.h"
#include "engine/C3DVector.h"
class CTCBase;
enum ETCInterfaceType { };                                   // CTCBase interface type (values unused here)
#include "engine/CVectorMap.h"
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;

#include "engine/CDefPointer.h"
#include "engine/CCarryableDef.h"
#define FABLE_RETAIL_CCARRYABLEDEF_OWNER_PASS33   // PLAN3 N2 size-mode opt-in: the GetSubDef<CCarryableDef> pick-any copy takes the home 0x005CC10E's size-mode body (162 B; was the /O2 182 B body)
#include "engine/CDefClassBase_GetSubDef.h"

class CThing;
class CThingObject;
class CTCCarrying { public:
    bool IsCarryingThing(long defIndex) const;                   // 0x006A10A0 (Ego_r.pdb + FableWin.pdb: const)
    CThing* GetCarriedThing(long defIndex) const;   // 0x006A1120 (Ego_r/FableWin ?GetCarriedThing@CTCCarrying@@QBEPAVCThing@@J@Z)
    void RemoveThing(CThing& thing);                             // 0x006A19B0   // agentNF19: ?RemoveThing@CTCCarrying@@QAEXAAVCThing@@@Z (Ego_r/FableWin: by reference)
    void PutThingInCarrySlot(CThing& thing, long slot, bool flag);   // 0x006A1F80 (Ego_r/FableWin ?PutThingInCarrySlot@CTCCarrying@@QAEXAAVCThing@@J_N@Z)
};

class CThing {
public:
    unsigned char _pad00[0x20];
    unsigned long UsingComponents[9];           // +0x20 bitset<274>
    CInterfaceMap Components;                   // +0x44
    unsigned char _pad54[0x1c];
    CDefClassBase* PBaseDef;                    // +0x70 CDefPointer<CThingBaseDef const>::Object
    unsigned char _pad74[0x90 - 0x74];
    signed char PlayerNumber;                   // +0x90
    const C3DVector& GetPos() const;       // 0x004C73D0
    FABLE_FORCEINLINE CTCCarrying* GetCarrying()
    {
        CTCCarrying* carrying;
        if (UsingComponents[0x46 >> 5] & (1UL << (0x46 & 31))) {
            ETCInterfaceType type = (ETCInterfaceType)(0x46);
            CInterfaceMap* map = &Components;
            CInterfaceMap::value_type* it = map->LowerBound(type);
            if (it == map->end() || 0x46 < it->first)
                it = map->end();
            carrying = (CTCCarrying*)it->second;
        }
        return carrying;
    }
};

class CRightHandedSet;
class CThingObject { public:
    static CThingObject* __fastcall Create(long a0, C3DVector const&a1, long a2, CRightHandedSet const*a3, unsigned long a4, CCharString const&a5);   // 0x00703210 (Ego_r.pdb ?Create@CThingObject@@SIPAV1@JABVC3DVector@@JPBVCRightHandedSet@@KABVCCharString@@@Z)
};

class CThingCreatureBase : public CThing {
protected:
    void UnsheatheWeapon(long weaponDefIndex, bool useActiveSlot);   // protected (three PDBs)
};

void CThingCreatureBase::UnsheatheWeapon(long weaponDefIndex, bool useActiveSlot)
{
    if (weaponDefIndex <= 0)
        return;
    CTCCarrying* carrying = GetCarrying();
    CThing* weapon;
    if (carrying->IsCarryingThing(weaponDefIndex)) {
        weapon = carrying->GetCarriedThing(weaponDefIndex);
        carrying->RemoveThing(*weapon);
    } else {
        weapon = (CThing*)CThingObject::Create(weaponDefIndex, *(const_cast<C3DVector*>(&GetPos())), PlayerNumber, 0, 0, "");
    }
    CDefPointer<const CCarryableDef> def;
    weapon->PBaseDef->GetSubDef(&def);
    carrying->PutThingInCarrySlot(*weapon, useActiveSlot ? def->ActiveCarrySlot : def->SecondaryActiveCarrySlot, true);
}