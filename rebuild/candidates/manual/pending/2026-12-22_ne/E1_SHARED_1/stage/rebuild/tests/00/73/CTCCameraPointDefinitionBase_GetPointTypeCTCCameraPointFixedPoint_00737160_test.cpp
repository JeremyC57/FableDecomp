// Behaviour test for 0x00737160, on the row's own code: it asks slot 3 of the object's class table; type 1 stores this and returns true, any other type returns false and leaves *result alone.
#include "../src/compiled/00/73/CTCCameraPointDefinitionBase_GetPointTypeCTCCameraPointFixedPoint_00737160.cpp"
#include <cstdio>
#include <cstdlib>
static int g_type = 0, g_calls = 0;
static void* g_askedOf = 0;
static int __fastcall AnswerType(void* self) { ++g_calls; g_askedOf = self; return g_type; }
static void __fastcall WrongSlot(void*) { std::printf("00737160 FAIL wrong slot\n"); std::exit(1); }
int main()
{
    void* table[8]; for (int i = 0; i < 8; ++i) table[i] = (void*)&WrongSlot;
    table[3] = (void*)&AnswerType;
    void* storage[8] = { table };
    CCombatAbilityData* data = (CCombatAbilityData*)storage;
    CCombatAbilityBlockingData* const untouched = (CCombatAbilityBlockingData*)&g_type;
    for (int type = -1; type < 6; ++type) {
        CCombatAbilityBlockingData* result = untouched;
        g_type = type; g_calls = 0; g_askedOf = 0;
        const bool found = data->GetDataType(&result);
        if (found != (type == 1) || (void*)result != (type == 1 ? (void*)storage : (void*)untouched) || g_calls != 1 || g_askedOf != storage) { std::printf("00737160 FAIL type %d\n", type); return 1; }
    }
    std::printf("00737160_TEST PASS\n");
    return 0;
}
