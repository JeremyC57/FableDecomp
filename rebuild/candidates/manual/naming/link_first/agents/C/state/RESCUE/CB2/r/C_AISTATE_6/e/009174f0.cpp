// Leaf: ?IsRunnable@CAIStateGroup_CleanWork@@MAE_NXZ
// CAIStateGroup_CleanWork::IsRunnable()
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009174F0, length 37 bytes (+ int3 padding).
// Callees: virtual slot 14 (+0x38) GetBuilding (rtti-vtables: 0x01289AEC slot 14 ->
// 0x00917DB0 "CAIStateGroup_CleanWork::GetBuilding"), GFGetFrameCount @ 0x0049D870 (reads the
// frame counter global; __fastcall, no arguments).
// Runnable when the work building exists and the current frame is past the stored frame at
// +0x18. The result is materialised as `mov eax,1` / `xor eax,eax` (a long, not a bool) --
// the PDB prototype says bool, but a bool would be `mov al,1`; an int-typed `&&` expression
// returned through a bool conversion reproduces it.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUP_CLEAN_CTOR
#define FABLE_RETAIL_CWORLD
#include "fable_compiler.h"
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/fable_ai_action_enums.h"
#include "engine/C3DVector.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CTCBase.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingAICreature.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/CWorld.h"
#include "engine/CAIStateGroup_CleanWork.h"

bool CAIStateGroup_CleanWork::IsRunnable()
{
    return GetBuilding() != 0 && CWorld::GetFrame() > FrameToClean;
}
