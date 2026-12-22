// Leaf: ?CreatePositions@CTCSmokeGenerator@@IAEXXZ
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
