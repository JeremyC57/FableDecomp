// Behaviour test for 0x0053FC00 NUISystem::CScrollingViewport::GetScrollingSpeed: returns ScrollingSpeed (+0x174) (host model)
#include <stdio.h>
#include <stddef.h>
struct ScrollingViewportModel {
    unsigned char Base[0x174]; float ScrollingSpeed;
    float GetScrollingSpeed() { return ScrollingSpeed; }
};
int main(void)
{
    ScrollingViewportModel v; v.ScrollingSpeed = 2.5f;
    if (offsetof(ScrollingViewportModel, ScrollingSpeed) != 0x174 || v.GetScrollingSpeed() != 2.5f) { printf("FAIL_0053fc00\n"); return 1; }
    printf("PASS_0053fc00\n");
    return 0;
}
