// CTCInventoryAbilities::ResetAssignedAbilitiesPC() -- copies the assigned abilities into the save slots and the received order, steps the HUD row back one page and re-cycles the assignment
// Leaf: ?ResetAssignedAbilitiesPC@CTCInventoryAbilities@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005F6A6F, 216 bytes; frame-pointer size TU (`optimize("s", on)`).
// Callees: CTCInventoryAbilities::GetMiscThingsDef() const @ 0x005EE3B3 (CDefPointer by hidden pointer; manifest label
//          "CCreatureAction_CastStrengthMultiStrikeProper" is propagated), vector<EHeroAbility>::erase(first, last)
//          @ 0x005F8F89 and ::push_back(const EHeroAbility&) @ 0x005F9BCD (manifest labels generic), CTCInventoryAbilities::
//          GetNumAssignableSpecialMoveButtons() const @ 0x005EDCF0 (twice), CycleAssignedAbilities(bool) @ 0x005F64DD
//          (Ego_r.pdb ?CycleAssignedAbilities@CTCInventoryAbilities@@QAEX_N@Z).
// Shape: the misc-things def is a named local held to the end (released with a null test, `dec [ecx+4] ; jne`), returned
// by GetMiscThingsDef, whose real body (0x005EE3B3) is visible as an inline member (retail saw it keep no reference to the
// hidden result slot; with the callee extern the release is the long `add eax,4 ; dec [eax] ; cmp [eax],0` form);
// ReceivedAbilityOrder is cleared through the inline clear() = erase(begin, end); the copy loop runs while the index
// is inside BOTH vectors (rotated: the first size tested on entry and at the bottom), elements reached with the
// STLport `*(begin() + i)` form; the row level is the Dinkumware `Max(level - perRow, -perRow)` over two frame
// temporaries (the right argument evaluated first).
// Layout: the shared engine/CTCInventoryAbilities.h: CurrentAssignedAbilityLevel +0x144, ReceivedAbilityOrder +0x154, AssignedAbilities +0x17C,
// AssignedAbilitiesSave +0x188.
// NF48 (round 7): the ability lists are STLport 4.6.2 std::vector<EHeroAbility> (Ego_r.pdb CTCInventoryAbilities::ReceivedAbilityOrder /
// AssignedAbilities / AssignedAbilitiesSave) from the shared stlport/fable_containers.h, as is std::max (a local CAbilityVector stand-in
// and a local namespace-std max before): clear() is the header's inline erase(begin(), end()) over the out-of-line
// vector<EHeroAbility>::erase(iterator, iterator) 0x005F8F89 (FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE); push_back is the
// out-of-line 0x005F9BCD (FABLE_RETAIL_STLP_VECTOR_PUSHBACK_OUTOFLINE).
#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR_PUSHBACK_OUTOFLINE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_GLOBAL_BODY
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYABILITIES
#define FABLE_RETAIL_CTCINVENTORYABILITIES_EXPRESSIONS
#define FABLE_RETAIL_CTCINVENTORYABILITIES_ASSIGN
#define FABLE_RETAIL_CTCINVENTORYABILITIES_BUTTONS
#define FABLE_RETAIL_CTCINVENTORYABILITIES_RESETASSIGNEDPC
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CDefPointer.h"
#include "engine/CDefClassBase.h"
#include "engine/CDefinitionManager.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CTCInventoryAbilities.h"

#ifdef _MSC_VER
#pragma optimize("s", on)
#endif

template <class T> inline const T& Max(const T& left, const T& right)
{
    return left < right ? right : left;
}

inline const CDefPointer<const NUISystem::CUIMiscThingsDef> CTCInventoryAbilities::GetMiscThingsDef() const   // 0x005EE3B3
{
    long index = CGameDefinitionManager::Get().GetGlobalIndexFromClassIndex("UI_MISC_THINGS_DEF", 1);
    CDefPointer<const NUISystem::CUIMiscThingsDef> def;
    CGameDefinitionManager::Get().GetDef(index, &def);
    return def;
}

void CTCInventoryAbilities::ResetAssignedAbilitiesPC()
{
    CDefPointer<const NUISystem::CUIMiscThingsDef> miscThings = GetMiscThingsDef();
    ReceivedAbilityOrder.clear();
    for (unsigned long i = 0; i < AssignedAbilities.size() && i < AssignedAbilitiesSave.size(); ++i) {
        AssignedAbilitiesSave[i] = AssignedAbilities[i];
        ReceivedAbilityOrder.push_back(AssignedAbilities[i]);
    }
    CurrentAssignedAbilityLevel = Max(CurrentAssignedAbilityLevel - GetNumAssignableSpecialMoveButtons(), -GetNumAssignableSpecialMoveButtons());
    CycleAssignedAbilities(true);
}