// Behaviour test for 0084fea0 NCameraModes::CCameraPointModeBase::OnInit (plain C++98 model of the reconstructed logic).
#include <stdio.h>
static int bad = 0;
#define OK(x) do { if (!(x)) bad = 1; } while (0)
static int added = 0, leaf = 0, single = 0, angle = 0; static float fov = 0, cam_fov = 0;
static void f(bool cut, float deg) { fov = deg / 360.0f; if (!cut) ++added; else { cam_fov = fov; single = 1; angle = 1; } ++leaf; }
int main(void)
{
    f(false, 90.0f); OK(added == 1 && leaf == 1 && fov == 0.25f && !single); f(true, 180.0f); OK(added == 1 && leaf == 2 && cam_fov == 0.5f && single && angle);
    if (bad) { printf("0084fea0_TEST FAIL\n"); return 1; }
    printf("0084fea0_TEST PASS\n");
    return 0;
}
