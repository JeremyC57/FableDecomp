// Behaviour test for 0x006F0750, on the row's own source: OnCreate of the generic combat sequence does nothing to the object.
#include "../src/compiled/00/6f/CCombatSequenceGeneric_OnCreate_006f0750.cpp"
#include <stdio.h>

int main()
{
    unsigned char block[sizeof(CCombatSequenceGeneric)];
    unsigned int i;
    for (i = 0; i < sizeof(block); ++i) block[i] = (unsigned char)(i * 7 + 1);
    reinterpret_cast<CCombatSequenceGeneric*>(block)->CCombatSequenceGeneric::OnCreate();
    int fails = 0;
    for (i = 0; i < sizeof(block); ++i) if (block[i] != (unsigned char)(i * 7 + 1)) fails |= 1;
    printf(fails ? "AUTO_TINY_006f0750_TEST FAIL %d\n" : "AUTO_TINY_006f0750_TEST PASS\n", fails);
    return fails;
}
