#define main RunActionFixture
#include "../tests/00/90/CScriptGameResourceObjectScriptedThing_FollowPreCalculatedRoute_00903f30_test.cpp"
#undef main
#include "rebuild_abi.h"
#include "engine/EMovementType.h"
#include "engine/EScriptEntityMoveType.h"
#include <stdio.h>
EMovementType FABLE_FASTCALL GFConvertScriptMoveTypeToAIMoveType(EScriptEntityMoveType move_type);
int main()
{
    if (RunActionFixture()) return 1;
    const int values[] = { 0, 1, 2, 3, -1, 2147483647, -2147483647 - 1 };
    for (unsigned i = 0; i < sizeof(values) / sizeof(values[0]); ++i) {
        const int k = values[i];
        const EMovementType expected = k == 0 ? AI_MOVEMENT_WALKING :
            k == 1 ? AI_MOVEMENT_RUNNING : AI_MOVEMENT_SNEAKING;
        if (GFConvertScriptMoveTypeToAIMoveType(static_cast<EScriptEntityMoveType>(k)) != expected)
            return 1;
    }
    puts("009036f0_TEST PASS 7");
    return 0;
}