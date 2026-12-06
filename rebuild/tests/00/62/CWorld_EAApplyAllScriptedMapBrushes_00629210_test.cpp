// Behaviour test for 0x00629210: the body does nothing (retail `ret 4`).
#include <cstdio>
struct CW { void EA(const void*) { } };
static void run() { CW w; w.EA(0); }
int main()
{
    run();
    std::printf("00629210_TEST PASS\n");
    return 0;
}