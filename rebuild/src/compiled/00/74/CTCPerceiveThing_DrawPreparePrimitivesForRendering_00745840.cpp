#define FABLE_RETAIL_GUARD_FRAMEUPDATE_PASS29
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_PERCEPTION_AWARENESS_SIZE_COPY
#ifndef FABLE_MODEL_00745840
#define FABLE_RETAIL_CENGINEPRIMITIVELINE_INLINE_CTOR
// Leaf: ?DrawPreparePrimitivesForRendering@CTCPerceiveThing@@UAEXABVCEnginePrimitivePrepareInfo@@@Z
// Flags: /Gr
#define FABLE_RETAIL_CCLASSFACTORY
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTHINGAICREATURE_SAVE
#define FABLE_RETAIL_CTHINGAICREATURE_DEBUGRENDER
#define FABLE_RETAIL_CTHINGAICREATURE_HOMEBUILDING
#define FABLE_RETAIL_CIENGINE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_INSERT_DEFAULT
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_PERCEIVE_DEBUG_PASS32
#define FABLE_RETAIL_HEARING
#define FABLE_RETAIL_CTCPERCEIVETHING_SMELL
#define FABLE_RETAIL_PLAYER_SIGHT_PAIR_PASS32
#define FABLE_RETAIL_SEEK_ENEMY_UPDATE_PASS29
#define FABLE_RETAIL_STEALTH_DRAW
#define FABLE_RETAIL_CTCBASE_COMPONENT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CRGBCOLOUR
#include "engine/CThing.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingAICreature.h"
#include "engine/CThingManager.h"
#include "engine/CMainGameComponent.h"
#include "engine/CTCPerceiveThing.h"
#include "engine/CEnginePrimitivePrepareInfo.h"
#include "engine/CEnginePrimitiveText.h"
#include "engine/CEnginePrimitiveLine.h"
#include "engine/CIEngine.h"
#define FABLE_RETAIL_POINTER_ACCESS_PASS33
#include "engine/CBaseIntelligentPointerAccess.h"
CCharString FABLE_FASTCALL GFFloatToCharString(double,long);


#include "engine/CTCPerceiveThingIsAwareOfThing.h"     // the inline IsAwareOfThing (shared with its owner row 0x00643B3B)
#include "engine/CTCPerceiveThingGetPerceivedThing.h"   // the inline GetPerceivedThing (shared with its owner row 0x007446A0)

#endif
void CTCPerceiveThing::DrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo& info)
{
    if (GetPerceivedThing() && GetThingManager().IsDrawingPerceptionDebug()) {
        CThingAICreature& creature = static_cast<CThingAICreature&>(GetParentThing());
        C3DVector up(0.0f,0.0f,1.5f);
        if (IsThingLineOfSight()) {
            creature.GetDebugRenderHandles().push_back();
            info.Engine.SetPersistentPrimitive(creature.GetDebugRenderHandles().back(),
                CEnginePrimitiveLine(0,GetParentThing().GetPos()+up,GetPerceivedThing()->GetPos()+up,CRGBColour(255,50,50),
                    0.05f,(EEnginePrimitiveBlendMode)0,0,true,(EEngineInterpolationSet)0,(EEnginePrimitiveBlendOp)0),0);
        }
        else if (IsAwareOfThing()) {
            creature.GetDebugRenderHandles().push_back();
            info.Engine.SetPersistentPrimitive(creature.GetDebugRenderHandles().back(),
                CEnginePrimitiveLine(0,GetParentThing().GetPos()+up,LastPerceivedPos+up,CRGBColour(10,255,50),
                    0.05f,(EEnginePrimitiveBlendMode)0,0,true,(EEngineInterpolationSet)0,(EEnginePrimitiveBlendOp)0),0);
        }
        else if (IsThingExtendedLineOfSight()) {
            creature.GetDebugRenderHandles().push_back();
            info.Engine.SetPersistentPrimitive(creature.GetDebugRenderHandles().back(),
                CEnginePrimitiveLine(0,GetParentThing().GetPos()+up,GetPerceivedThing()->GetPos()+up,CRGBColour(0,0,0),
                    0.05f,(EEnginePrimitiveBlendMode)0,0,true,(EEngineInterpolationSet)0,(EEnginePrimitiveBlendOp)0),0);
        }

        CCharString debug_text;
        if (IsThingSmelt())
            debug_text += "S ";
        if (IsThingLineOfSight())
            debug_text += "L ";
        if (IsThingExtendedLineOfSight())
            debug_text += "E ";
        if (IsAwarenessOfThingDirect())
            debug_text += "D ";
        else if (IsAwareOfThing())
            debug_text += "iD ";
        if (!IsThingPerceived() && IsAwareOfThing()) {
            debug_text += "R" + GFFloatToCharString(AwarenessTimer,6) + "s ";
        }
        if (debug_text != "") {
            creature.GetDebugRenderHandles().push_back();
            info.Engine.SetPersistentPrimitive(creature.GetDebugRenderHandles().back(),
                CEnginePrimitiveText(0,GetParentThing().GetPos()+up*3.0f,1.0f,debug_text.ToWideString(),
                    PeekComponent().PeekDebugFont(),CRGBColour(123,123,123),false,(EEngineInterpolationSet)0),0);
        }
    }
}
