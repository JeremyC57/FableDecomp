// CTCSpecialAbilities::CTCSpecialAbilities(CThing& thing) -- construct the hero special-abilities component: no mutex/bed flags, no current ability, an empty undead-follower list, the owning creature, and an ability-availability vector resized to the 20 hero abilities (all available)
// Leaf: ??0CTCSpecialAbilities@@QAE@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0072C6E0, 161 bytes, `ret 4`.
// Label correction: catalog "CEngineSubPrimitive2DClockSprite_ctor" (the base constructor 0x00686800 carries that
//   propagated label; it is CTCBase::CTCBase(CThing&): ParentThing +4, two flag bytes, vtable 0x0125BE0C).  The only
//   caller is CTCSpecialAbilities::Alloc (`new` 0x28 bytes, 0x004D2DAA); Ego_r.pdb names
//   ??0CTCSpecialAbilities@@QAE@AAVCThing@@@Z.
// Callees: CTCBase::CTCBase(CThing&) 0x00686800, malloc 0x00BFEA0E (list sentinel, 0x1C-byte node = 8 + the 20-byte
//   CUndeadFollower), memmove 0x00BFEAE6 (inline __copy_trivial of the shrinking resize),
//   vector<bool>::_M_fill_insert(iterator, size_type, const bool&) 0x004676EF (thiscall).
// Layout (retail, 0x28 bytes): CTCBase 0x0C; AbilityMutexLock +0x0c, UsingBed +0x0d, CurrentAbility +0x10,
//   UndeadFollowers +0x14 (STLport list: one sentinel pointer), Creature +0x18, AbilityAvailability +0x1c (STLport
//   vector of one-byte bools: start/finish/end_of_storage).  vtable ??_7CTCSpecialAbilities 0x0126683C.
// Shape: STLport member constructors in declaration order (`_List_base`: proxy zeroed, node allocated, self-linked,
//   then stored), then the body `AbilityAvailability.resize(20, true)` fully inlined: `if (n < size()) erase(begin() +
//   n, end()); else insert(end(), n - size(), x);` -- erase's `__copy_trivial(last, finish, first)` keeps its
//   `last == first` test (`cmp eax,eax`), and the `true` temporary lives in the dead argument slot.  The vector
//   constructor must be STLport's `explicit vector(const allocator_type& a = allocator_type())` with the
//   `_STLP_alloc_proxy(a, 0)` end-of-storage member: the address-taken allocator temporary makes VC7.1 reload
//   start/finish from memory in resize (`mov eax,[edi+4] ; mov ecx,[edi]`); with plain zero member initialisers the
//   zeros are forwarded into registers (`mov eax,ebx ; mov ecx,ebx`, 162 v 161 bytes).
// Class: engine/CTCSpecialAbilities.h; UndeadFollowers is its STLport std::list, AbilityAvailability its std::vector<bool>; the fill-insert
//   call binds ?_M_fill_insert@?$vector@_NV?$allocator@_N@std@@@std@@QAEXPA_NIAB_N@Z (0x004676EF).
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCSPECIALABILITIES_FULL
#define FABLE_RETAIL_CTCSPECIALABILITIES_GUI_DRAW_PASS23
#define FABLE_RETAIL_CTCSPECIALABILITIES_VSLOTS
#define FABLE_RETAIL_CTCSPECIALABILITIES_VSLOTS_REST
#define FABLE_RETAIL_UNDEAD_FOLLOWER_LIMBO_PASS30
#define FABLE_RETAIL_STLP_BOOL_VECTOR_SIZE_OWNERS_PASS26   // the copies of vector<bool>::resize 0x00467686 and erase 0x004676BB that this unit writes are built for size
#include "fable_compiler.h"
#include "stlport/fable_containers.h"
class CCharString; class CPersistContext; class CThingGameObject;
#include "engine/ETCInterfaceType.h"
#include "engine/CTCSpecialAbilities.h"

CTCSpecialAbilities::CTCSpecialAbilities(CThing& thing)
    : CTCBase(thing),
      AbilityMutexLock(false),
      UsingBed(false),
      CurrentAbility(HERO_ABILITY_NULL),
      Creature((CThingCreatureBase&)thing)
{
    AbilityAvailability.resize(MAX_NUMBER_OF_HERO_ABILITIES, true);
}
