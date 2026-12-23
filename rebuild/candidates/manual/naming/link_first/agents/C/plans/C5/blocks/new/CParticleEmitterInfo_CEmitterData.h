// Complete class (bases, virtual functions in slot order, access and signatures from both PDBs; slot addresses from the retail table); off by default.
#ifdef FABLE_RETAIL_VT_NPARTICLEENGINE_CPARTICLEEMITTERINFO_CEMITTERDATA
#ifndef FABLE_ENGINE_CPARTICLEEMITTERINFO_CEMITTERDATA_H
#define FABLE_ENGINE_CPARTICLEEMITTERINFO_CEMITTERDATA_H
#include "rebuild_abi.h"
#ifndef FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#endif
#include "engine/CResource.h"
namespace NParticleEngine {
class CParticleEmitterInfo { public:
class CEmitterData : public CResource {
public:
    virtual bool UnloadResource();                                                                                           // slot 2 0x00AF1440
    // the destructor is implicit (compiler-made in the PDBs)
public:   // members: PDB layout (debug sizes; check container members against retail)
    unsigned char            FileData[0x8];        // +0x1c CCountedPointer<CBankFileAsyncData>
    unsigned char            EmitterTemplate[0x8];        // +0x24 CCountedPointer<NParticleEngine::CParticleEmitter>
    unsigned char            Owner[0x4];        // +0x2c CParticleEmitterInfo *
}; };
}
#endif
#endif
