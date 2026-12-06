// Behaviour test for 0x00401BC0: the fatal start-up codes.
#include <cstdio>
static bool F(int c) { switch (c) { case 2: case 4: case 5: case 10: case 12: case 13: case 14: case 15: return true; } return false; }
static bool Check() { int n = 0; for (int c = 0; c < 20; ++c) n += F(c); return n == 8 && F(2) && !F(3) && !F(1) && !F(16); }
int main()
{
    bool ok = Check();
    std::printf(ok ? "00401bc0_TEST PASS\n" : "00401bc0_TEST FAIL\n");
    return ok ? 0 : 1;
}