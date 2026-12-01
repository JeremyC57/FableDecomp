#include <stdio.h>

// WN1C wfn1 (2026-12-01): the row now tail-calls NGraphicAppearance::CTCGraphicAppearance::SetScale(float) 0x004BFA50
// (?SetScale@CTCGraphicAppearance@NGraphicAppearance@@QAEXM@Z); the test supplies that member instead of the stand-in sub_4bfa50.
namespace NGraphicAppearance { class CTCGraphicAppearance { public: void SetScale(float scale); }; }
typedef NGraphicAppearance::CTCGraphicAppearance Sub64;

class CThingPhysical { public:
    char pad[0x64];
    Sub64* f64;      // +0x64
    char pad2[0x9c - 0x64 - 4];
    float f9c;       // +0x9c
};

void __fastcall CThingPhysical_SetScale(CThingPhysical* physical, int edx, float scale);

static int g_called = 0;
static Sub64* g_arg = 0;
static float g_scale = 0.0f;
void NGraphicAppearance::CTCGraphicAppearance::SetScale(float scale) { g_called++; g_arg = this; g_scale = scale; }

int main()
{
    CThingPhysical o;
    for (int i = 0; i < (int)sizeof(o); ++i) ((char*)&o)[i] = 0;

    // case 1: f64 null -> no tail call, scale stored
    o.f64 = 0;
    CThingPhysical_SetScale(&o, 0, 3.5f);
    bool ok1 = (o.f9c == 3.5f) && (g_called == 0);

    // case 2: f64 non-null -> tail call with f64 and scale
    Sub64* fake = (Sub64*)0x12345678;
    o.f64 = fake;
    CThingPhysical_SetScale(&o, 0, 7.25f);
    bool ok2 = (o.f9c == 7.25f) && (g_called == 1) && (g_arg == fake) && (g_scale == 7.25f);

    if (ok1 && ok2)
        printf("006a4b80_TEST PASS\n");
    else
        printf("FAIL ok1=%d ok2=%d f9c=%f called=%d scale=%f\n", ok1, ok2, o.f9c, g_called, g_scale);
    return 0;
}