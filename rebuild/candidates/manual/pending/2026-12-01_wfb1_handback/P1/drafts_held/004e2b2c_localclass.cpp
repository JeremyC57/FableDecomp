// CParticleAttacherDef::~CParticleAttacherDef() -- the compiler-generated destructor: release ParticlesToAttach (+0x28), the STLport vector<NParticleAttachment::CParticleAttachmentInfo>, then the inline base chain down to
//   CDefPointeeBase (its vftable store is the only one left) and the out-of-line ~CResource 0x009FC550 as the tail jump
// Leaf: ??1CParticleAttacherDef@@UAE@XZ
#pragma optimize("s",on)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004E2B2C, thiscall; size-optimised def TU (`pop ecx` after free).
// Identity: its only caller is the scalar deleting destructor 0x004E2B10 in slot 0 of vtable 0x01242364, RTTI .?AVCParticleAttacherDef@@ :
//   CSubDefClassBase : CDefClassBase : CDefPointeeBase : CResource; FableWin.pdb ??1CParticleAttacherDef@@UAE@XZ.
// Callees: free 0x00BFEA14 (the STLport malloc allocator), ??_7CDefPointeeBase@@6B@ (the inline ~CDefPointeeBase's vftable store),
//   CResource::~CResource 0x009FC550.
// Layout: Ego_r.pdb CParticleAttacherDef members at the retail offsets (packed 0x25-byte def base, 12-byte STLport containers). No engine header
//   models CParticleAttacherDef (engine/_quarantine/CParticleAttacherDef.h is a generated pad model with the base flattened: it has no base class to destroy),
//   so it is declared here on the shared engine/CSubDefClassBase.h model (the landed CBrainDef 0x00459ABE form).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCHARSTRING
#include <stddef.h>
#include "fable_string.h"
#include "engine/CSubDefClassBase.h"
#include "engine/CDefString.h"
#include "stlport/fable_containers.h"

namespace NParticleAttachment {
class CParticleAttachmentInfo { public:                       // Ego_r.pdb NParticleAttachment::CParticleAttachmentInfo (16 bytes); no engine header
    long ParticleIndex;                                       // +0x00
    CDefString AttachmentObjectName;                          // +0x04
    float GenerationCutoffDistance;                           // +0x08
    bool DummyObject;                                         // +0x0C
};
}
class CParticleAttacherDef : public CSubDefClassBase {        // Ego_r.pdb CParticleAttacherDef (retail 0x34: the STLport vector is 12 bytes)
public:
    std::vector<NParticleAttachment::CParticleAttachmentInfo> ParticlesToAttach;   // +0x28
};
FABLE_STATIC_ASSERT(offsetof(CParticleAttacherDef, ParticlesToAttach) == 0x28);
FABLE_STATIC_ASSERT(sizeof(CParticleAttacherDef) == 0x34);

// Emission harness (not a retail function): the class declares no destructor (retail's stores no vtable of its own); a qualified
// call makes VC7.1 emit the implicit destructor's COMDAT, as the deleting destructor's call does in retail.
void DestroyCParticleAttacherDef(CParticleAttacherDef* def)
{
    def->CParticleAttacherDef::~CParticleAttacherDef();
}
