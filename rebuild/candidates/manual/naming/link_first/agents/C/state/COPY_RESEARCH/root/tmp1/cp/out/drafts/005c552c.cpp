// CTCInventoryWeapons::RemoveWeaponsFromSheathes() -- take the wielded weapons out of their sheathes: for the active melee and ranged weapon that the carrier does not hold in a primary slot, find the weapon def's sheathe object (carried in the slot SheatheObject names, or the weapon itself when it is 0), restore its full scale, drop it from the carrier and end its show (or kill it when it is not showable)
// Leaf: ?RemoveWeaponsFromSheathes@CTCInventoryWeapons@@QAEXXZ
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) @ 0x005C552C, 546 bytes, plain `ret`. Frame-pointer size TU: optimize("s", on).
// NF419 (2026-11-25): no `#pragma optimize("y", off)`: the leaf is byte- and relocation-identical without it (size mode keeps
//   its frame); it only framed end-of-TU template and compiler-generated copies (each copy checked in the T3 nf416 audit).
// GetTC tests UsingComponents itself (bitset test 0x00410DE0, /O2 /Oy body): no copy of HasTC 0x004118C0 in this unit.
#define FABLE_RETAIL_TRADE_COMPONENT_QUERY_PASS33
#define FABLE_RETAIL_CTHING_COMPONENT_QUERY_PASS27
#define FABLE_RETAIL_STLP_BITSET_TEST_SPEED_BODY
#define FABLE_RETAIL_CVECTORMAP_LOWERBOUND_SPEED_OWNER               // LowerBound 0x0040F020 is the /O2 /Oy body
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCINVENTORYITEM
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_DEREFERENCE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_GET_ORIGINAL_CHAIN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_CVECTORMAP_FORCEINLINE_FIND
#include "fable_compiler.h"
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/CVectorMap.h"
// vector<CThing*>: _M_insert_overflow 0x00436AC0 and push_back 0x00436C80 are /O2 /Oy bodies, the text of stlport/fable_containers.h.
class CThing;
namespace std {
template<> inline void vector<CThing*>::_M_insert_overflow(iterator position, CThing* const& x, const __true_type&, size_type fillLength, bool atEnd)
{
    const size_type oldSize = size();
    const size_type len = oldSize + (max)(oldSize, fillLength);
    CThing** newStart = this->_M_end_of_storage.allocate(len);
    CThing** newFinish = (CThing**)__copy_trivial(this->_M_start, position, newStart);
    newFinish = fill_n(newFinish, fillLength, x);
    if (!atEnd)
        newFinish = (CThing**)__copy_trivial(position, this->_M_finish, newFinish);
    _M_clear();
    _M_set(newStart, newFinish, newStart + len);
}
template<> inline void vector<CThing*>::push_back(CThing* const& x)
{
    if (this->_M_finish != this->_M_end_of_storage._M_data) {
        _Construct(this->_M_finish, x);
        ++this->_M_finish;
    } else
        _M_insert_overflow(this->_M_finish, x, _IsPODType(), 1UL, true);
}
}
// The bodies above end with optimize("", on), the command-line mode: the size setting of this row starts here.
#ifdef _MSC_VER
#pragma optimize("s", on)
#endif
#include "engine/CTCBase.h"
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/CDefClassBase.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CArray.h"
#include "engine/CTCInventoryItem.h"
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_IS_THING_ALIVE_THING_SPEED_OWNER       // IS_THING_ALIVE<CThing*> 0x0040DCE0
#define FABLE_RETAIL_IS_THING_ALIVE_THINGPTR_SPEED_OWNER    // IS_THING_ALIVE<CIntelligentPointer<CThing> > 0x004CC340
#include "engine/ThingAlive.h"
#pragma optimize("s", on)

class CWeaponDef : public CDefClassBase { public:
    unsigned char _pad_weapon[0x38 - sizeof(CDefClassBase)];
    long SheatheObject;                                           // +0x38
    static CCharString __fastcall StatGetTypeName() { return CCharString("CWeaponDef", -1); }
};
class CEngineGraphic { public:                                   // Ego_r.pdb CEngineGraphic (14 bytes)
    unsigned long BankIndex;                                      // +0x00
    float AnimStep;                                               // +0x04
    float RenderSizeX;                                            // +0x08
    bool AdditiveAlpha;                                           // +0x0C
    unsigned char Type;                                           // +0x0D
};
namespace NGraphicAppearance {
class CTCGraphicAppearance { public:                              // retail offsets (STLport lists 4 bytes: Ego_r -0x18 from Scale on)
    unsigned char _pad00[0x44];
    CEngineGraphic MainGraphic;                                   // +0x44 (Ego_r +0x5C)
    void SetScale(float scale);                                   // 0x004BFA50 ?SetScale@CTCGraphicAppearance@NGraphicAppearance@@QAEXM@Z
};
}
class CTCCarrying : public CTCBase { public:                    // no engine header; Ego_r.pdb member spellings
    static ETCInterfaceType __fastcall StatGetInterfaceType() { return TCI_CARRYING; }   // ?StatGetInterfaceType@CTCCarrying@@SI?AW4ETCInterfaceType@@XZ
    bool IsCarryingThing(const CThing& thing) const;              // 0x006A1060
    bool IsCarriedThingInPrimarySlot(const CThing& thing) const;  // 0x006A1490
    CThing* GetCarriedThing(long slot) const;                     // 0x006A1120
    void RemoveThing(CThing& thing);                              // 0x006A19B0
};
// The TU's own out-of-line template body (COMDAT retail calls: GetSubDef<CWeaponDef> 0x0042B1A6).
#pragma auto_inline(off)
class CDefinitionManager { friend class CDefClassBase;
protected:
    CDefPointer<CDefClassBase> GetPDefFromGlobalIndex(long index);   // 0x009ADA10
};
template <class T> __declspec(noinline) bool CDefClassBase::GetSubDef(CDefPointer<const T>* out) const
{
    const CSubDefInfo* info = GetPSubDefInfo(T::StatGetTypeName());
    if (info) {
        CDefPointer<const CDefClassBase> def = PDefManager->GetPDefFromGlobalIndex(info->DefIndex);
        out->SetDynamicCast(def);
        return true;
    }
    return false;
}
#pragma auto_inline(on)

#pragma pack(push, 1)
class CTCInventoryWeapons : public CTCBase { public:
    unsigned char _pad_inv[0x134 - sizeof(CTCBase)];
    CIntelligentPointer<CThing> PActiveMeleeWeapon;               // +0x134
    long ActiveMeleeWeaponDefIndex;                               // +0x13C
    bool MeleeWeaponCarriedOnLoad;                                // +0x140
    CIntelligentPointer<CThing> PActiveRangedWeapon;              // +0x141
    void RemoveWeaponsFromSheathes();
};
#pragma pack(pop)

void CTCInventoryWeapons::RemoveWeaponsFromSheathes()
{
    CTCCarrying* carrying = 0;
    ParentThing->GetTC(&carrying);
    CArray<CThing*> weapons;
    if (IS_THING_ALIVE(PActiveMeleeWeapon))
        weapons.push_back(PActiveMeleeWeapon.Get());
    if (IS_THING_ALIVE(PActiveRangedWeapon))
        weapons.push_back(PActiveRangedWeapon.Get());
    for (CThing** it = weapons.begin(); it != weapons.end(); ++it) {
        CThing* weapon = *it;
        if (carrying->IsCarryingThing(*weapon) && carrying->IsCarriedThingInPrimarySlot(*weapon))
            continue;
        CDefPointer<const CWeaponDef> weaponDef;
        if (!weapon->GetPBaseDef().IsNull() && weapon->GetPBaseDef()->GetSubDef(&weaponDef) && weapon->HasTC(TCI_WEAPON)) {
            CThing* sheathe = 0;
            if (weaponDef->SheatheObject > 0)
                sheathe = carrying->GetCarriedThing(weaponDef->SheatheObject);
            else if (weaponDef->SheatheObject != 0)
                sheathe = weapon;
            if (IS_THING_ALIVE(sheathe)) {
                sheathe->GetTCGraphicAppearance()->SetScale(sheathe->GetTCGraphicAppearance()->MainGraphic.RenderSizeX);
                if (carrying->IsCarryingThing(*sheathe))
                    carrying->RemoveThing(*sheathe);
                CTCInventoryItem* item;
                if (sheathe->GetTC(&item))
                    item->ReturnToInventory();
                else
                    sheathe->Kill(true);
            }
        }
    }
}
