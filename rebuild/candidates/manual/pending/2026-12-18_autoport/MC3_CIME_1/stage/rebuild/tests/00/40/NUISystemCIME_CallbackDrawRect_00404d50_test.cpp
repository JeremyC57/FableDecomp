// Behaviour test for 00404d50 NUISystem::CIME::Callback_DrawRect (plain C++98 model of the reconstructed logic).
#include <stdio.h>
static int bad = 0;
#define OK(x) do { if (!(x)) bad = 1; } while (0)
struct Box { float tlx, tly, brx, bry; }; struct Col { unsigned char B, G, R, A; }; static Box box; static Col col; static unsigned char alpha = 0x80;
static float vx(float x) { return x * 2.0f; } static float vy(float y) { return y * 3.0f; }
static void f(int x1, int y1, int x2, int y2, unsigned long color) { box.tlx = vx((float)x1); box.tly = vy((float)y1); box.brx = vx((float)x2); box.bry = vy((float)(y2 + 2));
  unsigned long g = color >> 8; col.R = (unsigned char)(g >> 8); col.G = (unsigned char)g; col.B = (unsigned char)color; col.A = alpha; }
int main(void)
{
    f(1, 2, 10, 20, 0x00112233); OK(box.tlx == 2.0f && box.tly == 6.0f && box.brx == 20.0f && box.bry == 66.0f); OK(col.R == 0x11 && col.G == 0x22 && col.B == 0x33 && col.A == 0x80);
    if (bad) { printf("00404d50_TEST FAIL\n"); return 1; }
    printf("00404d50_TEST PASS\n");
    return 0;
}
