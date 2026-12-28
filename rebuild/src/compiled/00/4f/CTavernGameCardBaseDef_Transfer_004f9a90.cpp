// CTavernGameCardBaseDef::Transfer(CPersistContext& context) -- loads or saves the fields of a tavern card game's definition in their order
// Leaf: ?Transfer@CTavernGameCardBaseDef@@UAEXAAVCPersistContext@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004F9A90, thiscall, `ret 4`, compiled for size; its only reference is slot 18 of the class table 0x0124258C.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Callees: CPersistContext::Transfer<T> for each field and TransferVectorOfSubComponents for CardOrders 0x004F9C07 and CardPack 0x004FA0A9.
#pragma optimize("s", on)
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTAVERNGAMECARDBASEDEF
#define FABLE_RETAIL_CTAVERNGAMECARDBASEDEF_HIGHLIGHT_COLOUR_PUBLIC_PASS24
#define FABLE_RETAIL_CTAVERNGAMECARDBASEDEF_HIGHLIGHT_COLOUR_BAD
#define FABLE_RETAIL_CTAVERNGAMECARDBASEDEF_PACKOFFSET
#define FABLE_RETAIL_CTAVERNGAMECARDBASEDEF_CARDORDERS
#define FABLE_RETAIL_CTAVERNGAMECARDBASEDEF_CARDPACK
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CPERSISTCONTEXT
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/C2DVector.h"
#include "engine/CCardPositionsDef.h"
#include "engine/CCardDef.h"
#include "engine/CTavernGameCardBaseDef.h"
#include "engine/CPersistContext.h"

void CTavernGameCardBaseDef::Transfer(CPersistContext& context)
{
    context.Transfer(ControlType);
    context.Transfer(CardWidth);
    context.Transfer(CardHeight);
    context.Transfer(ImpulseScaleXbox);
    context.Transfer(ImpulseScalePC);
    context.Transfer(PointerModel);
    context.Transfer(MoveSpeed);
    context.Transfer(TurnSpeed);
    context.Transfer(PointerHeightOffset);
    context.Transfer(PointerParticleEffect);
    context.Transfer(HighlightWidth);
    context.Transfer(HighlightColourGood);
    context.Transfer(HighlightColourBad);
    context.Transfer(CardSeparation);
    context.Transfer(TableSeparation);
    context.Transfer(PackOffset);
    context.TransferVectorOfSubComponents(CardOrders);
    context.TransferVectorOfSubComponents(CardPack);
}
