// CExpressionDef::Transfer(CPersistContext& context) -- every member in the order of the class
// Leaf: ?Transfer@CExpressionDef@@UAEXAAVCPersistContext@@@Z
// Name: all three PDBs. Retail: Fable.exe (TLC, VC7.1) @ 0x004569A7, 306 bytes.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_EXPRESSION_FRAME
#include "fable_string.h"
#include "engine/CPersistContext.h"
#include "engine/CExpressionDef.h"
#pragma optimize("s", on)

void CExpressionDef::Transfer(CPersistContext& context)
{
    context.Transfer(Animation);
    context.Transfer(AnimationInto);
    context.Transfer(AnimationLoop);
    context.Transfer(AnimationOutOf);
    context.Transfer(AnimationToOther);
    context.Transfer(AnimationToOtherInto);
    context.Transfer(AnimationToOtherLoop);
    context.Transfer(AnimationToOtherOutOf);
    context.Transfer(SpriteDuration);
    context.Transfer(SpriteGraphic);
    context.Transfer(SpriteOverrideText);
    context.Transfer(SoundCriteria);
    context.Transfer(LoopSoundCriteria);
    context.Transfer(DummyObject);
    context.Transfer(GameEventType);
    context.Transfer(ScriptName);
    context.Transfer(ScriptLoadResources);
    context.Transfer(DeactivateScriptAtEnd);
    context.Transfer(PerformAfterScript);
    context.Transfer(OpinionDeedType);
    context.Transfer(Extendable);
    context.Transfer(SheatheWeapons);
    context.Transfer(ReplaceHeldItemWhenDone);
    context.Transfer(TextTag);
    context.Transfer(ExpressionType);
}
