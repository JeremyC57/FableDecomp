// CAIStateGroup_WhisperRetreat::IsRunnableLeaf() -- on a fresh hit, stamp the hit frame and count it; once the count reaches the def's hits-before-retreat, reset it and point PArenaCentre at the thing scripted "WhisperArenaCentre"; returns whether Whisper retreats
// Leaf: ?IsRunnableLeaf@CAIStateGroup_WhisperRetreat@@MAE_NXZ
// Name fix (PLAN3 S2_E2W, RTTI vtable slot + Ego_r.pdb / FableWin.pdb): the member is virtual in retail (its vftable slot, RTTI class CAIStateGroup_WhisperRetreat);
//   the local model declares it protected virtual (the base model already has its vptr, so nothing moves).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0096A7A0, length 270 bytes (plain `ret`).
// Callees: FindHitEvent 0x0096A260, GetPWorld 0x008FCFC0 + the static frame getter 0x0049D870, CDefClassBase::GetSubDef
//          0x00956590 (on the creature's def +0x70), CCharString 0x0099EBF0 / copy 0x0099EC30 / ~ 0x0099EAE0,
//          PeekThingSearchTools 0x008FD000, CThingSearchTools::GetPFirstThing<CThingFilter_HasScriptName,CThing> 0x0056D050,
//          CBaseIntelligentPointer ctor/GetPItem/SetPItem/dtor 0x00A01B10/0x00A01B50/0x00A01B90/0x00A01C10; def slot 1.
// Layout: Ego_r.pdb CAIStateGroup_WhisperRetreat: PArenaCentre +0x1c, bIsRangeAttack +0x24, NumHits +0x28,
//          FrameOfLastHit +0x2c; the def's hit threshold at +0x3c (the manifest's GetSubDef<CAICreatureWillPowerIndicatorDef>
//          label is propagated: that def is 0x2c bytes, so the def type is modelled locally).
// Shape: the bodies of GetSubDef and GetPFirstThing are seen and write only their out slot, so neither the def slot nor `arenaCentre` is
//          address-exposed: the frame packs to 0x10 (the HasScriptName filter temporary reuses the def slot, the intelligent-pointer
//          temporary the name's) and the zeros are stored as immediates. Both come from the shared headers, as in the sibling 0x0096C2E0.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CTHING_SCANINCLUSION_ISALIVE
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CTHING_STATTYPEFLAGS
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ALLTHINGSBODY
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_FIRSTTHING
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_FIRSTTHING_BODY
#define FABLE_RETAIL_CAISTATEGROUPBASE_GOTOBED_WORLD
#define FABLE_RETAIL_CAISTATEGROUPBASE_PEEK
#define FABLE_RETAIL_CAISTATEGROUPBASE_PEEK_PROTECTED
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_NOINLINE
#define FABLE_RETAIL_CAISTATEGROUP_ENEMYCREATUREBASE
#define FABLE_RETAIL_CAISTATEGROUP_ENEMYCREATUREBASE_VSLOTS
#define FABLE_RETAIL_CAISTATEGROUP_WHISPERRETREAT
#define FABLE_RETAIL_CAISTATEGROUP_WHISPERRETREAT_ISRUNNABLELEAF
#include "fable_string.h"
#include "engine/CIntelligentPointer.h"
#include "engine/fable_ai_action_enums.h"
#include "engine/C3DVector.h"
#include "engine/CThingAICreature.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/CDefPointer.h"
#include "engine/CThingBaseDef.h"
#include "engine/CWhisperBattleDef.h"
#include "engine/CDefinitionManager.h"
#include "engine/CDefClassBase_GetSubDef.h"
#include "engine/CThingSearchTools.h"
#include "engine/CThingFilter_HasScriptName.h"
#include "engine/CWorld.h"
#include "engine/CAIStateGroup_WhisperRetreat.h"

bool CAIStateGroup_WhisperRetreat::IsRunnableLeaf()
{
    CThing* arenaCentre = 0;
    if (FindHitEvent()) {
        FrameOfLastHit = GetWorld().GetFrame();
        ++NumHits;
        CDefPointer<const CWhisperBattleDef> def;
        GetCreature().PeekBaseDef().GetSubDef(&def);
        if (NumHits >= def->NumGetHitsBeforeSommersault) {
            NumHits = 0;
            {
                CCharString name("WhisperArenaCentre");
                PeekThingSearchTools().GetPFirstThing(CThingFilter_HasScriptName(name), &arenaCentre);
            }
            PArenaCentre = CIntelligentPointer<CThing>(arenaCentre);
            return true;
        }
    }
    return false;
}
