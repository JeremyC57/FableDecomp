// `dynamic initializer for 'NParticleEngine::PEnvironmentInteraction'' (0x013D2E2C) -- the zero stores of its constructor are not needed for static storage; registers the exit destructor 0x0122AC30 with atexit
// Leaf: _$E1
// Retail: Fable.exe (TLC, VC7.1) function @ 0x012244E0, 12 bytes.
// Name: Ego_r.pdb particle_engine.obj and FableWin.pdb have `dynamic initializer for 'NParticleEngine::PEnvironmentInteraction''; second source: the landed 0x00AEAB20 SetEnvironmentInteraction stores to it (kit E4_STATICS_1).
namespace NParticleEngine { class CAEnvironmentInteraction; }
#include "engine/CCountedPointer.h"
// Scaffolding: retail kept the destructor's out-of-line copy of a size-optimised file (0x004191C1), so the copy that this file writes has that body.
#pragma optimize("s", on)
template<> inline CCountedPointer<NParticleEngine::CAEnvironmentInteraction>::~CCountedPointer()
{
    if (Info) {
        --Info->RefCount;
        if (Info->RefCount == 0) {
            Info->DeleteFunc(Info->Data);
            delete Info;
        }
    }
    Data = 0;
    Info = 0;
}
#pragma optimize("", on)
namespace NParticleEngine {
CCountedPointer<CAEnvironmentInteraction> PEnvironmentInteraction;   // 0x013D2E2C
}
