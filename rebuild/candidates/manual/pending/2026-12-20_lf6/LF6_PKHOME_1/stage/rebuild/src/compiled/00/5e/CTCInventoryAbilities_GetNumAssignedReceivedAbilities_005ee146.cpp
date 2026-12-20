// CTCInventoryAbilities::GetNumAssignedReceivedAbilities() const -- the number of received-ability slots that hold an ability (not HERO_ABILITY_NULL)
// Leaf: ?GetNumAssignedReceivedAbilities@CTCInventoryAbilities@@QBEJXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005EE146, 61 bytes, frame-pointer size TU (as its neighbours 0x005F6BD6 / 0x005F64DD).
// Name: Ego_r.pdb + FableWin.pdb ?GetNumAssignedReceivedAbilities@CTCInventoryAbilities@@QBEJXZ (engine/CTCInventoryAbilities.h, AVAILABILITY
//   opt-in); the retail callers bind it at 0x005EE146. Was the made-up CTCInventoryAbilities_Retail view (ReceivedAbilityOrder +0x154).
// Form (owner rule 3, RULE 3 CONFIRMED, form (a)): SetAbilityAsAvailable 0x005F6BD6 defines the same member inline (retail expands it there) and
//   emits a pick-any copy of it, so this row is the inline member's pick-any COMDAT, emitted by the address-taking scaffolding helper below
//   (the r16 / 0x008C3510 form); the 0x005F6BD6 copy is comdat_cmp IDENTICAL.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYABILITIES
#define FABLE_RETAIL_CTCINVENTORYABILITIES_AVAILABILITY
#include "fable_string.h"
#include "engine/CTCInventoryAbilities.h"
#pragma optimize("y", off)
#pragma optimize("s", on)

inline long CTCInventoryAbilities::GetNumAssignedReceivedAbilities() const
{
    long assigned = 0;
    for (unsigned long i = 0; i < ReceivedAbilityOrder.size(); ++i) {
        if (ReceivedAbilityOrder[i] != HERO_ABILITY_NULL)
            ++assigned;
    }
    return assigned;
}
namespace {   // Fidelity: scaffolding, not retail (emits the inline member's pick-any COMDAT, as its caller's copy; never called; r16's form)
typedef long (CTCInventoryAbilities::*GetNumAssignedReceivedAbilitiesPtr)() const;
GetNumAssignedReceivedAbilitiesPtr AddressOfGetNumAssignedReceivedAbilities() { return &CTCInventoryAbilities::GetNumAssignedReceivedAbilities; }
}
