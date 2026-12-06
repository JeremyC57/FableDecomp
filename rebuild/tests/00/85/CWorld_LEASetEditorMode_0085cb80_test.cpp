// Behaviour test for 0x0085CB80: the body does nothing (retail `ret 4`).
#include <cstdio>
struct CW { void LEA(const void*) { } };
static void run() { CW w; w.LEA(0); }
int main()
{
    run();
    std::printf("0085cb80_TEST PASS\n");
    return 0;
}