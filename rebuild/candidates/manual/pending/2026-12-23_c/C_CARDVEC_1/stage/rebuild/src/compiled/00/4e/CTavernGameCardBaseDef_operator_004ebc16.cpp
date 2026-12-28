// CTavernGameCardBaseDef::operator=(const CTavernGameCardBaseDef& other) -- copies a tavern card game's definition: the base, then the fields in their order
// Leaf: ??4CTavernGameCardBaseDef@@QAEAAV0@ABV0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004EBC16, 147 bytes, thiscall, `ret 4`, compiled for size; one reference, the jump at 0x004EBC11 in Copy 0x004EBC11.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb. The class records of both mark it as the compiler's own; the members are written out here in the order in which the compiler takes them.
// Callees: CDefClassBase::operator= 0x00431F10, vector<CCardPositionsDef>::operator= 0x004EBCA9, vector<CCardDef>::operator= 0x004EBF32.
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
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/C2DVector.h"
#include "engine/CCardPositionsDef.h"
#include "engine/CCardDef.h"
#include "engine/CTavernGameCardBaseDef.h"

CTavernGameCardBaseDef& CTavernGameCardBaseDef::operator=(const CTavernGameCardBaseDef& other)
{
    CDefClassBase::operator=(other);
    ControlType = other.ControlType;
    CardWidth = other.CardWidth;
    CardHeight = other.CardHeight;
    ImpulseScaleXbox = other.ImpulseScaleXbox;
    ImpulseScalePC = other.ImpulseScalePC;
    PointerModel = other.PointerModel;
    MoveSpeed = other.MoveSpeed;
    TurnSpeed = other.TurnSpeed;
    PointerHeightOffset = other.PointerHeightOffset;
    PointerParticleEffect = other.PointerParticleEffect;
    HighlightWidth = other.HighlightWidth;
    HighlightColourGood = other.HighlightColourGood;
    HighlightColourBad = other.HighlightColourBad;
    CardSeparation = other.CardSeparation;
    TableSeparation = other.TableSeparation;
    PackOffset = other.PackOffset;
    CardOrders = other.CardOrders;
    CardPack = other.CardPack;
    return *this;
}
