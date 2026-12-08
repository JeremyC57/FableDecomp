// Pass: OK_00aecca0
// Behaviour test for 0x00AECCA0 CCountedPointer<NParticleEngine::CParticleEmitterDatabase>::DeleteData: a null pointer does nothing; otherwise
// ~CParticleEmitterDatabase then operator delete on the same pointer.
#include <stdio.h>

static int g_dtor = 0;
static int g_free = 0;
static void* g_freed = 0;

namespace NParticleEngine { class CParticleEmitterDatabase { public: ~CParticleEmitterDatabase(); }; }
NParticleEngine::CParticleEmitterDatabase::~CParticleEmitterDatabase() { g_dtor++; }   // 0x00AECB80
void operator delete(void* p) { if (g_dtor == 0) return; g_free++; g_freed = p; }

template <class T> class CCountedPointer {
public:
    static void __fastcall DeleteData(void* data);   // the row: ?DeleteData@?$CCountedPointer@VCParticleEmitterDatabase@NParticleEngine@@@@SIXPAX@Z
};

int main()
{
    int obj = 7;
    CCountedPointer<NParticleEngine::CParticleEmitterDatabase>::DeleteData(&obj);
    if (g_dtor != 1 || g_free != 1 || g_freed != &obj) { printf("FAIL a\n"); return 1; }
    g_dtor = g_free = 0; g_freed = 0;
    CCountedPointer<NParticleEngine::CParticleEmitterDatabase>::DeleteData(0);
    if (g_dtor != 0 || g_free != 0) { printf("FAIL b\n"); return 1; }
    printf("00aecca0_TEST PASS\n");
    return 0;
}
