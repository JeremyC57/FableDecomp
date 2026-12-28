// CTCInventoryClothing::OnItemAdded(long item, bool assignQuickAccess, bool silent) -- after the base hook, when the added def is an OBJECT whose appearance-modifier sub-def is a clothing modifier (type 2), gives the owner's hero the clothing tutorial (unless silent)
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: the empty local std::bitset stand-in is the STLport bitset<274> (36 bytes) of stlport/fable_containers.h, test() declared only under FABLE_RETAIL_STLP_BITSET_TEST_DECL (retail calls 0x00410DE0); bitset pad _pad_0x21[0x23] removed.
// Naming wave 18: the interface-presence stand-in CPresenceBits is std::bitset<274> (STLport 4.6); its test is ?test@?$bitset@$0BBC@@std@@QBE_NI@Z (name-only).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005B3C95, length 229 bytes. Frame-pointer size TU: optimize("s", on).
// Callees: NInventory::CTCInventoryBase::OnItemAdded(long, bool, bool) @ 0x005BE028, CTCBase::GetDefinitionManager() const @ 0x006869D0,
// CDefinitionManager::GetDefClassTypeNameFromGlobalIndex(long) @ 0x009ACCE0 (CDefString by value), CDefString::operator==(const char*)
// @ 0x005B3440 on "OBJECT" @ 0x01235FF4, CDefinitionManager::GetDef<CThingObjectDef>(long, CDefPointer<const ..>*) const @ 0x0042B040,
// CDefClassBase::GetSubDef<CAppearanceModifierDef>(CDefPointer<const ..>*) const @ 0x0057FF92, std::bitset::test @ 0x00410DE0, CVectorMap::LowerBound
// @ 0x0040F020 (the inline GetInterface, type 0x29 = CTCHero), CTCHero::GiveTutorialForCategory(ETutorialCategory, bool) @ 0x006C9FA0
// (category 0x29), the defs' virtual slot 1 on release.
// Shape: both def handles are plain function-scope CDefPointer locals (engine/CDefPointer.h): the object def is homed in the dead
// `assignQuickAccess` slot ([ebp+0Ch]), the sub-def in [ebp-4]; their destructors are the two releases (`dec [p+4] ; jne ; call [vt+4]`).
// The CDefString temporary (one word, no destructor) lives in [ebp-8]. The interface type TCI_HERO and the tutorial category are the
// same immediate (0x29), so one register (edi) serves both. The sub-def is held in ebx across the tutorial call.
#include "fable_compiler.h"
// NF419 (2026-11-25): no `#pragma optimize("y", off)`: the leaf is byte- and relocation-identical without it (size mode keeps
//   its frame); it only framed end-of-TU template and compiler-generated copies (each copy checked in the T3 nf416 audit).
// The two def lookups are the shared templates of engine/CDefinitionManager.h in their size bodies (0x0042B040, 0x0057FF92), not stand-ins.
#define FABLE_RETAIL_CVECTORMAP_LOWERBOUND_SPEED_OWNER   // 0x0040F020 is speed code in Fable.exe
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_TRADE_COMPONENT_QUERY_PASS33
#define FABLE_RETAIL_CTHINGBASEDEF
#define FABLE_RETAIL_STLP_BITSET_TEST_DECL
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CDEFSTRING_EQUALS
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFINITIONMANAGER_CLASSTYPENAME
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFPOINTER_RELEASE_POINTEE
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_GLOBAL_BODY
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_CTHINGOBJECTDEF_SIZE_BODY           // 0x0042B040
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_CAPPEARANCEMODIFIERDEF_SIZE_BODY      // 0x0057FF92
#define FABLE_RETAIL_CAPPEARANCEMODIFIERDEF_STATGETTYPENAME
#define FABLE_RETAIL_CTCHERO_TUTORIAL
#define FABLE_RETAIL_TUTORIAL_CATEGORIES_PASS26
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CTCBase.h"
#include "engine/CThingObjectDef.h"
#include "engine/CAppearanceModifierDef.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CDefString.h"
#include "engine/ETutorialCategory.h"
#include "engine/CTCHero.h"
#ifdef _MSC_VER
#pragma optimize("s", on)   // below the includes: the headers of the speed-built functions end with optimize("", on)
#endif
enum { APPEARANCE_MODIFIER_CLOTHING = 2 };                    // CAppearanceModifierDef::AppearanceType +0x50
namespace NInventory {
class CTCInventoryBase : public CTCBase {
protected:
    virtual void OnItemAdded(long item, bool assignQuickAccess, bool silent);   // 0x005BE028 (Ego_r.pdb MAE; called qualified)
};
}
class CTCInventoryClothing : public NInventory::CTCInventoryBase {
protected:
    virtual void OnItemAdded(long item, bool assignQuickAccess, bool silent);   // Ego_r.pdb ?OnItemAdded@CTCInventoryClothing@@MAEXJ_N0@Z
};
void CTCInventoryClothing::OnItemAdded(long item, bool assignQuickAccess, bool silent)
{
    NInventory::CTCInventoryBase::OnItemAdded(item, assignQuickAccess, silent);
    CDefPointer<const CThingObjectDef> objectDef;
    CDefPointer<const CAppearanceModifierDef> modifierDef;
    if (GetDefinitionManager().GetDefClassTypeNameFromGlobalIndex(item) == "OBJECT") {
        if (GetDefinitionManager().GetDef(item, &objectDef)) {
            if (objectDef->GetSubDef(&modifierDef) && !silent && modifierDef->AppearanceType == APPEARANCE_MODIFIER_CLOTHING) {
                CTCHero* hero;
                if (ParentThing->GetTC(TCI_HERO, &hero))
                    hero->GiveTutorialForCategory(TUTORIAL_CATEGORY_ARMOUR, false);   // 41
            }
        }
    }
}
