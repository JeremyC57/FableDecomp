// CTCInventoryWeapons::RemoveWeaponsFromSheathes() -- take the wielded weapons out of their sheathes: for the active melee and ranged weapon that the carrier does not hold in a primary slot, find the weapon def's sheathe object (carried in the slot SheatheObject names, or the weapon itself when it is 0), restore its full scale, drop it from the carrier and end its show (or kill it when it is not showable)
// Leaf: ?RemoveWeaponsFromSheathes@CTCInventoryWeapons@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x005C552C, 546 bytes, plain `ret`. Frame-pointer size TU: optimize("s", on).
// NF419 (2026-11-25): no `#pragma optimize("y", off)`: the leaf is byte- and relocation-identical without it (size mode keeps
//   its frame); it only framed end-of-TU template and compiler-generated copies (each copy checked in the T3 nf416 audit).
// GetTC tests UsingComponents itself (bitset test 0x00410DE0, /O2 /Oy body). HasTC(TCI_WEAPON) of the row's text is expanded
//   too; its copy of 0x004118C0, which nobody uses, is the one of HEAD.
#define FABLE_RETAIL_TRADE_COMPONENT_QUERY_PASS33
#define FABLE_RETAIL_CTHING_COMPONENT_QUERY_PASS27
#define FABLE_RETAIL_STLP_BITSET_TEST_SPEED_BODY
#define FABLE_RETAIL_CVECTORMAP_LOWERBOUND_SPEED_OWNER               // LowerBound 0x0040F020 is the /O2 /Oy body
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYWEAPONS_METHODS
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_MOVEMENT
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_SETMAINGRAPHIC
#define FABLE_RETAIL_CTCCARRYING_REMOVETHING
#define FABLE_RETAIL_CTCCARRYING_REMOVEALLPRIMARY
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_CWEAPONDEF_SIZE_BODY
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
#include "engine/CWeaponDef.h"
#include "engine/NGraphicAppearance_CTCGraphicAppearance.h"
#include "engine/CTCCarrying.h"
#include "engine/CTCInventoryWeapons.h"
#include "engine/CDefClassBase_GetSubDef.h"
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_IS_THING_ALIVE_THING_SPEED_OWNER       // IS_THING_ALIVE<CThing*> 0x0040DCE0
#define FABLE_RETAIL_IS_THING_ALIVE_THINGPTR_SPEED_OWNER    // IS_THING_ALIVE<CIntelligentPointer<CThing> > 0x004CC340
#include "engine/ThingAlive.h"
#pragma optimize("s", on)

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
                sheathe->GetTCGraphicAppearance()->SetScale(sheathe->GetTCGraphicAppearance()->GetMainGraphic().RenderSizeX);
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
