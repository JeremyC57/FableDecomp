// Leaf: ?UpdateBlinking@CTCCreatureExpression@@IAEXAAVCAnimateThing@@ABVCAnimateThingUpdate@@@Z
// Flags: /O2 /Oy /W3
// FableWin 0253A4F0 and Ego_r 0073F890 agree on both references and protected access.
#define FABLE_RETAIL_CREATURE_EXPRESSION_PASS33
#define FABLE_RETAIL_CTHINGCREATUREBASE_ANIMQUERY
#define FABLE_RETAIL_CTCBASE_COMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_SAMPLEBANK_WORLDSEED
#define FABLE_RETAIL_CANIMATIONENTRY_ACCESSORS
#define FABLE_RETAIL_CANIMATETHING_UPDATEANIMATION
#define FABLE_RETAIL_CANIMSET_TYPE
#define FABLE_RETAIL_CANIMSET_STRAFE_ACCESSORS_PASS24
#define FABLE_RETAIL_CTHING_PEEKWORLD_FRIEND_CREATUREACTIONBASE
#define FABLE_RETAIL_CTHINGCREATUREBASE_UPDATEANIMATION
#define FABLE_RETAIL_CANIMATETHING_REMOVE_COMBINATION_CALL_PASS24
#define FABLE_RETAIL_LOOK_HEAD_ANIM
#define FABLE_RETAIL_CANIMINIT_STRAFE_CALLED_PASS24
#define FABLE_RETAIL_CCHARSTRING_STARTSWITH
#define FABLE_RETAIL_CSYMBOLMAP
#define FABLE_RETAIL_CANIMATIONENTRY
#define FABLE_RETAIL_CANIMATIONENTRY_GETFLAGS
#define FABLE_RETAIL_CTHING_MANAGERACCESS
#define FABLE_RETAIL_CANIMATETHING_MAINANIM
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CTHING_ISDEAD_DIRECT
#define FABLE_RETAIL_CTHING_GETTC_DONOR_NAMES_PASS23
#define FABLE_RETAIL_CINTELLIGENTPOINTER_DEREFERENCE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_CTHING_MOREACCESS
#include "fable_string.h"
#include "engine/CDefClassBase.h"
#include "engine/C3DVector.h"
#include "engine/CThing.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CAnimationEntry.h"
#include "engine/CMainGameComponent.h"
#include "engine/CAnimInit.h"
#include "engine/CAnimSet.h"
#include "engine/CAnimateThing.h"
#include "engine/CTCCreatureExpression.h"
#include "engine/GFRandom.h"

void CTCCreatureExpression::UpdateBlinking(CAnimateThing& animate, const CAnimateThingUpdate&)
{
    CThingCreatureBase* creature=static_cast<CThingCreatureBase*>(&GetParentThing());
    if (GFRandom(50,PeekComponent().GetWorldSeed())==0 && !Blinking) {
        bool hasBlink=creature->AnimExists("ST_BLINK",false);
        if (hasBlink) {
            const CAnimationEntry* entry=creature->GetRandomLoadedAnimFromName("ST_BLINK",false);
            if (entry) {
                CAnimInit init(13,0,entry->BankIndex,ANIM_UPDATE_FROM_SPEED,false,entry->GetAnimateThingFlags(),101);
                animate.AddCombinationAnim(init,0,0,false,false);
                Blinking=true;
            }
        }
    }
    if (Blinking) {
        CAnimSet* blink=animate.GetFirstCombinationAnimFromType(13);
        if (blink) {
            if (!blink->Finished) return;
            animate.RemoveCombinationAnim(blink);
        }
        Blinking=false;
    }
}
