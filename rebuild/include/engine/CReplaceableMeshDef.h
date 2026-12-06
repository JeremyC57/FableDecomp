#ifndef FABLE_ENGINE_CREPLACEABLEMESHDEF_H
#define FABLE_ENGINE_CREPLACEABLEMESHDEF_H
#ifdef FABLE_RETAIL_CREPLACEABLEMESHDEF_PASS22
#include "engine/CSubDefClassBase.h"
#include "engine/CEngineGraphic.h"
#include "engine/CArray.h"
namespace NGraphicAppearance { class CReplaceableMeshes {public:CArray<CEngineGraphic> Vector;}; }
#ifndef FABLE_RETAIL_CREPLACEABLEMESHDEF_VIRTUAL_DECLS
class CReplaceableMeshDef:public CSubDefClassBase {public:NGraphicAppearance::CReplaceableMeshes Meshes;};
#else
// Opt-in (wfh5 F-WN3A-1; unit 0x004E3E4C the implicit constructor + 0x004E3E6D the scalar deleting destructor): declarations only, no
// layout change. The overrides retail's vftable 0x012430BC holds in slots 18 / 19 / 20 (rebuild/manifest/rtti-vtables-full.tsv:
// Transfer 0x004EA20E, Copy 0x004E5F51, GetSizeofClass 0x004E3E69), in the
// spellings of the pure virtuals of engine/CDefClassBase.h: each overrides a base virtual, no new slot. Without them the class is
// abstract and VC7.1 cannot emit its vftable or its deleting destructor.
// The class text above is repeated here with the three declarations added (same base, same member).
class CReplaceableMeshDef:public CSubDefClassBase {public:NGraphicAppearance::CReplaceableMeshes Meshes;
public:
    virtual void Transfer(CPersistContext&);
    virtual void Copy(const CDefClassBase*);
    virtual unsigned long GetSizeofClass();
#ifdef FABLE_RETAIL_CREPLACEABLEMESHDEF_ALLOC
// Opt-in (agent DEF5, 2026-12-06, row 0x004E60D8 CReplaceableMeshDef::Alloc): the static allocator ?Alloc@CReplaceableMeshDef@@SIPAVCDefClassBase@@XZ (Ego_r.pdb + FableWin.pdb).
// Declaration only (elaborated `class`: needs no include); no layout change.
public: static class CDefClassBase* FABLE_FASTCALL Alloc();
#endif
};
#endif
FABLE_STATIC_ASSERT_AT(9, offsetof(CReplaceableMeshDef,Meshes)==0x28);
FABLE_STATIC_ASSERT_AT(10, sizeof(CReplaceableMeshDef)==0x34);
#endif
#endif
// Retail opt-in (Codex pass22): both original TPI types; native def Meshes.Vector at28,retail12-byte CArray.
