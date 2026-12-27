// CAIStateGroup_GazeAtHome::CAIStateGroup_GazeAtHome() -- CAIStateGroup_Gaze(), this vtable, then the base's
// ChanceOfRunning = 0.05f and MinJourneyForRunning = 10.0f.
// Leaf: ??0CAIStateGroup_GazeAtHome@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009182B0, length 32 bytes.
// Callees: CAIStateGroup_Gaze::CAIStateGroup_Gaze @ 0x00918190. Vtable 0x0128FE7C = CAIStateGroup_GazeAtHome
// (rtti-vtables.tsv); the manifest label "CCarriedReadableDef" is propagated and rejected.
// PDB CAIStateGroup_Gaze (sizeof 0x30): +0x14 GazeMarker, +0x1C float ChanceOfRunning, +0x20 float
// MinJourneyForRunning, +0x24 MaxDistanceForCreaturesToLookAt, +0x28/+0x2C marker defs. The two floats are
// base members assigned in the derived body (immediate dword stores after the vtable store).
// Class (account C, 2026-12-27): on engine/CAIStateGroup_GazeAtHome.h; the class table 0x0128FE7C has all slots of Fable.exe. Before, a local model with fewer virtual functions.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CAISTATEGROUP_GAZE
#define FABLE_RETAIL_CAISTATEGROUP_GAZE_UPDATE
#define FABLE_RETAIL_CAISTATEGROUP_GAZE_RTTI_DECLS
#define FABLE_RETAIL_CAISTATEGROUP_GAZE_CTOR_DECL
#define FABLE_RETAIL_CAISTATEGROUP_GAZEATHOME_VIRTUAL_MODEL
#define FABLE_RETAIL_CAISTATEGROUP_GAZEATHOME_ALLOC_DECLS
#include "fable_string.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CAIStateGroup_GazeAtHome.h"

CAIStateGroup_GazeAtHome::CAIStateGroup_GazeAtHome()
{
    ChanceOfRunning = 0.05f;
    MinJourneyForRunning = 10.0f;
}
