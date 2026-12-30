// CTCDParticleEmitter::SetEmitterUpdateParameters(parameters) -- hands the update parameters to the emitter; without one, while the particle is still
//   being loaded, keeps them in the pending creation parameters
// Leaf: ?SetEmitterUpdateParameters@CTCDParticleEmitter@@QAEXABV?$CParticleUpdateParameters@KK@NParticleEngine@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006E11A0, 76 bytes.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb. Source: tcd_particle_emitter.cpp, lines 510 to 521 (FableWin.pdb).
// Callees: CBaseIntelligentPointer::GetPItem 0x00A01B50 (twice), CParticleEmitter::SetUpdateParameters 0x00AF0610,
//   CParticleUpdateParameters<unsigned long, unsigned long>::operator= 0x006E2570.
// Layout: engine/CTCDParticleEmitter.h (PEmitter +0x14, PCreationParameters +0x3C, WaitingForParticleToLoad bit 0 of +0x44; of the creation
//   parameters UpdateParametersSet +0x02 and UpdateParameters +0x28).
// Also in this object: the implicit operator= of CParticleUpdateParameters<unsigned long, unsigned long> (row 0x006E2570 includes this file).
#define FABLE_RETAIL_CTCDPARTICLEEMITTER_FULL
#define FABLE_RETAIL_EMITTER_CAMERA_ATTACHMENT_PASS29
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_C3DPOSITIONINTERPOLATOR
#define FABLE_RETAIL_CPARTICLEEMITTER
#define FABLE_RETAIL_CPARTICLEEMITTER_STARTFRAME_PASS23
#define FABLE_RETAIL_CPARTICLEEMITTER_SETUPDATEPARAMETERS
#include "engine/CThing.h"
#include "engine/CTCDParticleEmitter.h"
#include "engine/CParticleEmitter.h"

void CTCDParticleEmitter::SetEmitterUpdateParameters(const NParticleEngine::CParticleUpdateParameters<unsigned long, unsigned long>& parameters)
{
    if (PEmitter.Get() != 0) {
        PEmitter->SetUpdateParameters(parameters);
    } else if (WaitingForParticleToLoad) {
        PCreationParameters->UpdateParameters = parameters;
        PCreationParameters->UpdateParametersSet = true;
    }
}
