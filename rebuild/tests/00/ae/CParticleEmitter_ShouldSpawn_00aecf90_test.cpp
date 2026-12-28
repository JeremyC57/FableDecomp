// Behaviour test for 0x00AECF90: CParticleEmitter::ShouldSpawn(position) -- a continuous emitter always; another one only within MaxSpawnDistance of the camera
// Positions within, on and beyond the distance on each axis, with the continuous bit set and not; the other bits of its byte do not matter.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" bool __fastcall Function(const void* emitter, void* edx, const float* position);
#pragma comment(linker, "/alternatename:@Function@12=?ShouldSpawn@CParticleEmitter@NParticleEngine@@QBE_NABVC3DVector@@@Z")
static void* g_environment[1]; static const float g_camera[3] = { 10.0f, -20.0f, 30.0f };
extern "C" void* __fastcall GetEnvironmentInteraction() { Log("environment"); return g_environment; }
static void __fastcall GetCameraPos(void* environment, void*, float* position) { Log("camera"); CHECK(environment == g_environment); memcpy(position, g_camera, sizeof g_camera); }
static void __fastcall Wrong(void*) { CHECK(false); exit(1); }
#pragma comment(linker, "/alternatename:?GetEnvironmentInteraction@NParticleEngine@@YIAAVCAEnvironmentInteraction@1@XZ=@GetEnvironmentInteraction@0")
int main()
{
    static const float offsets[][3] = { { 0, 0, 0 }, { 5, 0, 0 }, { 0, 5, 0 }, { 0, 0, -5 }, { 6, 0, 0 }, { 0, -6, 0 }, { 0, 0, 6 }, { 3, 4, 0 }, { 3, 4, 1 }, { -3, 0, 4 }, { -4, 3, -0.5f }, { 100, 200, 300 } };
    void* table[8]; int i; for (i = 0; i < 8; ++i) table[i] = (void*)Wrong; table[6] = (void*)GetCameraPos; g_environment[0] = table; char emitter[0x180], was[sizeof emitter];
    for (int k = 0; k < 4; ++k) for (i = 0; i < 12; ++i) for (float limit = -5.0f; limit <= 5.0f; limit += 5.0f) {
        memset(emitter, 0x5A, sizeof emitter); emitter[0x40] = (char)((k & 1 ? 0x80 : 0) | (k & 2 ? 0x7F : 0)); At<float>(emitter, 0x158) = limit; memcpy(was, emitter, sizeof was);
        const float* o = offsets[i]; float position[3] = { g_camera[0] + o[0], g_camera[1] + o[1], g_camera[2] + o[2] };
        CHECK(Function(emitter, 0, position) == ((k & 1) != 0 || o[0] * o[0] + o[1] * o[1] + o[2] * o[2] <= limit * limit)); EXPECT("environment camera "); CHECK(!memcmp(was, emitter, sizeof was));
    }
    printf(g_fails ? "00aecf90_TEST FAIL\n" : "00aecf90_TEST PASS\n");
    return g_fails ? 1 : 0;
}
