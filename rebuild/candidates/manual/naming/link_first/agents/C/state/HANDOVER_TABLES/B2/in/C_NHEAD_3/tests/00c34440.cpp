// Behaviour test for 0x00C34440: CQuadHolder::GetGain(manager)
// The product of the two gains and the mask go through the parameter block; a zero gain and a voice without a position end there; else the attenuation of the distance and the fade, whose part is at +0x24.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" float __fastcall Function(void* self, void*, const void* manager);
#pragma comment(linker, "/alternatename:@Function@12=?GetGain@CQuadHolder@@QBEMPBUCSoundEventManager@@@Z")
static char g_holder[0x40], g_manager[0x20], g_system[0x84]; static int g_params; static float g_gain;
extern "C" float __fastcall Gain(void* self, void*, float value, unsigned long mask) { CHECK(self == &g_params && value == 6.0f && mask == 0xFEDC); Log("gain"); return g_gain; }
extern "C" float __fastcall Distance(void* self, void*, const void* listener) { CHECK(self == g_holder && listener == g_manager + 8); Log("distance"); return 12.0f; }
extern "C" float __fastcall Attenuation(void* self, void*, float distance) { CHECK(distance == 12.0f); if (self == g_holder + 0x14) { Log("near"); return 0.5f; } CHECK(self == g_holder + 0x1c); Log("fade"); return 0.25f; }
#pragma comment(linker, "/alternatename:?GetGain@CAudioParamBlock@@QBEMMG@Z=@Gain@16")
#pragma comment(linker, "/alternatename:?GetDistance@CSoundPosition@@QBEMABVC3DVector@@@Z=@Distance@12")
#pragma comment(linker, "/alternatename:?GetAttenuation@CFloatPair@@QBEMM@Z=@Attenuation@12")
int main()
{
    At<float>(g_holder, 0x2c) = 2.0f; At<float>(g_holder, 0x30) = 3.0f; At<unsigned long>(g_holder, 0x3c) = 0x1111FEDC; At<float>(g_holder, 0x24) = 0.8f; At<void*>(g_manager, 4) = g_system; At<void*>(g_system, 0x34) = &g_params;
    g_gain = 4.0f; CHECK(Function(g_holder, 0, g_manager) == 4.0f); EXPECT("gain "); At<long>(g_holder, 0x10) = 1; g_gain = 0.0f; CHECK(Function(g_holder, 0, g_manager) == 0.0f); EXPECT("gain ");
    g_gain = 4.0f; CHECK(fabs(Function(g_holder, 0, g_manager) - 4.0 * 0.5 * (1.0 - 0.25 * 0.8)) < 1e-5); EXPECT("gain distance near fade ");
    printf(g_fails ? "00c34440_TEST FAIL\n" : "00c34440_TEST PASS\n");
    return g_fails ? 1 : 0;
}
