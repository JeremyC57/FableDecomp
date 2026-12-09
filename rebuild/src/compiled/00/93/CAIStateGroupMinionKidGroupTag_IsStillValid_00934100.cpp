// CAIStateGroup_MinionKidGroupTag::IsStillValid() const  @ 0x00934100 -- the tag group still has a tagger
// Leaf: ?IsStillValid@CAIStateGroup_MinionKidGroupTag@@UBE_NXZ
// disasm:
//   mov ecx,[ecx+0x18]; test ecx,ecx; je false; call 0x8138e0;
//   test eax,eax; je false; mov eax,1; ret; false: xor eax,eax; ret
// Respell (agent BEH60, 2026-12-07): was ?IsStillValid@CAIStateGroup_MinionKidGroupTag_Methods@@QAEHXZ (made-up stand-in class, int); the PDB spelling
//   (Ego_r + FableWin) ?IsStillValid@CAIStateGroup_MinionKidGroupTag@@UBE_NXZ at retail vftable 0x0128B35C slot 5. The row moves from the flat header
//   to its retail branch (FABLE_RETAIL_CAISTATEGROUP_MINIONKIDGROUPTAG over the polymorphic CAIStateGroupBase with _MEMBERS) and the add-only opt-in
//   FABLE_RETAIL_CAISTATEGROUP_MINIONKIDGROUPTAG_VIRTUAL_MODEL (public virtual const IsStillValid).
// Shape: the int-valued `&&` returned directly (mov eax,1 / xor eax,eax), as the landed 0x00931200 / 0x00692EC0; an if / return true form gives mov al,1.
// Header port (agent DEF70, 2026-12-09, run tag2): CTCCreatureGroupTag is the shared engine/CTCCreatureGroupTag.h class (FABLE_RETAIL_KID_EVADE_PASS23
//   branch; was a row-local one-member class). The define set of the landed sibling EvadeTarget 0x00934410. Self and bytes unchanged.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_C2DVECTOR_FROM3D
#define FABLE_RETAIL_C2DVECTOR_SQUAREDMAGNITUDE_YX
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTCBOASTINGCROWDCONTROL
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTION_PLAYANIMATION
#define FABLE_RETAIL_CCREATUREACTION_PLAYANIMATION_IMPLICIT_DTOR
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_AIACTIONS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE_PERFORMACTION
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_CREATURE_REFERENCE
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_WORLD
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CAISTATEGROUP_MINIONKIDGROUPTAG
#define FABLE_RETAIL_CAISTATEGROUP_MINIONKIDGROUPTAG_ONREPLACE
#define FABLE_RETAIL_CAISTATEGROUP_MINIONKIDGROUPTAG_VIRTUAL_MODEL
#define FABLE_RETAIL_KID_EVADE_PASS23
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEALACTIONS
#define FABLE_RETAIL_CAISTATEGROUPBASE_MOVETOPOSPROXIMITY
#define FABLE_RETAIL_CAISTATEGROUPBASE_PERFORMACTIONONCE
#define FABLE_RETAIL_CSOUNDPAIR_ORIGINAL_CTORS
#include "fable_string.h"
#include "engine/fable_ai_action_enums.h"
#include "engine/C3DVector.h"
#include "engine/C2DVector.h"
#include "engine/CThing.h"
#include "engine/CTCBase.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CThingPhysical.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingAICreature.h"
#include "engine/CSoundPair.h"
#include "engine/CCreatureAction_PlayAnimation.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/CMainGameComponent.h"
#include "engine/CWorld.h"
#include "engine/CTCCreatureGroup.h"
#include "engine/CAIStateGroup_MinionKidGroupTag.h"

#include "engine/CTCCreatureGroupTag.h"

bool CAIStateGroup_MinionKidGroupTag::IsStillValid() const
{
    return PTCGroupTag && PTCGroupTag->GetTagger();
}
