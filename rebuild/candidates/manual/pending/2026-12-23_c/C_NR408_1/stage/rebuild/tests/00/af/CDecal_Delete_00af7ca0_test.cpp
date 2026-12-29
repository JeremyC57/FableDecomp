// Behaviour test for 0x00AF7CA0 NParticleEngine::CDecal::Delete, linked with the row object: `delete this` on a decal, that is the destructor 0x00AF7C10
// and then the class's own operator delete 0x00AF8AD0, both on the decal; on a null decal neither runs. Both callees are recorders here.
#include <cstdio>

static const void* g_destroyed = 0; static const void* g_deleted = 0; static int g_step = 0, g_destroyStep = 0, g_deleteStep = 0;
namespace NParticleEngine {
class CDecal {
public:
    ~CDecal();
    virtual void Delete();                                          // the row
    static void __fastcall operator delete(void* p);
};
CDecal::~CDecal() { g_destroyed = this; g_destroyStep = ++g_step; }
void __fastcall CDecal::operator delete(void* p) { g_deleted = p; g_deleteStep = ++g_step; }
}
void operator delete(void*) { g_step += 100; }                      // the global one is the wrong one

int main()
{
    static long room[0x74 / 4];
    NParticleEngine::CDecal* decal = (NParticleEngine::CDecal*)room;
    decal->NParticleEngine::CDecal::Delete();
    bool ok = g_step == 2 && g_destroyed == room && g_destroyStep == 1 && g_deleted == room && g_deleteStep == 2;
    decal = 0;
    decal->NParticleEngine::CDecal::Delete();
    ok = ok && g_step == 2;
    printf(ok ? "OK_00af7ca0\n" : "00af7ca0_TEST FAIL\n");
    return ok ? 0 : 1;
}
