#include <cstdio>

namespace NParticleEngine { float OneOverTickRate = 0.0f; float __fastcall GetOneOverTickRate(); }

int main()
{
    NParticleEngine::OneOverTickRate = 1234.5f;
    float v = NParticleEngine::GetOneOverTickRate();
    if (v == 1234.5f)
        printf("00aeaa00_TEST PASS\n");
    else
        printf("FAIL %f\n", v);
    return 0;
}