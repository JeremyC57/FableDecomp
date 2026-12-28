// CTCInventoryAbilities::ResetAssignedAbilities() -- rebuilds the received-ability order from the assigned abilities (saving them), swaps each palette row's slot-1 entry with its neighbour, steps the assigned-level cursor back one row and re-cycles the palette
// Retail 0x005F694D, 290 bytes. Frame-pointer size TU: optimize("s", on).
// Callees: GetMiscThingsDef() 0x005EE3B3 (CDefPointer by value), vector<EHeroAbility>::erase(first, last) 0x005F8F89
// (manifest "CRGBColour_CopyAssign"), vector<EHeroAbility>::push_back(const value_type&) 0x005F9BCD (manifest
// "Vector_PushElement_OrReallocate"), GetNumAssignableSpecialMoveButtons() const 0x005EDCF0 (x2), CycleAssignedAbilities(bool)
// 0x005F64DD, the def's slot 1 on release.
// Shape: ReceivedAbilityOrder is cleared through an inline `clear() { erase(begin(), end()); }`; the copy loop runs while
// both AssignedAbilities and AssignedAbilitiesSave have an element (`i < a.size() && i < b.size()`, rotated); the
// swap is an inline std::swap of two vector elements; the level cursor is
// `std::max(level - perRow, -perRow)` (right argument first: the negated row width is the [ebp-8] temporary).
// GetMiscThingsDef (0x005EE3B3, same TU, CDefPointer by hidden pointer) stands below with its real body: declared only, the
// final release would load the def through eax.
// Layout (retail; Ego_r.pdb names): CurrentAssignedAbilityLevel +0x144, ReceivedAbilityOrder +0x154,
// AssignedAbilities +0x17C, AssignedAbilitiesSave +0x188; CUIMiscThingsDef::TotalSpellsInContainer +0x14C.
#include "fable_compiler.h"
// NF48 (round 7): the ability lists are STLport 4.6.2 std::vector<EHeroAbility> (Ego_r.pdb CTCInventoryAbilities::ReceivedAbilityOrder /
// AssignedAbilities / AssignedAbilitiesSave) from the shared stlport/fable_containers.h, as is std::max (a local CAbilityVector stand-in
// and a local namespace-std max before): clear() is the header's inline erase(begin(), end()) over the out-of-line
// vector<EHeroAbility>::erase(iterator, iterator) 0x005F8F89 (FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE); push_back is the
// out-of-line 0x005F9BCD (FABLE_RETAIL_STLP_VECTOR_PUSHBACK_OUTOFLINE).
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_GLOBAL_BODY
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_CUIMISCTHINGSDEF_SIZE_BODY   // GetDef<CUIMiscThingsDef> 0x0042B312, frame-pointer size body
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFPOINTER_RELEASE_POINTEE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR_PUSHBACK_OUTOFLINE
#include "rebuild_abi.h"
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CDefPointer.h"
#include "engine/CDefClassBase.h"
#include "engine/CDefinitionManager.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/NUISystem_CUIMiscThingsDef.h"
// The bodies above have the command-line mode: the size setting of this row starts here.
#ifdef _MSC_VER
#pragma optimize("s", on)
#endif


enum EHeroAbility { ABILITY_NULL = 0, EHeroAbility_Force32 = 0x7fffffff };

class CTCInventoryAbilities { public:
    unsigned char _pad_0x000[0x144];
    long CurrentAssignedAbilityLevel;                  // +0x144
    unsigned char _pad_0x148[0x154 - 0x148];
    std::vector<EHeroAbility> ReceivedAbilityOrder;               // +0x154
    unsigned char _pad_0x160[0x17c - 0x160];
    std::vector<EHeroAbility> AssignedAbilities;                  // +0x17c
    std::vector<EHeroAbility> AssignedAbilitiesSave;              // +0x188
private:
    const CDefPointer<const NUISystem::CUIMiscThingsDef> GetMiscThingsDef() const;   // 0x005EE3B3 (Ego_r.pdb: private)
public:
    long GetNumAssignableSpecialMoveButtons() const;                // 0x005EDCF0
    void CycleAssignedAbilities(bool forward);         // 0x005F64DD
    void ResetAssignedAbilities();
};

#ifdef _MSC_VER
#pragma auto_inline(off)
#endif
// 0x005EE3B3, the body of its own row, out of line as in Fable.exe.
// Inline-budget: auto_inline(off) -- GetMiscThingsDef; Fable.exe calls 0x005EE3B3 from this function.
inline const CDefPointer<const NUISystem::CUIMiscThingsDef> CTCInventoryAbilities::GetMiscThingsDef() const
{
    long index = CGameDefinitionManager::Get().GetGlobalIndexFromClassIndex("UI_MISC_THINGS_DEF", 1);
    CDefPointer<const NUISystem::CUIMiscThingsDef> def;
    CGameDefinitionManager::Get().GetDef(index, &def);
    return def;
}
#ifdef _MSC_VER
#pragma auto_inline(on)
#endif

void CTCInventoryAbilities::ResetAssignedAbilities()
{
    CDefPointer<const NUISystem::CUIMiscThingsDef> misc = GetMiscThingsDef();
    ReceivedAbilityOrder.clear();
    for (unsigned long i = 0; i < AssignedAbilities.size() && i < AssignedAbilitiesSave.size(); ++i) {
        AssignedAbilitiesSave[i] = AssignedAbilities[i];
        ReceivedAbilityOrder.push_back(AssignedAbilities[i]);
    }
    for (unsigned long j = 0; j < ReceivedAbilityOrder.size(); ++j) {
        if (j % misc->TotalSpellsInContainer == 1 && j < ReceivedAbilityOrder.size() - 1) {
            EHeroAbility swapped = ReceivedAbilityOrder[j];
            ReceivedAbilityOrder[j] = ReceivedAbilityOrder[j + 1];
            ReceivedAbilityOrder[j + 1] = swapped;
        }
    }
    CurrentAssignedAbilityLevel = std::max(CurrentAssignedAbilityLevel - GetNumAssignableSpecialMoveButtons(), -GetNumAssignableSpecialMoveButtons());
    CycleAssignedAbilities(true);
}
