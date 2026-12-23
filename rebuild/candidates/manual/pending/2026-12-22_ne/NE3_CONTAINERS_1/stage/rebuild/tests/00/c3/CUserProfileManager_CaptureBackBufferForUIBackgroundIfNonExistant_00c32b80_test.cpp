// Behaviour test for 0x00C32B80: PKCTRArray::Reserve grows the array by what is missing, and only then; the compare is unsigned.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include "../src/compiled/00/c3/CUserProfileManager_CaptureBackBufferForUIBackgroundIfNonExistant_00c32b80.cpp"
static int g_nCalls = 0; static unsigned long g_nExtra = 0;
void PKCTRArray::ResizeAllocation(unsigned long extra) { ++g_nCalls; g_nExtra = extra; }
static int Check()
{
    long raw[4] = { 0, 0, 100, 60 };
    PKCTRArray* array = reinterpret_cast<PKCTRArray*>(raw);
    array->PKCTRArray::Reserve(40); array->PKCTRArray::Reserve(100);
    if (g_nCalls) return 1;
    array->PKCTRArray::Reserve(130);
    if (g_nCalls != 1 || g_nExtra != 30) return 2;
    array->PKCTRArray::Reserve(-1);
    if (g_nCalls != 2 || g_nExtra != 0xffffffffUL - 100) return 3;
    if (raw[2] != 100 || raw[3] != 60) return 4;
    return 0;
}
int main()
{
    int step = Check();
    if (step) { std::printf("00c32b80_TEST FAIL step %d\n", step); return 1; }
    std::printf("PASS_00c32b80\n");
    return 0;
}
