// Behaviour test for 0x00AF3EE0: CParticleSystem::GetApproximateTotalSplineLength() -- the sum over the enabled components
// None, one, and up to five components, every combination of enabled ones; each is asked through slot 31 of its class table.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" float __fastcall Function(void* system);
#pragma comment(linker, "/alternatename:@Function@4=?GetApproximateTotalSplineLength@CParticleSystem@NParticleEngine@@QAEMXZ")
struct Component { void** Table; float Length; }; static Component g_components[5]; static char g_system[0x40], g_entries[5][0x18]; static int g_asked;
static float __fastcall Length(Component* component) { g_asked |= 1 << (component - g_components); return component->Length; }
static void __fastcall Wrong(void*) { CHECK(false); exit(1); }
int main()
{
    static const float lengths[] = { 1.5f, 2.25f, 1000.0f, 0.1f, 3e-3f }; void* table[40]; int i; for (i = 0; i < 40; ++i) table[i] = (void*)Wrong; table[31] = (void*)Length;
    for (int count = 0; count < 6; ++count) for (int k = 0; k < 1 << count; ++k) {
        float sum = 0.0f; memset(g_entries, 0x5A, sizeof g_entries); for (i = 0; i < count; ++i) { g_components[i].Table = table; g_components[i].Length = lengths[i]; At<void*>(g_entries[i], 8) = &g_components[i]; g_entries[i][0x10] = (char)(k >> i & 1); if (k >> i & 1) sum = lengths[i] + sum; }
        At<void*>(g_system, 0xC) = g_entries; At<void*>(g_system, 0x10) = g_entries + count; g_asked = 0; CHECK(Function(g_system) == sum && g_asked == k);
    }
    printf(g_fails ? "00af3ee0_TEST FAIL\n" : "00af3ee0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
