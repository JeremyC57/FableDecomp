// CTCDParticleEmitter::~CTCDParticleEmitter() -- the implicit destructor: the pending creation parameters, then the member strings and intelligent pointers, then the CTCBase destructor by a tail jump
// Leaf: ??1CTCDParticleEmitter@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006E1E60, length 92 bytes. The only caller is the deleting destructor (0x006E1E43). Both PDB name sets have the name.
// Callees: the counted block's delete function (`mov ecx,[eax+8] ; call [eax+4]`), operator delete 0x00BFE9BC, CCharString::~CCharString 0x0099EAE0 (twice),
//   CBaseIntelligentPointer::~CBaseIntelligentPointer 0x00A01C10 (twice), CTCBase::~CTCBase 0x00686830.
// Layout: Ego_r.pdb CTCDParticleEmitter, 0x48 bytes, base CTCDriverBase (the three PDBs and Fable.exe's RTTI agree). CTCDriverBase adds no member and no destructor of its own, so the tail jump goes to ~CTCBase.
// Shape: no store of the class's own vtable, which is what VC7.1 emits for an implicit destructor. engine/CTCDParticleEmitter.h (FABLE_RETAIL_CTCDPARTICLEEMITTER_FULL)
//   declares the destructor, which would add that store: so the class stands here with the PDB's base and members and without the declaration.
// Fidelity: the helper below is scaffolding, not retail: it destroys an object by name, so that VC7.1 emits the implicit destructor as a pick-any COMDAT. Never called.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "fable_string.h"
#include "engine/CTCDriverBase.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CCountedPointer.h"
class CThing;
namespace NParticleEngine { class CParticleEmitter; }

class CTCDParticleEmitter : public CTCDriverBase {
    class CParticleCreationParameters;
    CCharString EmitterName;                                                  // +0x0C
    long ParticleTypeID;                                                      // +0x10
    CIntelligentPointer<NParticleEngine::CParticleEmitter> PEmitter;          // +0x14
    CIntelligentPointer<CThing> PAttachedToThing;                             // +0x1C
    unsigned long AttachmentFlags;                                            // +0x24
    CCharString AttachmentPosName;                                            // +0x28
    long AttachmentPosIndex;                                                  // +0x2C
    float FloatOffset;                                                        // +0x30
    long DieOffTimer;                                                         // +0x34
    long FramesLeftToWaitForParticleToCreate;                                 // +0x38
    CCountedPointer<CTCDParticleEmitter::CParticleCreationParameters> PCreationParameters;   // +0x3C
    bool WaitingForParticleToLoad : 1;                                        // +0x44
    bool ForceParticleToLoad : 1;
    bool IndependantObject : 1;
    bool ParticleCreationDisabled : 1;
    bool ResetEmitterPosition : 1;
    bool ResetEmitterOrientation : 1;
    bool AttachedToCamera : 1;
    bool Moving : 1;
    bool AttachedToThing : 1;                                                 // +0x45
    bool AlwaysUpdate : 1;
    bool Asleep : 1;
};

namespace {
void EmitCTCDParticleEmitterDestructor(CTCDParticleEmitter* p)
{
    p->CTCDParticleEmitter::~CTCDParticleEmitter();
}
}
