// Behaviour test for 0x00AF5890 NParticleEngine::CParticleSystem::Clear(): first the particles, then the decals, linked with the row object.
#include <cstdio>
namespace NParticleEngine { class CParticleSystem { public: void Clear(); void DeleteAllParticles(); void DeleteAllDecals(); }; }   // Clear is the row
static int g_n = 0, g_particles = 0, g_decals = 0; static void* g_this[2];
void NParticleEngine::CParticleSystem::DeleteAllParticles() { g_particles = ++g_n; g_this[0] = this; }   // stubs: 0x00AF56E0, 0x00AF5770
void NParticleEngine::CParticleSystem::DeleteAllDecals() { g_decals = ++g_n; g_this[1] = this; }

int main()
{
    int words[4]; ((NParticleEngine::CParticleSystem*)words)->Clear();
    bool ok = g_n == 2 && g_particles == 1 && g_decals == 2 && g_this[0] == words && g_this[1] == words;
    std::printf(ok ? "00af5890_TEST PASS\n" : "00af5890_TEST FAIL\n");
    return ok ? 0 : 1;
}
