// CTCInventoryAbilities::CTCInventoryAbilities(CThing& thing) -- construct the abilities screen: the inventory base, the screen base at +0x130, the ability bookkeeping (20 experience slots, 20 empty ability entries), the button maps and component maps, and the two assigned-level cursors
// Leaf: ??0CTCInventoryAbilities@@QAE@AAVCThing@@@Z
// Retail 0x005F3BCF, 303 bytes, `ret 4`, size TU (/Os; the frame pointer is VC7.1's own: the fill value and the allocator temporaries
//   live in the dead `thing` argument slot, `mov [ebp+8],ebx` / `lea eax,[ebp+0Bh]`).
// Port (agent DEF37, 2026-12-07, R35-3 / R36-2 follow-up): onto engine/CTCInventoryAbilities.h (Ego_r.pdb members at retail offsets,
//   sizeof 0x1D8) with STLport's typed members; was a row-local model with the made-up member types CLongFillVector,
//   CHeroAbilityDefEntryVector and CSpellCategoryComponentMap / CAbilityComponentMap.
// Callees (selves): ??0CTCInventoryBase@NInventory@@QAE@AAVCThing@@@Z 0x005BFF07, ??0CBase@NHeroInformationScreens@@QAE@XZ 0x0066E734,
//   vector<long>(size_type, const long&, const allocator&) 0x00512630, vector<pair<long, CDefPointer<const CHeroAbilityDef> > >(size_type,
//   const value_type&, const allocator&) 0x005F9BFE, ~pair<long, CDefPointer<const CHeroAbilityDef> > 0x005F8736 (FableWin.pdb),
//   map<EUISpellCategory, CComponent*>() 0x005F9452, map<EHeroAbility, CComponent*>() 0x00579842 (x2),
//   GetNumAssignableSpecialMoveButtons() const 0x005EDCF0 (x2). Vtables 0x01256AD4 (+0) and 0x01256AC0 (+0x130).
// Shape: the initialiser list in declaration order; the CVectorMap ctors zero the vector and the dirty byte (+0xD); both level cursors
//   start at -GetNumAssignableSpecialMoveButtons() (ctor body).
// Out-of-line callees: vector<long>'s fill ctor is visible but kept out of line (FABLE_RETAIL_STLP_VECTOR_FILL_NOINLINE): with a
//   declaration only, VC7.1 keeps the escaped `0` in its own frame word [ebp-4] instead of the `thing` slot. The vector<pair> fill ctor and
//   the two map ctors are declared as explicit specializations (precedent: the script rows' `template<> std::map<..>::map();`), so their
//   COMDATs are not emitted here; ~map is declaration-only (FABLE_RETAIL_STLP_MAP_DTOR_DECL_ONLY: the members' destructors are only
//   potentially invoked). The trailing `optimize("", on)` gives the pick-any copies emitted after the leaf (vector<long>(n, v, a)
//   0x00512630, _Vector_base<long>(n, a) 0x0050FA40: speed-TU bodies) their owners' /O2 /Oy mode; the leaf compiles the same without it.
// Vftables: the class's own overrides through FABLE_RETAIL_CTCINVENTORYABILITIES_ONSERIALISE / _VSLOTS / _VSLOTS3 / _HISCREEN /
//   _CTOR_VSLOTS, the base's table through FABLE_RETAIL_CTCINVENTORYBASE_VTABLE (+ _GLOBALUPDATE, _LIFETIMES): 86 + 4 slots, each slot
//   resolving to its retail target in the PDB spelling.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_MAP_DTOR_DECL_ONLY
#define FABLE_RETAIL_STLP_VECTOR_FILL_NOINLINE
#define FABLE_RETAIL_CVECTORMAP_CTOR
#define FABLE_RETAIL_NHEROINFORMATIONSCREENS_CBASE_ORIGINAL_MEMBERS_PASS22
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_VTABLE
#define FABLE_RETAIL_CTCINVENTORYBASE_GLOBALUPDATE
#define FABLE_RETAIL_CTCINVENTORYBASE_LIFETIMES
#define FABLE_RETAIL_CTCINVENTORYABILITIES
#define FABLE_RETAIL_CTCINVENTORYABILITIES_MAGIC
#define FABLE_RETAIL_CTCINVENTORYABILITIES_LIFETIMES_PASS23
#define FABLE_RETAIL_CTCINVENTORYABILITIES_BUTTONS
#define FABLE_RETAIL_CTCINVENTORYABILITIES_ONSERIALISE
#define FABLE_RETAIL_CTCINVENTORYABILITIES_VSLOTS
#define FABLE_RETAIL_CTCINVENTORYABILITIES_VSLOTS3
#define FABLE_RETAIL_CTCINVENTORYABILITIES_HISCREEN
#define FABLE_RETAIL_CTCINVENTORYABILITIES_CTOR_VSLOTS
#include "rebuild_abi.h"
#include "engine/CDefPointer.h"
#include "stlport/fable_map.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CTCInventoryAbilities.h"

typedef std::pair<long, CDefPointer<const CHeroAbilityDef> > THeroAbilityEntry;
template<> std::vector<THeroAbilityEntry>::vector(size_type n, const THeroAbilityEntry& value, const std::allocator<THeroAbilityEntry>& a);   // 0x005F9BFE
template<> std::map<CTCInventoryAbilities::EUISpellCategory, NUISystem::CComponent*>::map();   // 0x005F9452
template<> std::map<EHeroAbility, NUISystem::CComponent*>::map();                              // 0x00579842

#pragma optimize("s", on)
CTCInventoryAbilities::CTCInventoryAbilities(CThing& thing)
    : NInventory::CTCInventoryBase(thing),
      SpellToAssign((EHeroAbility)0), SpellSlotToSwap(0), PComponentSlotToSwap(0),
      WaitingToGiveTutorial(false), Initialised(false), CurrentSpecialAbilityUsedFromQuickAccess(false),
      ExperienceSpentOnAbilities(20, 0),
      Abilities(20, THeroAbilityEntry(-1, CDefPointer<const CHeroAbilityDef>()))
{
    CurrentAssignedAbilityLevel = -GetNumAssignableSpecialMoveButtons();
    CurrentAssignedExpressionLevel = -GetNumAssignableSpecialMoveButtons();
}
#pragma optimize("", on)
