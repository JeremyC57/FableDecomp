// CTCSimpleAppearanceMorph::OnCreate() -- give the component a fresh mesh morph set and add one base-type (3) composite blend per texture replacement in the thing def's CTextureReplacementDef
// Leaf: ?OnCreate@CTCSimpleAppearanceMorph@@UAEXXZ
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007275C0, 240 bytes (plain `ret`); CTCSimpleAppearanceMorph vtable 0x012664A4 slot 4.
// Callees: operator new @ 0x00BFEA1A (the 0x18-byte morph set), CCountedPointer<CMeshMorphSet>::Reset(CMeshMorphSet*) @ 0x007222F0
// (manifest label: a propagated Reset instantiation), CDefClassBase::GetSubDef_007086f0(CDefPointer&) @ 0x007086F0 (the
// 'CTextureReplacementDef' instantiation), CEngineTextureMorphSet::AddBlend(unsigned long, const CCompositeBlendDesc&) @ 0x006CA950;
// the defs' virtual slot 1.
// Layout: CTCSimpleAppearanceMorph PMeshMorphSet (CCountedPointer<CTCAppearanceMorphBase::CMeshMorphSet>) +0x0c; retail
// CMeshMorphSet (0x18): MeshParts (12-byte CArray) +0x00, OriginalMeshTextureMorphs (vector<CEngineTextureMorph>) +0x0c;
// CThing PDef +0x70; CTextureReplacementDef Entries (8-byte {texture, replacement} records) +0x28/+0x2c; CCompositeBlendDesc
// and CRGBColour as the landed AddBlend.
// Shape: the thing def is read through a by-value CDefPointer getter (add-ref and release of the temporary, both count
// stores kept) into a raw pointer; the replacement def out pointer is released once at the end; the loop re-reads the entries and passes each blend as a frame temporary whose diffuse colour is built in
// place by the R,G,B,A-assigning CRGBColour constructor (a by-component blend constructor; opaque black, no specular).
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCAPPEARANCEMORPHBASE
#define FABLE_RETAIL_CTCAPPEARANCEMORPHBASE_MESHMORPHSET
#define FABLE_RETAIL_CENGINETEXTUREMORPHSET
#define FABLE_RETAIL_CENGINETEXTUREMORPHSET_HPORT_006CA950
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CRGBCOLOUR
#define FABLE_RETAIL_CCOMPOSITEBLENDDESC_ORIGINAL_CTOR_PASS26
#define FABLE_RETAIL_CCOMPOSITEBLENDDESC_ORIGINAL_IMPLICIT_COPY_PASS26
#define FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#include "fable_string.h"
#include "stlport/fable_map.h"
#include "engine/CCompositeBlendDesc.h"
#include "engine/CTCSimpleAppearanceMorph.h"
// HP16 item 3 (route-2 pilot, R502-2): the local CDefBase / CDefPointer / CDefOut / CDefHolder / CTextureReplacementDef / CDefClassBase
//   models and the same-TU noinline GetSubDef_007086f0 stand-in body are gone: the retail def headers (CDefPointer.h, CDefClassBase.h,
//   CTextureReplacementDef.h) and the genuine member-template body (CDefClassBase_GetSubDef.h, NOINLINE variant), so the TU's copy is
//   the real ??$GetSubDef@VCTextureReplacementDef@@@CDefClassBase@@QBE_NPAV?$CDefPointer@$$CBVCTextureReplacementDef@@@@@Z instance.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_HERO_MODIFIER_GRAPHICS_PASS29
#define FABLE_RETAIL_HERO_MODIFIER_DRAW_PASS29              // HP17 (RHP16-3): the header's signed GetNoEntries() / GetEntry(i) accessors
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_NOINLINE
#define FABLE_RETAIL_CDEFINITIONMANAGER                // the manager the template body calls (as the landed 0x0066BC10)
#define FABLE_RETAIL_CRESOURCELIST
#include "engine/CDefPointer.h"
#include "engine/CDefClassBase.h"
#include "engine/CTextureReplacementDef.h"
#include "engine/CDefClassBase_GetSubDef.h"
class CThing { public:
    unsigned char _pad00[0x70];
    CDefPointer<CDefClassBase> PDef;                    // +0x70
    CDefPointer<CDefClassBase> GetPDef() const { return PDef; }
};

void CTCSimpleAppearanceMorph::OnCreate()
{
    PMeshMorphSet.Reset(new CTCAppearanceMorphBase::CMeshMorphSet);
    CDefClassBase* thingDef = ParentThing->GetPDef().Get();
    CDefPointer<const CTextureReplacementDef> replacements;
    thingDef->GetSubDef(&replacements);
    for (long i = 0; i < replacements->GetNoEntries(); ++i) {
        const CTextureReplacementDef::CEntry& entry = replacements->GetEntry(i);
        PMeshMorphSet->OriginalMeshTextureMorphs.AddTextureMorph(entry.OriginalTexture,
            CCompositeBlendDesc(COMPOSITE_BLEND_SOLID, entry.NewTexture, CRGBColour(0, 0, 0, 255), CRGBColour(0, 0, 0, 0)));
    }
}