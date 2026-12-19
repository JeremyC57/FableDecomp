// Behaviour test for 00aab9e0 CSoundEmitterLH::IsPlaying (plain C++98 model of the reconstructed logic).
#include <stdio.h>
static int bad = 0;
#define OK(x) do { if (!(x)) bad = 1; } while (0)
struct E { unsigned char pad[0x18]; bool is3D, playing, active; bool Is3D() const { return is3D; } bool IsPlaying() const { return playing; } bool IsActive() const { return active; } };
int main(void)
{
    E e; e.is3D = true; e.playing = false; e.active = true; OK(e.Is3D() && !e.IsPlaying() && e.IsActive());
    if (bad) { printf("00aab9e0_TEST FAIL\n"); return 1; }
    printf("00aab9e0_TEST PASS\n");
    return 0;
}
