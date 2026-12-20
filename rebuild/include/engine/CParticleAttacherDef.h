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
#ifdef FABLE_RETAIL_CPARTICLEATTACHMENTINFO_CTOR
    // Opt-in (LF18_PTRAITS_2, rows 0x004E9CE8 / 0x004E9D71 / 0x004E9F20): declaration-and-body of the user default ctor, no layout change.
    // FableWin.pdb ??0CParticleAttachmentInfo@NParticleAttachment@@QAE@XZ (0x01BFFB98); inline in retail: the CPersistTraits DefaultVal of
    // 0x004E9CE8 / 0x004E9D71 and resize(n)'s _Tp() temporary in 0x004E9F20 store 0, -1 (CDefString), 0.0f and false
    // (`and [ebp-10h],0 ; fldz ; or [ebp-0Ch],-1 ; fstp [ebp-8] ; ... mov byte [ebp-4],0`).
    CParticleAttachmentInfo() : ParticleIndex(0), GenerationCutoffDistance(0.0f), DummyObject(false) {}
#endif
};
}
FABLE_STATIC_ASSERT_AT(22, sizeof(NParticleAttachment::CParticleAttachmentInfo) == 0x10);   // pinned at its pre-opt-in line (LF18_PTRAITS_2)
class CParticleAttacherDef : public CSubDefClassBase {
public:
    std::vector<NParticleAttachment::CParticleAttachmentInfo> ParticlesToAttach;   // +0x28
#ifdef FABLE_RETAIL_CPARTICLEATTACHERDEF_VIRTUAL_DECLS
    // Opt-in (wfh5 F-WH4-DEFS-5; unit 0x004E0B9C the implicit constructor + 0x004E2B10 the scalar deleting destructor): declarations only, no
    // layout change. The overrides retail's vftable 0x01242364 holds in slots 18 / 19 / 20 (rebuild/manifest/rtti-vtables-full.tsv:
    // Transfer 0x004E9CAA, Copy 0x004E299B, GetSizeofClass 0x004E0BB9), in the
    // spellings of the pure virtuals of engine/CDefClassBase.h: each overrides a base virtual, no new slot. Without them the class is
    // abstract and VC7.1 cannot emit its vftable or its deleting destructor.
public:
    virtual void Transfer(CPersistContext&);
    virtual void Copy(const CDefClassBase*);
    virtual unsigned long GetSizeofClass();
#endif
#ifdef FABLE_RETAIL_CPARTICLEATTACHERDEF_ALLOC
// Opt-in (agent DEF5, 2026-12-06, row 0x004E2AFA CParticleAttacherDef::Alloc): the static allocator ?Alloc@CParticleAttacherDef@@SIPAVCDefClassBase@@XZ (Ego_r.pdb + FableWin.pdb).
// Declaration only (elaborated `class`: needs no include); no layout change.
public: static class CDefClassBase* FABLE_FASTCALL Alloc();
#endif
};
FABLE_STATIC_ASSERT_AT(27, offsetof(CParticleAttacherDef, ParticlesToAttach) == 0x28);
FABLE_STATIC_ASSERT_AT(28, sizeof(CParticleAttacherDef) == 0x34);
#endif // FABLE_ENGINE_CPARTICLEATTACHERDEF_RETAIL_H
