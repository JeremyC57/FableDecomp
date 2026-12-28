// Behaviour test for 0x009BE980: CDisplayManager::InitVirtualPixels() -- whole virtual pixels per screen pixel, and the virtual size of the screen
// Widths and heights from 1 to beyond 65536; only the flag of the object changes, and only the four numbers outside it.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void __fastcall Function(void* self);
#pragma comment(linker, "/alternatename:@Function@4=?InitVirtualPixels@CDisplayManager@@AAEXXZ")
extern "C" { double g_x, g_y, g_w, g_h; }
#pragma comment(linker, "/alternatename:?g_virtualPixelScaleX@@3NA=_g_x")
#pragma comment(linker, "/alternatename:?g_virtualPixelScaleY@@3NA=_g_y")
#pragma comment(linker, "/alternatename:?VIRTUAL_SCREEN_WIDTH@@3NA=_g_w")
#pragma comment(linker, "/alternatename:?VIRTUAL_SCREEN_HEIGHT@@3NA=_g_h")
int main()
{
    static const long sizes[] = { 1, 2, 3, 32, 480, 640, 768, 1023, 1024, 1080, 1280, 1920, 65535, 65536, 65537, 100000 }; char manager[0x2D0], want[sizeof manager];
    for (int a = 0; a < 16; ++a) for (int b = 0; b < 16; ++b) for (int flag = 0; flag < 2; ++flag) {
        memset(manager, 0x5A, sizeof manager); At<long>(manager, 0x194) = sizes[a]; At<long>(manager, 0x198) = sizes[b]; manager[0x254] = (char)flag; memcpy(want, manager, sizeof want); want[0x254] = 1; g_x = g_y = g_w = g_h = -1.0;
        Function(manager); CHECK(!memcmp(want, manager, sizeof want)); long x = 65536 / sizes[a], y = 65536 / sizes[b]; CHECK(g_x == x && g_y == y && g_w == (double)x * sizes[a] && g_h == (double)y * sizes[b]);
    }
    printf(g_fails ? "009be980_TEST FAIL\n" : "009be980_TEST PASS\n");
    return g_fails ? 1 : 0;
}
