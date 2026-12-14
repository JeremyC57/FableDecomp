// Leaf: ?InitialiseActionMovement@CCreatureActionBase@@MAEXXZ
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_MOREACCESS
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGPLAYERCREATURE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTHING_PEEKWORLD_FRIEND_CREATUREACTIONBASE
#define FABLE_RETAIL_CTHINGCREATUREBASE_ANIMMOVEMENTVECTOR_PASS33
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_MESH_BANK
#define FABLE_RETAIL_CWORLD_PEEKMESHBANK
#define FABLE_RETAIL_CRESOURCE_RESOURCELIST
#define FABLE_RETAIL_CMESHDATABANKENTRY
#define FABLE_RETAIL_CMESHDATABANK_BASES
#define FABLE_RETAIL_CMESHDATABANK_PEEKANIMATION
#define FABLE_RETAIL_CBANKFILE_ENTRYQUERY
#define FABLE_RETAIL_CBANKFILE_ENTRYSYMBOL
#define FABLE_RETAIL_C3DANIMATIONINFO
#define FABLE_RETAIL_PRIMITIVE_STAT_NAMES
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CWorld.h"
#include "engine/CMeshDataBank.h"
#include "engine/C3DAnimationInfo.h"

void CCreatureActionBase::InitialiseActionMovement()
{
    long animation = GetAnimationIndex();
    long delay = GetAnimDelayTime();
    long frames = TotalTime - StartFrame - delay;
    C3DVector movement = PCreature->GetAnimMovementVector(animation);
    if (frames) {
        float inverse = 1.0f / frames;
        AnimMovementStep = movement * inverse;
        return;
    }
    long diagnostic = GetAnimationIndex();
    const CMeshDataBank* bank = PCreature->PeekWorld().PeekMeshBank();
    const C3DAnimationInfo* info = bank->PeekAnimation(diagnostic);
    CCharString name = info ? info->GetName() : CCharString("UNKNOWN", -1);
    AnimMovementStep.X = AnimMovementStep.Y = AnimMovementStep.Z = 0.0f;
}
