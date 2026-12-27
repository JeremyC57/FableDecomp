#include <cstdio>
#include "../src/compiled/00/67/CCreatureDef_GetSizeofClass_006768c0.cpp"

int main()
{
    CCreatureDef* def = 0;
    if (def->CCreatureDef::GetSizeofClass() == 232) { std::printf("AUTO_TINY_006768c0_TEST PASS\n"); return 0; }
    std::printf("AUTO_TINY_006768c0_TEST FAIL\n");
    return 1;
}
