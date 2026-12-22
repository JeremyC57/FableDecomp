// CTCSmokeGenerator::CreatePositions() -- once the owner's graphic appearance has its resources, collect the focus_chimney_01..09 helper points as smoke generation positions (stopping at the first missing one), then take the generation distance from the smoke def and mark the positions created
// Leaf: ?CreatePositions@CTCSmokeGenerator@@IAEXXZ
// Retail: Fable.exe @ 0x00722590, 432 bytes (plain `ret`).
// Callees: LowerBound 0x004365B0 (const overload), CTCGraphicAppearance::IsResourcesLoaded 0x004BE3E0 / GetHelperPoint 0x004C0560,
//   CCharString() 0x0099E4B0 / (const char*, long) 0x0099EBF0 / ~ 0x0099EAE0, operator+ 0x0099F570 (__fastcall),
//   CCharString::Sprintf 0x0099F1F0 (__cdecl varargs), CBaseIntelligentPointer ctor 0x00A01B10 / SetPItem 0x00A01B90 /
//   dtor 0x00A01C10 (CIntelligentPointer<CThing> vtable 0x01238C6C), vector<CGenerationPos>::push_back 0x00723270,
//   CDefClassBase::GetSubDef<CSmokeGeneratorDef> 0x00722D30; def release slot 1.
// Layout: Ego_r.pdb CTCSmokeGenerator with the retail 12-byte vector: GenerationDistance +0x0c, GenerationPositions +0x10,
//   PositionsCreated +0x1c; CGenerationPos {C3DVector, CIntelligentPointer<CThing>} 0x14 bytes; CThing TC bitset +0x20
//   (0x5b = +0x28 bit 27), interface map +0x44, def class +0x70; the smoke def's distance +0x28.
// Model: the shared engine headers with their opt-ins.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_PUSHBACK_OUTOFLINE
#define FABLE_RETAIL_CSMOKEGENERATORDEF_SUBDEF
#define FABLE_RETAIL_CTCSMOKEGENERATOR_GENERATIONPOS_CTOR
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_FOCAL
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_HELPERNAMES
#define FABLE_RETAIL_CCHARSTRING_SPRINTF
#define FABLE_RETAIL_CCHARSTRING_CONCAT_STRING
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/_quarantine/CSmokeGeneratorDef.h"
#include "engine/CDefinitionManager.h"
#include "engine/C3DVector.h"
#include "engine/NGraphicAppearance_CTCGraphicAppearance.h"
#include "engine/CTCSmokeGenerator.h"

extern const CCharString CHIMNEY_FOCUS_START_NAME;

void CTCSmokeGenerator::CreatePositions()
{
    const NGraphicAppearance::CTCGraphicAppearance* appearance;
    if (!GetParentThing().PeekTC(TCI_GRAPHIC_APPEARANCE_NEW, &appearance) || !appearance->IsResourcesLoaded(true))
        return;
    for (long i = 1; i < 10; ++i) {
        CCharString prefix = CCharString("") + CHIMNEY_FOCUS_START_NAME;
        CCharString number;
        if (i < 10)
            number.Sprintf("0%d", i);
        else
            number.Sprintf("%d", i);
        CCharString helper_name = prefix + number;
        C3DVector position;
        if (!appearance->GetHelperPoint(helper_name, 0, 0, position, 1.0f))
            break;
        GenerationPositions.push_back(CGenerationPos(position, 0));
    }
    CDefPointer<const CSmokeGeneratorDef> def;
    GetParentThing().PeekBaseDef().GetSubDef(&def);
    GenerationDistance = def->GenerationDistance;
    PositionsCreated = true;
}
