// Behaviour test for 0x00AF3D90 NParticleEngine::CParticleSystem::PeekEmitterEndTransform() const: the matrix at +0x110 of the parent emitter, linked with the row object.
#include <cstdio>
class CMatrix3x4;
struct TAccess;                                                               // the function is private
namespace NParticleEngine { class CParticleSystem { friend struct ::TAccess; const CMatrix3x4& PeekEmitterEndTransform() const; }; }   // the row
struct TAccess { static const void* Get(void* system) { return &((NParticleEngine::CParticleSystem*)system)->PeekEmitterEndTransform(); } };

int main()
{
    char emitter[4]; void* words[4] = { 0, emitter, 0, 0 };
    bool ok = TAccess::Get(words) == emitter + 0x110;
    std::printf(ok ? "OK_00af3d90\n" : "00af3d90_TEST FAIL\n");
    return ok ? 0 : 1;
}
