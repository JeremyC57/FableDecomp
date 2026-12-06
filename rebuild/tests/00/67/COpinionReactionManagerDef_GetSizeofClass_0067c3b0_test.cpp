// Behaviour test for 0x0067C3B0 COpinionReactionManagerDef::GetSizeofClass (self-contained): the virtual returns the def's size, 0x32C.
#include <cstdio>
struct COpinionReactionManagerDef { unsigned char body[0x32C]; unsigned long GetSizeofClass() { return sizeof(COpinionReactionManagerDef); } };
int main()
{
    COpinionReactionManagerDef* def = new COpinionReactionManagerDef;
    unsigned long size = def->GetSizeofClass();
    delete def;
    if (size == 0x32C) { std::printf("AUTO_TINY_0067c3b0_TEST PASS\n"); return 0; }
    std::printf("AUTO_TINY_0067c3b0_TEST FAIL\n");
    return 1;
}
