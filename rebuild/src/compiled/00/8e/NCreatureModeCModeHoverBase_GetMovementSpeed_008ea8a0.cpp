// 008ea8a0 NCreatureMode::CModeHoverBase::GetMovementSpeed -- choose the matching hover movement speed
// Leaf: ?GetMovementSpeed@CModeHoverBase@NCreatureMode@@UBEMABVC3DVector@@0W4EMovementType@@@Z
// Plan phase 4 (2026-11-05), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Flags:
// Re-port (agent DEF65, run hover3; PRIORITY beh71): the row-local CModeBase / CModeHoverBase / C2DVector / STLport models replaced by the shared
//   engine/NCreatureMode_CModeHoverBase.h (add-only opt-in FABLE_RETAIL_CMODEHOVERBASE_HOVERSTATE_PREDICATES: the nested predicates, GetBestHoverState),
//   engine/C2DVector.h and stlport/fable_algorithm.h (find_if; the random-access __find_if declared only). Same bytes.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CMODEBASE_VIRTUALS
#define FABLE_RETAIL_STLP_FIND_IF_INPUT
#define FABLE_RETAIL_STLP_FIND_IF_RANDOM_ACCESS
#define FABLE_RETAIL_CMODEHOVERBASE_HOVERSTATE_PREDICATES
#include "rebuild_abi.h"
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CTCCreatureModeManager.h"
#include "stlport/fable_algorithm.h"
#include "engine/C3DVector.h"
#include "engine/C2DVector.h"
#include "engine/EAnimUpdateMode.h"
#include "engine/NCreatureMode_CModeHoverBase.h"
namespace NCreatureMode {
float CModeHoverBase::GetMovementSpeed(const C3DVector& direction,const C3DVector& facing,EMovementType type)const {
    C3DVector side(facing.Y,-facing.X,0.0f);
    C2DVector movement(side.Dot(direction),facing.Dot(direction));
    const CHoverState* found=std::find_if(HoverStates.begin(),HoverStates.end(),CIsValidHoverStateForMovementType(movement,type));
    return found==HoverStates.end()?0.0f:found->MovementSpeed;
}
}
