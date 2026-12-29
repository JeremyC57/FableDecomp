// Behaviour test for 0x00B5A160: CEngineScreenEffectColourFilter::UpdateUVs() -- the four corners of the texture, moved by a quarter of a pixel of the back buffer
// Only the eight coordinates change; the size is read from the display manager (+0x18C).
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void __fastcall Function(void* self);
#pragma comment(linker, "/alternatename:@Function@4=?UpdateUVs@CEngineScreenEffectColourFilter@@AAEXXZ")
extern "C" { unsigned char g_display[0x200]; void* g_displayPointer = g_display; }
#pragma comment(linker, "/alternatename:?GPDisplayManager@NEngineInternal@@3PAVCDisplayManager@@A=_g_displayPointer")
int main()
{
    static const long sizes[][2] = { { 640, 480 }, { 1024, 768 }, { 1, 2 }, { 1920, 1080 }, { 3, 7 } };
    for (int k = 0; k < 5; ++k) {
        unsigned char filter[0xC0]; memset(filter, 0x5A, sizeof filter); At<long>(g_display, 0x18C) = sizes[k][0]; At<long>(g_display, 0x190) = sizes[k][1]; Function(filter);
        double u = 0.25 / sizes[k][0], v = 0.25 / sizes[k][1]; const float want[4][2] = { { (float)u, (float)(v + 1) }, { (float)(u + 1), (float)(v + 1) }, { (float)(u + 1), (float)v }, { (float)u, (float)v } };
        for (int i = 0; i < 0x30; ++i) { int at = i * 4, vertex = (at - 0x58) / 0x18, part = (at - 0x58) % 0x18; if (at >= 0x58 && vertex < 4 && part < 8) CHECK(At<float>(filter, at) == want[vertex][part / 4]); else CHECK(At<long>(filter, at) == 0x5A5A5A5A); }
    }
    printf(g_fails ? "00b5a160_TEST FAIL\n" : "00b5a160_TEST PASS\n");
    return g_fails ? 1 : 0;
}
