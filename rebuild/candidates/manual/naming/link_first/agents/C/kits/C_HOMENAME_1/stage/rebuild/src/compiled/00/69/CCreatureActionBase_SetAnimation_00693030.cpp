// CCreatureActionBase::SetAnimation(const CAnimationEntry&, float, float) -- take a copy of the entry, set the times of the action by it and begin to load it
// Leaf: ?SetAnimation@CCreatureActionBase@@IAEXABVCAnimationEntry@@MM@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00693030. Name: FableWin.pdb and Ego_r.pdb.
#define FABLE_RETAIL_CCOUNTEDPOINTER_RESET_DECL_ONLY
#define FABLE_RETAIL_CCREATUREACTIONBASE_SETANIMATION
#define FABLE_RETAIL_CANIMATIONENTRY_BLENDTIMES
#define FABLE_RETAIL_CTHINGCREATUREBASE_ACTIONQUERY
#define FABLE_RETAIL_CTHINGCREATUREBASE_ANIMDURATION
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_C3DANIMATIONINFO_LOADING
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
#include "engine/CMainGameComponent.h"
#include "engine/CAnimationEntry.h"
void CCreatureActionBase::SetAnimation(const CAnimationEntry& animation, float duration, float actionFraction)
{
    long fps = CMainGameComponent::GetConstantFPS();
    PAnimEntry.Reset(new CAnimationEntry(animation));
    AnimDelayTime = PAnimEntry->GetDelayTime();
    if (duration < 0.0f)
        TotalTime = (long)(PCreature->GetAnimDuration(animation.BankIndex) * fps);
    else
        TotalTime = (long)(fps * duration);
    ActionTime = (long)(TotalTime * actionFraction);
    ActionTime += GetAnimDelayTime();
    TotalTime += GetAnimDelayTime();
    PCreature->PeekWorld().PeekMeshBank()->PeekAnimation(PAnimEntry->BankIndex)->BeginLoading(false);
    if (TotalTime < 1)
        TotalTime = 1;
    if (ActionTime < 0)
        ActionTime = 0;
}
