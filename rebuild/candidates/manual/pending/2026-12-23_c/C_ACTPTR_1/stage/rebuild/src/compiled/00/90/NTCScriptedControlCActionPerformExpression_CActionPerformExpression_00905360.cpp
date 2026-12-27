// Leaf: ??0CActionPerformExpression@NTCScriptedControl@@QAE@PAVCThing@@ABVCCharString@@JJ@Z
// The expression constructor requires the original base vptr.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CTCSCRIPTEDCONTROL_ACTIONBASE
#define FABLE_RETAIL_VT_CTCSCRIPTEDCONTROL_ACTIONBASE
#define FABLE_RETAIL_CTCSCRIPTEDCONTROL_ACTIONBASE_INLINE_CTOR
#define FABLE_RETAIL_CACTIONMOVETO_ONACTIVATE
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/NTCScriptedControl_CActionMoveTo.h"
#include "engine/NTCScriptedControl_CActionPerformExpression.h"
inline CScriptThing::CScriptThing() : CBaseClass() { }
inline CScriptThing::~CScriptThing() { }


#define FABLE_RETAIL_IS_THING_ALIVE
#include "engine/ThingAlive.h"
NTCScriptedControl::CActionPerformExpression::CActionPerformExpression(CThing* target,
    const CCharString& expression, long extraData1, long extraData2)
    : PTargetThing(), Performed(false), Expression(expression), ExtraData1(extraData1), ExtraData2(extraData2)
{
    if (IS_THING_ALIVE(target))
        PTargetThing = target->GetScriptThing();
}
