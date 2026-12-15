// behaviour test for 0x0041C965 CTCInventoryAbilities::SetSpellToAssign
#include <stdio.h>
#include <string.h>
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCINVENTORYABILITIES
#define FABLE_RETAIL_CTCINVENTORYABILITIES_SWAPSETTERS
#include "engine/CTCInventoryAbilities.h"


static unsigned char storage[sizeof(CTCInventoryAbilities)];
int main()
{
    memset(storage, 0, sizeof(storage));
    CTCInventoryAbilities* self = reinterpret_cast<CTCInventoryAbilities*>(storage);
    self->SetSpellToAssign((EHeroAbility)7);
    int ok = *reinterpret_cast<EHeroAbility*>(storage + 0x134) == (EHeroAbility)((EHeroAbility)7);
    printf(ok ? "CObservable_0041c965_TEST PASS\n" : "FAIL 0041c965\n");
    return ok ? 0 : 1;
}
