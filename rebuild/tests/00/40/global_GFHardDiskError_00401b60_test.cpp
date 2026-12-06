// Behaviour test for 0x00401B60: the body does nothing (retail `ret`).
#include <cstdio>
static void __fastcall GFHardDiskError(const char*) { }
static void run() { GFHardDiskError("x"); }
int main()
{
    run();
    std::printf("00401b60_TEST PASS\n");
    return 0;
}