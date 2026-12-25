// CTCDParticleEmitter::CTCDParticleEmitter(CThing* parent) -- particle-emitter driver component: CTCDriverBase(parent), empty names, null emitter / attached-thing pointers, zeroed attachment data, no die-off timer, no creation parameters; only the reset-position/orientation flags set
// Leaf: ??0CTCDParticleEmitter@@QAE@AAVCThing@@@Z
// Respelled 2026-11-16: CTCDriverBase(CThing&) (0x00771200, as Ego_r.pdb and FableWin.pdb spell it); this constructor too (Ego_r.pdb and FableWin.pdb).
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006DFF30, length 114 bytes (+ int3 padding). Vtable 0x0125FEEC (CTCDParticleEmitter).
// Callees: CTCDriverBase::CTCDriverBase(CThing&) @ 0x00771200, CCharString::CCharString() @ 0x0099E4B0 (x2),
// CBaseIntelligentPointer::CBaseIntelligentPointer() @ 0x00A01B10 (x2: then the CIntelligentPointer<NParticleEngine::CParticleEmitter>
// vtable 0x0125A26C and the CIntelligentPointer<CThing> vtable 0x01238C6C).
// Layout: Ego_r.pdb CTCDParticleEmitter (0x48, retail identical): EmitterName +0xC, ParticleTypeID +0x10, PEmitter +0x14,
// PAttachedToThing +0x1C, AttachmentFlags +0x24, AttachmentPosName +0x28, AttachmentPosIndex +0x2C, FloatOffset +0x30,
// DieOffTimer +0x34, FramesLeftToWaitForParticleToCreate +0x38, PCreationParameters +0x3C (CCountedPointer), flag bytes +0x44/+0x45.
// Shape: initialisers in declaration order with one edi zero register (VC7.1 sinks the -1 below the next zero store); the eleven
// bool:1 flags are body assignments: the full +0x44 byte folds into one `mov byte ptr [esi+44h],30h`, the three +0x45 bits into
// one `and byte ptr [esi+45h],0F8h` emitted first.
#define FABLE_RETAIL_VT_CTCDRIVERBASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCDPARTICLEEMITTER_FULL
#include "engine/CIntelligentPointer.h"
namespace NParticleEngine { class CParticleEmitter; }
template<> inline CIntelligentPointer<NParticleEngine::CParticleEmitter>::~CIntelligentPointer() {}
template<> inline CIntelligentPointer<NParticleEngine::CParticleEmitter>::CIntelligentPointer();
#pragma optimize("s", on)
template<> inline CIntelligentPointer<NParticleEngine::CParticleEmitter>::CIntelligentPointer() {}
FABLE_STATIC_ASSERT(sizeof(CIntelligentPointer<NParticleEngine::CParticleEmitter>) == 8);
#pragma optimize("", on)
#include "engine/ETCInterfaceType.h"
#include "engine/CTCDParticleEmitter.h"

CTCDParticleEmitter::CTCDParticleEmitter(CThing& parent)
    : CTCDriverBase(parent)
    , ParticleTypeID(0)
    , AttachmentFlags(0)
    , AttachmentPosIndex(0)
    , FloatOffset(0)
    , DieOffTimer(-1)
    , FramesLeftToWaitForParticleToCreate(0)
{
    WaitingForParticleToLoad = false;
    ForceParticleToLoad = false;
    IndependantObject = false;
    ParticleCreationDisabled = false;
    ResetEmitterPosition = true;
    ResetEmitterOrientation = true;
    AttachedToCamera = false;
    Moving = false;
    AttachedToThing = false;
    AlwaysUpdate = false;
    Asleep = false;
}
