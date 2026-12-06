// CAIStateGroup_OpinionReactionRoot::HeroImitationPlayIsRunnable() -- the hero-imitation play reaction runs only for a child:
//   GetCreature().GetCreatureType() == HUMAN_CHILD
// Leaf: ?HeroImitationPlayIsRunnable@CAIStateGroup_OpinionReactionRoot@@AAE_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00982DD0, 18 bytes: mov eax,[ecx+4] (PBrain) ; mov ecx,[eax+18h] (Creature) ;
//   call CThingCreatureBase::GetCreatureType 0x00662000 ; dec eax ; neg eax ; sbb eax,eax ; inc eax (eax == 1) ; ret
// Identity: Ego_r.pdb + FableWin.pdb ?HeroImitationPlayIsRunnable@CAIStateGroup_OpinionReactionRoot@@AAE_NXZ (private bool, thiscall); its
//   address is in the Behaviours table (row 0x01221D20). Callee: the landed row 0x00662000
//   ?GetCreatureType@CThingCreatureBase@@QBE?AW4ECreatureType@@XZ; 1 is HUMAN_CHILD in engine/ECreatureType.h.
// Model: engine/CAIStateGroup_OpinionReactionRoot.h (_WIFEUPDATE, add-only opt-in _BEHAVIOURHANDLERS, agent BEH2); GetCreature() from
//   engine/CAIStateGroupBase.h _GETCREATURE (inline PBrain->GetCreature()), preamble after the landed sibling 0x00986210.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGCREATUREBASE_CREATURETYPE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUP_OPINIONREACTIONROOT_WIFEUPDATE
#define FABLE_RETAIL_CAISTATEGROUP_OPINIONREACTIONROOT_THINGREACTINGTO
#define FABLE_RETAIL_CAISTATEGROUP_OPINIONREACTIONROOT_BEHAVIOURHANDLERS
#include "fable_compiler.h"
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/ETCInterfaceType.h"
#include "engine/C3DVector.h"
#include "engine/CThing.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingAICreature.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/CAIStateGroup_OpinionReactionRoot.h"
bool CAIStateGroup_OpinionReactionRoot::HeroImitationPlayIsRunnable()
{
    return GetCreature().GetCreatureType() == HUMAN_CHILD;
}