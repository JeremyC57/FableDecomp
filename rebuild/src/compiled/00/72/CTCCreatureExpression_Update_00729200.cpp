// CTCCreatureExpression::Update(CAnimateThing& animate, const CAnimateThingUpdate& update) -- run blinking, advance every expression state's weights by the frame time, drop the non-primary states whose combination anim is gone or whose weights have both reached zero (removing that anim), then (outside movie sequences) re-add every remaining state as a type-0x12 combination anim carrying its current and previous weight
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00729200, 352 bytes (`ret 8`).
// Callees: CTCCreatureExpression::UpdateBlinking @ 0x00728FF0, CTCCreatureExpression::CExpressionState::Update(float) @ 0x00729110,
// CAnimateThing::GetCombinationAnimFromTypeAndIndex(long, long) @ 0x0070C170, RemoveCombinationAnim @ 0x0070D8E0,
// RemoveAllAnimsWithTypeFlags(unsigned long) @ 0x0070D900, CAnimInit::Set @ 0x0070C050, AddCombinationAnim @ 0x0070D780,
// CTCBase::GetWorld @ 0x00686A70, CGameScriptInterface::IsInMovieSequence (slot 395, +0x62c; CWorld +0x38), free @ 0x00BFEA14
// (the inlined list erase). Globals: 0.0f @ 0x0122DEDC.
// Layout: Ego_r.pdb CTCCreatureExpression with the retail 4-byte STLport list ExpressionStates (+0x0c); node {next, prev,
// CTCCreatureExpression::CExpressionState (+8): AnimIndex, MaxWeight, Weight +8, OldWeight +0xc, Primary +0x10, Stage}; CAnimInit (0x2c) as the
// landed CTCBed::UpdateAnimation 0x007468C0 (Alpha +0x10, LastAlpha +0x14, Frame +0x18 zeroed by its ctor);
// CAnimateThingUpdate's first word is the frame time.
// Shape: the erase is STLport's inline list erase (unlink, free); the removal test is a named bool (the direct `if` inverts the
// last float branch); the (1, 1) frame info is a temporary assigned in the loop (VC7.1 hoists the two stores into frame slots;
// a named local or member-wise copy caches the wrong half in ebx); the movie test goes through an inline CWorld wrapper.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00729200 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?Update@CTCCreatureExpression@@QAEXAAVCAnimateThing@@ABVCAnimateThingUpdate@@@Z
// Flags: /O2 /Oy /W3
// FableWin 0253AC10, shared state and protected blink update.
#define FABLE_RETAIL_LOOK_HEAD_ANIM
#define FABLE_RETAIL_TALK_UPDATE_PASS29
#define FABLE_RETAIL_CANIMATETHING_ISANIMATIONFINISHED
#define FABLE_RETAIL_CANIMATETHING_MAINANIM
#define FABLE_RETAIL_CANIMATETHING_REMOVE_COMBINATION_CALL_PASS24
#define FABLE_RETAIL_CANIMATETHING_TYPE_FLAGS_PASS33
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_GAMESCRIPTINTERFACE
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CREATURE_EXPRESSION_PASS33
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_STLP_LIST
#include "fable_string.h"
#include "engine/CTCCreatureExpression.h"
// Inline-budget: 005B33F4 uses size optimization for this constructor.
#pragma optimize("s", on)
#include "engine/CAnimInit.h"
#pragma optimize("", on)
#include "engine/CAnimateThing.h"
#include "engine/CWorld.h"
#include "engine/CGameScriptInterface.h"

void CTCCreatureExpression::Update(CAnimateThing& animation,const CAnimateThingUpdate& update)
{
    UpdateBlinking(animation,update);
    std::list<CExpressionState>::iterator it;
    for(it=ExpressionStates.begin();it!=ExpressionStates.end();++it)
        it->Update(update.TimePassed);
    for(it=ExpressionStates.begin();it!=ExpressionStates.end();) {
        CAnimSet* anim=animation.GetCombinationAnimFromTypeAndIndex(18,it->AnimIndex);
        bool remove=!it->Primary && (!anim || (it->Weight==0.0f && it->OldWeight==0.0f));
        if (!remove) ++it;
        else {
            animation.RemoveCombinationAnim(anim);
            it=ExpressionStates.erase(it);
        }
    }
    if(!ExpressionStates.empty()) {
        animation.RemoveAllAnimsWithTypeFlags(1);
        if(!GetWorld().GetGameScriptInterface().IsInMovieSequence()) {
            for(std::list<CExpressionState>::iterator item=ExpressionStates.begin();item!=ExpressionStates.end();++item) {
                CAnimInit init(18,1,(*item).AnimIndex,ANIM_UPDATE_NONE,false,0,100);
                init.Frame=CAnimFrameInfo(1.0f,1.0f);
                init.Alpha=(*item).Weight;
                init.LastAlpha=(*item).OldWeight;
                animation.AddCombinationAnim(init,0,0,false,false);
            }
        }
    }
}
