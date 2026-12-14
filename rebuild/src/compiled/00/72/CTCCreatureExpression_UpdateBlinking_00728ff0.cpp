// CTCCreatureExpression::UpdateBlinking(CAnimateThing& animate, long) -- on a 1-in-50 world-seed roll start a blink: play a random loaded "ST_BLINK" animation as combination animation type 13; while blinking, stop once the blink animation is gone or has finished
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00728FF0, 280 bytes (+ int3 padding), `ret 8`.
// Callees: CTCBase::PeekComponent() const @ 0x00686D60 (Ego_r.pdb) (the main game component; its WorldSeed +0x1613C), GFROR13 @ 0x00497890
//   (`__fastcall`), CCharString(const char*, long) @ 0x0099EBF0 / ~CCharString @ 0x0099EAE0, the creature's virtual slot 73
//   (+0x124, has-animation test (const CCharString&, bool)), CThingCreatureBase::GetRandomLoadedAnimFromName(const
//   CCharString&, bool) @ 0x00662FA0, CAnimationEntry::GetAnimateThingFlags @ 0x005DC390, the 7-argument CAnimInit
//   constructor @ 0x005B33F4 (zeroes the blend pair then forwards to CAnimInit::Set 0x0070C050; manifest
//   "CAIStateGroup_WhisperRetreat::Initialise" is propagated), CAnimateThing::FindCombinationAnim(long) @ 0x0070C4E0,
//   AddCombinationAnim(const CAnimInit&, long, long, bool, bool) @ 0x0070D780, RemoveCombinationAnim @ 0x0070D8E0
//   (manifest "CSpellContainerList::AddChild" is propagated; named descriptively).
// Literal: "ST_BLINK" @ 0x012665BC.
// Layout = Ego_r.pdb CTCCreatureExpression (0x1c): ParentThing +0x04, ExpressionStates (retail 4-byte list) +0x0c,
//   Blinking +0x10; the combination anim's finished flag = bit 1 of +0x51 (named descriptively).
// Shape: the parent creature is a named local read first; the seed step is the landed inline GFNextRandomSeed
//   (0x00728000); the has-animation result is a short-lived named bool (ebx pushed around it only); each "ST_BLINK" is
//   an implicit CCharString conversion temporary; the start block falls through into the blinking test.
//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   Name fix (agentNF54, e50): the local CAnimInit model is gone; engine/CAnimInit.h (FABLE_RETAIL_CANIMINIT_CTORS + the NF54 overlay
//   opt-in CTOR_OUTOFLINE) declares the argument constructor with its PDB signature (FableWin.pdb ??0CAnimInit@@QAE@EKJW4EAnimUpdateMode@@_NKJ@Z,
//   retail 0x005B33F4); the local model spelled ??0CAnimInit@@QAE@JJJJ_NKJ@Z.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00728ff0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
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
