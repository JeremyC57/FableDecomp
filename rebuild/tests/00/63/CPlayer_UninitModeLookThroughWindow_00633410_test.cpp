// Behaviour test for 0x00633410: the body does nothing (retail `ret 8`).
#include <cstdio>
struct CP { void U(long, void*) { } };
static void run() { CP p; p.U(0, 0); }
int main()
{
    run();
    std::printf("00633410_TEST PASS\n");
    return 0;
}