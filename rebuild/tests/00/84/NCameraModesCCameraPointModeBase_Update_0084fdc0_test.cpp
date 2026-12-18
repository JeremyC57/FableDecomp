// Behaviour test for 0084fdc0 NCameraModes::CCameraPointModeBase::Update (plain C++98 model of the reconstructed logic).
#include <stdio.h>
static int bad = 0;
#define OK(x) do { if (!(x)) bad = 1; } while (0)
struct V { float x, y, z; }; static int cut = 0, track = 0, attract = 0; static V go, look, foc = {7,8,9}, dir = {1,2,3};
static void f(V pos) { if (!cut) attract += 2; else go = pos; if (track) look = foc; else { look.x = pos.x + dir.x; look.y = pos.y + dir.y; look.z = pos.z + dir.z; } }
int main(void)
{
    V p = {10,20,30}; f(p); OK(attract == 2 && look.x == 11 && look.z == 33); cut = 1; track = 1; f(p); OK(attract == 2 && go.y == 20 && look.y == 8);
    if (bad) { printf("0084fdc0_TEST FAIL\n"); return 1; }
    printf("0084fdc0_TEST PASS\n");
    return 0;
}
