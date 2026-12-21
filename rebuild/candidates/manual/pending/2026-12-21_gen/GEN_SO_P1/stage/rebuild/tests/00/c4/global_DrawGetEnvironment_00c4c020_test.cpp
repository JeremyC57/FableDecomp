#include <cstdio>
int __fastcall GetIntMember_00c4c020(const unsigned char* self)
{
    return *reinterpret_cast<const int*>(self + 4);
}
int main()
{
    unsigned char object[8] = {0};
    *reinterpret_cast<int*>(object + 4) = 0x12345678;
    if (GetIntMember_00c4c020(object) == 0x12345678) { std::printf("AUTO_TINY_00c4c020_TEST PASS\n"); return 0; }
    std::printf("AUTO_TINY_00c4c020_TEST FAIL\n");
    return 1;
}