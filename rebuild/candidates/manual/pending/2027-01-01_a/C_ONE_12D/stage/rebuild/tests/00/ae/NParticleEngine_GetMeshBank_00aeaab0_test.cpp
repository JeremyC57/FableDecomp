#include <cstdio>
class CMeshDataBank { public: long Value; };
namespace NParticleEngine { extern const CMeshDataBank* PMeshDataBank; const CMeshDataBank* PMeshDataBank = 0; const CMeshDataBank& __fastcall GetMeshBank(); }

int main()
{
    static CMeshDataBank bank;
    NParticleEngine::PMeshDataBank = &bank;
    const CMeshDataBank& v = NParticleEngine::GetMeshBank();
    if (&v == &bank)
        printf("00aeaab0_TEST PASS\n");
    else
        printf("FAIL %p\n", (const void*)&v);
    return 0;
}
