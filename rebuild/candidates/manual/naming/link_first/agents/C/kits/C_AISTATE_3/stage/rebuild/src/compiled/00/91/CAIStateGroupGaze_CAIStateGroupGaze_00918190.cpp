// CAIStateGroup_Gaze::CAIStateGroup_Gaze() -- default constructor: base chain, the gaze-marker pointer, the running parameters and the two marker definition indices
// Leaf: ??0CAIStateGroup_Gaze@@QAE@XZ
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
// Class (account C, 2026-12-27): on engine/CAIStateGroup_Gaze.h; the class table 0x0128FDEC has all 16 slots of Fable.exe, the base's table 0x01288C60 all 14. Before, a local model with two virtual functions.
//   Fable.exe built the base's deleting destructor 0x008FD29B for size (28 bytes) and this constructor for speed, so the base class stands under the size option and the constructor does not.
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
#pragma optimize("s", on)   // the base class: Fable.exe has its deleting destructor 0x008FD29B once, 28 bytes, built for size
#include "engine/CAIStateGroupBase.h"
#pragma optimize("s", on)
namespace {
// Fidelity: scaffolding, not retail; unused: the same class as in the unit of 0x008FD255, so that the compiler writes the base's deleting destructor with a call of 0x008FD288, as Fable.exe has it
class __declspec(novtable) CAIStateGroupBaseScaffold : public CAIStateGroupBase { public: CAIStateGroupBaseScaffold(); };
#pragma inline_depth(0)
CAIStateGroupBaseScaffold::CAIStateGroupBaseScaffold() { }
#pragma inline_depth()
}
#pragma optimize("", on)
#include "engine/CAIStateGroup_Gaze.h"
namespace {
// Fidelity: scaffolding, not retail; unused: a call of the destructor, so that the deleting destructor has the base's destructor expanded, as Fable.exe has it (0x00918EEB..0x00918EF9)
void DestroyGaze(CAIStateGroup_Gaze* p) { p->CAIStateGroup_Gaze::~CAIStateGroup_Gaze(); }
}

CAIStateGroup_Gaze::CAIStateGroup_Gaze()
    : ChanceOfRunning(0.05f)
    , MinJourneyForRunning(8.0f)
    , PrimaryMarkerDef(CGameDefinitionManager::Get().GetDefGlobalIndexFromName("GAZE_OUT_OF_BUILDING_MARKER"))
    , SecondaryMarkerDef(CGameDefinitionManager::Get().GetDefGlobalIndexFromName("GAZE_AT_WORK_MARKER"))
{
}
