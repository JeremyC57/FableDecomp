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
