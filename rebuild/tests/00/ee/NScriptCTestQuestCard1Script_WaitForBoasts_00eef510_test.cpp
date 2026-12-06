#include <cstdio>
static int g_calls = 0;
struct Script { void WaitForBoasts() { ++g_calls; } };
int main()
{
    if (!((Script().WaitForBoasts(), g_calls == 1))) { std::printf("00eef510_TEST FAIL\n"); return 1; }
    std::printf("00eef510_TEST PASS\n");
    return 0;
}