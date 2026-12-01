#ifndef FABLE_ENGINE_CREPLACEABLEMESHDEF_H
#define FABLE_ENGINE_CREPLACEABLEMESHDEF_H
#ifdef FABLE_RETAIL_CREPLACEABLEMESHDEF_PASS22
#include "engine/CSubDefClassBase.h"
#include "engine/CEngineGraphic.h"
#include "engine/CArray.h"
namespace NGraphicAppearance { class CReplaceableMeshes {public:CArray<CEngineGraphic> Vector;}; }
class CPersistContext;
class CReplaceableMeshDef:public CSubDefClassBase {public:NGraphicAppearance::CReplaceableMeshes Meshes;
#ifdef FABLE_RETAIL_CREPLACEABLEMESHDEF_VIRTUAL_DECLS
    // Opt-in (wfn3 F-B1-4, row 0x004E3E6D the scalar deleting destructor): declarations only, no layout change. The overrides retail's
    // vftable 0x012430BC holds in slots 18-20 (rtti-vtables-full.tsv), in the base-class spellings; without them the class is abstract
    // and VC7.1 cannot emit its vftable / deleting destructor.
public:
    virtual void Transfer(CPersistContext&);
    virtual void Copy(const CDefClassBase*);
    virtual unsigned long GetSizeofClass();
#endif
};
FABLE_STATIC_ASSERT(offsetof(CReplaceableMeshDef,Meshes)==0x28);
FABLE_STATIC_ASSERT(sizeof(CReplaceableMeshDef)==0x34);
#endif
#endif
// Retail opt-in (Codex pass22): both original TPI types; native def Meshes.Vector at28,retail12-byte CArray.
