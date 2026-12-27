// Behaviour test for 0x008C3A70, CCombatAction_StrikeResponseJackOfBladesIntoRush::IsToEvadeAllHits: the answer is true for every object, and the object is not touched. It links the row's object.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@IsToEvadeAllHits@4=?IsToEvadeAllHits@CCombatAction_StrikeResponseJackOfBladesIntoRush@@UBE_NXZ")

extern "C" bool __fastcall IsToEvadeAllHits(const void* action);

int main()
{
    static unsigned char memory[0x200];
    static const unsigned char fills[] = { 0x00, 0xAB, 0xFF };
    for (int f = 0; f < 3; ++f) {
        std::memset(memory, fills[f], sizeof memory);
        if (IsToEvadeAllHits(memory) != true) { std::printf("AUTO_TINY_008c3a70_TEST FAIL answer\n"); return 1; }
        for (int i = 0; i < (int)sizeof memory; ++i) if (memory[i] != fills[f]) { std::printf("AUTO_TINY_008c3a70_TEST FAIL byte 0x%x\n", i); return 1; }
    }
    std::printf("AUTO_TINY_008c3a70_TEST PASS\n");
    return 0;
}
