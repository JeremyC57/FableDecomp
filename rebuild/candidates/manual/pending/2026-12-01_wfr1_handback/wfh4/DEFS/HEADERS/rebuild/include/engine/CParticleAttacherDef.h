#ifndef FABLE_ENGINE_CPARTICLEATTACHERDEF_RETAIL_H
#define FABLE_ENGINE_CPARTICLEATTACHERDEF_RETAIL_H
// New header (wfh4 WH4B-DEFS, F-WB1-DEFS, 2026-12-01; text from wfb1 WFB1P1; row 0x004E2B2C (frees ParticlesToAttach +0x28; no element destructor loop: the element is trivially destructible)). Only the generated pad model engine/_quarantine/CParticleAttacherDef.h
// existed (guard FABLE_ENGINE_CPARTICLEATTACHERDEF_H, not reused; base flattened into pads). RTTI .?AVCParticleAttacherDef@@ : CSubDefClassBase : CDefClassBase :
// CDefPointeeBase : CResource, vtable 0x01242364. Members: Ego_r.pdb names / order (struct_layouts_egor.tsv, sizeof 56) at the retail
// offsets (packed 0x25-byte def base, 12-byte STLport containers): sizeof 0x34. No destructor is declared: retail's is the implicit one
// (it stores no CParticleAttacherDef vftable). Needs FABLE_RETAIL_DEF_CLASS_BASE. Needs FABLE_RETAIL_CDEFSTRINGTABLE / FABLE_RETAIL_CCHARSTRING for CDefString.
#include <stddef.h>
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/CDefString.h"
#include "engine/CSubDefClassBase.h"
namespace NParticleAttachment {
class CParticleAttachmentInfo {                                           // Ego_r.pdb NParticleAttachment::CParticleAttachmentInfo, 16 bytes
public:
    long ParticleIndex;                                                 // +0x00
    CDefString AttachmentObjectName;                                    // +0x04
    float GenerationCutoffDistance;                                     // +0x08
    bool DummyObject;                                                   // +0x0c
};
}
FABLE_STATIC_ASSERT(sizeof(NParticleAttachment::CParticleAttachmentInfo) == 0x10);
class CParticleAttacherDef : public CSubDefClassBase {
public:
    std::vector<NParticleAttachment::CParticleAttachmentInfo> ParticlesToAttach;   // +0x28
};
FABLE_STATIC_ASSERT(offsetof(CParticleAttacherDef, ParticlesToAttach) == 0x28);
FABLE_STATIC_ASSERT(sizeof(CParticleAttacherDef) == 0x34);
#endif // FABLE_ENGINE_CPARTICLEATTACHERDEF_RETAIL_H
