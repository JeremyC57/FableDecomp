// CAIStateGroup_Gaze::CAIStateGroup_Gaze() -- default constructor: base chain, the gaze-marker pointer, the running parameters and the two marker definition indices
// Leaf: ??0CAIStateGroup_Gaze
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00918190, length 156 bytes (+ int3 padding).
// Callees: CBaseClass::CBaseClass @ 0x0099A2D0 (the root, out of line), CCharString::CCharString() @ 0x0099E4B0 (Name at +0xc),
// CBaseIntelligentPointer::CBaseIntelligentPointer @ 0x00A01B10, CCharString::CCharString(const char*, long) @ 0x0099EBF0
// / ~CCharString @ 0x0099EAE0 on "GAZE_OUT_OF_BUILDING_MARKER" @ 0x01266DBC and "GAZE_AT_WORK_MARKER" @ 0x0128FDD4,
// CGameDefinitionManager::Get @ 0x0044C6B0 (static __fastcall), CDefinitionManager::GetDefGlobalIndexFromName
// @ 0x009AD410.
// Shape: the inline CAIStateGroupBase constructor (its vtable 0x01288C60, then the Name member's default constructor;
// the other base fields are left alone), the Gaze vtable 0x0128FDEC, the GazeMarker CIntelligentPointer member
// (inline default constructor: base ctor, vtable 0x0127B4D8), ChanceOfRunning = 0.05f and MinJourneyForRunning = 8.0f
// as immediates, then PrimaryMarkerDef / SecondaryMarkerDef from `Get().GetDefGlobalIndexFromName("...")` -- each
// name an implicit-conversion CCharString temporary re-addressed with `lea` and destroyed right after the store.
// MaxDistanceForCreaturesToLookAt (+0x24) is not initialised here.
// Model: local (engine/CAIStateGroup_Gaze.h flattens the base; member names from it).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_IMPLICIT_CTOR
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CAISTATEGROUP_GAZE
#define FABLE_RETAIL_CAISTATEGROUP_GAZE_UPDATE
#define FABLE_RETAIL_CAISTATEGROUP_GAZE_RTTI_DECLS
#define FABLE_RETAIL_CAISTATEGROUP_GAZE_CTOR_DECL
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#include "fable_string.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CGameDefinitionManager.h"
#pragma optimize("s", on)
#include "engine/CAIStateGroupBase.h"
#pragma optimize("s", on)
namespace {
class __declspec(novtable) CAIStateGroupBaseScaffold : public CAIStateGroupBase { public: CAIStateGroupBaseScaffold(); };
#pragma inline_depth(0)
CAIStateGroupBaseScaffold::CAIStateGroupBaseScaffold() { }
#pragma inline_depth()
}
#pragma optimize("", on)
#include "engine/CIntelligentPointer.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CAIStateGroup_Gaze.h"
namespace { void DestroyGaze(CAIStateGroup_Gaze* p) { p->CAIStateGroup_Gaze::~CAIStateGroup_Gaze(); } }

CAIStateGroup_Gaze::CAIStateGroup_Gaze()
    : ChanceOfRunning(0.05f)
    , MinJourneyForRunning(8.0f)
    , PrimaryMarkerDef(CGameDefinitionManager::Get().GetDefGlobalIndexFromName("GAZE_OUT_OF_BUILDING_MARKER"))
    , SecondaryMarkerDef(CGameDefinitionManager::Get().GetDefGlobalIndexFromName("GAZE_AT_WORK_MARKER"))
{
}
