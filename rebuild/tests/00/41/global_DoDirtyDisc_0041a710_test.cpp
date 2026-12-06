// Behaviour test for 0x0041A710: the body does nothing (retail `ret`).
#include <cstdio>
static void __fastcall DoDirtyDisc() { }
static void run() { DoDirtyDisc(); }
int main()
{
    run();
    std::printf("0041a710_TEST PASS\n");
    return 0;
}