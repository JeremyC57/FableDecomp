// CTCPhysicsBase::ConstructFromParams(const CTCParamsBase& params) -- start both OldPosition and Position at the creation position
// Retail: Fable.exe (TLC, VC7.1) @ 0x006AF700, 54 bytes, CTCPhysicsBase vtable slot 3. No callees.
// Layout: engine/CTCPhysicsBase.h retail branch (Position +0x0c, OldPosition +0x18); the parameters are the CTCParamsPhysicsBase
//   (engine/CTCParamsPhysicsBase.h, Position +4), read through one reference (`add eax,4`).
// Shape: two whole-vector assignments from the same reference, OldPosition first (`lea edx,[ecx+18h]` copy through esi/edi,
//   then the Position copy through `add ecx,0Ch`).
// Leaf: ?ConstructFromParams@CTCPhysicsBase@@UAEXABVCTCParamsBase@@@Z
// Naming (PLAN5 agent A, B6b): was ?ConstructFromParams@CTCPhysicsBase_Methods@@QAEXABUCTCPhysicsBaseParams@@@Z on a thin derived
//   view; now the virtual member the retail branch of engine/CTCPhysicsBase.h declares (Ego_r.pdb + FableWin.pdb spelling, the one
//   CTCPhysicsStandard::ConstructFromParams 0x00723570 already binds). No header change.
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CRIGHTHANDEDSET
#define FABLE_RETAIL_CTCPHYSICSBASE
#include "rebuild_abi.h"
#include "engine/C3DVector.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CTCParamsPhysicsBase.h"

void CTCPhysicsBase::ConstructFromParams(const CTCParamsBase& params)
{
    const C3DVector& position = static_cast<const CTCParamsPhysicsBase&>(params).Position;
    OldPosition = position;
    Position = position;
}
