// Behaviour test for 0x00AF3DA0 NParticleEngine::CParticleSystem::PeekEmitterInverseTransform() const: the matrix at +0xE0 of the parent emitter, linked with the row object.
#include <cstdio>
class CMatrix3x4;
struct TAccess;                                                               // the function is private
namespace NParticleEngine { class CParticleSystem { friend struct ::TAccess; const CMatrix3x4& PeekEmitterInverseTransform() const; }; }   // the row
struct TAccess { static const void* Get(void* system) { return &((NParticleEngine::CParticleSystem*)system)->PeekEmitterInverseTransform(); } };

int main()
{
    char emitter[4]; void* words[4] = { 0, emitter, 0, 0 };
    bool ok = TAccess::Get(words) == emitter + 0xe0;
    std::printf(ok ? "OK_00af3da0\n" : "00af3da0_TEST FAIL\n");
    return ok ? 0 : 1;
}
