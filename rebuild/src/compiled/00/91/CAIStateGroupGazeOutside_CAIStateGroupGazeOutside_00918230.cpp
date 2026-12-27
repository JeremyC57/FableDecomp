// CAIStateGroup_GazeOutside::CAIStateGroup_GazeOutside() -- initialise gaze movement settings and marker definitions.
// Leaf: ??0CAIStateGroup_GazeOutside@@QAE@XZ
// Identity: proven; own RTTI 0128FE34 and exact PDB default ctor; actual base CAIStateGroup_Gaze ctor; Chance/MinJourney+28/+32 and Primary/SecondaryMarkerDef+40/+44 from PDB; own primary literal GAZE_OUT_OF_BUILDING_MARKER, secondary GAZE_OUT_OF_BUILDING_MARKER; real CGameDefinitionManager::Get0044C6B0 and CDefinitionManager::GetDefGlobalIndexFromName009AD410 exact PDB const API.
// Signature audit: original CCharString(const char*,long) uses PDB ??0CCharString@@QAE@PBDJ@Z; old int/H alias removed, actual test constructor corrected too.
// Class (account C, 2026-12-27): on engine/CAIStateGroup_GazeOutside.h; the class table 0x0128FE34 has all slots of Fable.exe. Before, a local model with fewer virtual functions.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CAISTATEGROUP_GAZE
#define FABLE_RETAIL_CAISTATEGROUP_GAZE_UPDATE
#define FABLE_RETAIL_CAISTATEGROUP_GAZE_RTTI_DECLS
#define FABLE_RETAIL_CAISTATEGROUP_GAZE_CTOR_DECL
#define FABLE_RETAIL_CAISTATEGROUP_GAZEOUTSIDE_VIRTUAL_MODEL
#define FABLE_RETAIL_CAISTATEGROUP_GAZEOUTSIDE_ALLOC_DECLS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#include "fable_string.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CAIStateGroup_GazeOutside.h"

CAIStateGroup_GazeOutside::CAIStateGroup_GazeOutside()
{
    ChanceOfRunning = 0.3f;
    MinJourneyForRunning = 10.0f;
    PrimaryMarkerDef = CGameDefinitionManager::Get().GetDefGlobalIndexFromName("GAZE_OUT_OF_BUILDING_MARKER");
    SecondaryMarkerDef = CGameDefinitionManager::Get().GetDefGlobalIndexFromName("GAZE_OUT_OF_BUILDING_MARKER");
}
