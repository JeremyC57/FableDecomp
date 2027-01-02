// CTCInventoryExperience::ResetExperienceSpendValues() -- undo all pending spending: currentSpend = initialSpend everywhere
// Leaf: ?ResetExperienceSpendValues@CTCInventoryExperience@@QAEXXZ
// Retail 0x0056F03D, 83 bytes. Three counted loops over the ExperienceSpendInfo vectors
// ({currentSpend, initialSpend, levelUpSpend}, 12 bytes): the 4 pools (ExperienceSpendValuesPool,
// retail +0x1E0), the 10 stats (ExperienceSpendValuesStats, +0x1EC) and abilities 1..19
// (ExperienceSpendValuesAbility, +0x1F8 -- entry 0 is skipped: the loop starts at `push 0Ch ; pop edx`),
// then ExperienceSpendMagnitude (+0x204) = 0 (`and dword ptr [ecx+204h],0`, /Os).
// The vector start is re-read every iteration (the element store may alias it) and the index is
// strength-reduced to a byte offset (`add edx,0Ch ; cmp edx,30h`).
// Unit: the three callers 0x0056F497, 0x0056F4A1 and 0x0056F4B0 are thin rows of this file. FableWin.pdb has all four in tc_inventory_experience.obj.
//   Each hands `this` to the base function without reloading ecx: the compiler has seen that the function above them leaves it alone.
#define FABLE_RETAIL_CTCINVENTORYEXPERIENCE
#define FABLE_RETAIL_VT_CTCINVENTORYEXPERIENCE
#define FABLE_RETAIL_CTCINVENTORYEXPERIENCE_MENULIST
#define FABLE_RETAIL_CTCINVENTORYEXPERIENCE_SPENDINFO
#define FABLE_RETAIL_CTCINVENTORYEXPERIENCE_SPENDVALUES
#define FABLE_RETAIL_CTCINVENTORYEXPERIENCE_STATINDICATOR_DECL
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCINVENTORYBASE_ORIGINAL_COMPLETE_METHODS_PASS22
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CDefPointer.h"
#include "engine/NInventory_CTCInventoryBase.h"
#include "engine/CTCInventoryExperience.h"
#ifdef _MSC_VER
#pragma optimize("s", on)
#endif

void CTCInventoryExperience::ResetExperienceSpendValues()
{
    long i;
    for (i = 0; i < 4; ++i)
        ExperienceSpendValuesPool[i].currentSpend = ExperienceSpendValuesPool[i].initialSpend;
    for (i = 0; i < 10; ++i)
        ExperienceSpendValuesStats[i].currentSpend = ExperienceSpendValuesStats[i].initialSpend;
    for (i = 1; i < 20; ++i)
        ExperienceSpendValuesAbility[i].currentSpend = ExperienceSpendValuesAbility[i].initialSpend;
    ExperienceSpendMagnitude = 0;
}

void CTCInventoryExperience::ProcessInventoryInputLeft()
{
    ResetExperienceSpendValues();
    CTCInventoryBase::ProcessInventoryInputLeft();
}

void CTCInventoryExperience::ProcessInventoryInputRight()
{
    ResetExperienceSpendValues();
    CTCInventoryBase::ProcessInventoryInputRight();
}

void CTCInventoryExperience::ProcessButtonYReleased()
{
    ResetExperienceSpendValues();
    CTCInventoryBase::ProcessButtonYReleased();
}
