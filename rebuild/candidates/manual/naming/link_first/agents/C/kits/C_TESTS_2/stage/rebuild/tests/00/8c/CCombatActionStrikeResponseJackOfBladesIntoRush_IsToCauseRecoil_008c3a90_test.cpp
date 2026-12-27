// Behaviour test for 0x008C3A90, CCombatAction_StrikeResponseJackOfBladesIntoRush::IsToCauseRecoil: the answer is false for every object, and the object is not touched. It links the row's object.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@IsToCauseRecoil@4=?IsToCauseRecoil@CCombatAction_StrikeResponseJackOfBladesIntoRush@@UBE_NXZ")

extern "C" bool __fastcall IsToCauseRecoil(const void* action);

int main()
{
    static unsigned char memory[0x200];
    static const unsigned char fills[] = { 0x00, 0xAB, 0xFF };
    for (int f = 0; f < 3; ++f) {
        std::memset(memory, fills[f], sizeof memory);
        if (IsToCauseRecoil(memory) != false) { std::printf("AUTO_TINY_008c3a90_TEST FAIL answer\n"); return 1; }
        for (int i = 0; i < (int)sizeof memory; ++i) if (memory[i] != fills[f]) { std::printf("AUTO_TINY_008c3a90_TEST FAIL byte 0x%x\n", i); return 1; }
    }
    std::printf("AUTO_TINY_008c3a90_TEST PASS\n");
    return 0;
}
