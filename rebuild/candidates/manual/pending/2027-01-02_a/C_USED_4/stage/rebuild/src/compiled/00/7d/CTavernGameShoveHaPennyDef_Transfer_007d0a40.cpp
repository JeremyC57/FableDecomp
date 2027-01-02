// CTavernGameShoveHaPennyDef::Transfer(CPersistContext& context) -- persist the shove-ha'penny def: the tavern-game base, the board regions, then the board/arrow indices, coin, joystick and power tunables and the round count
// Leaf: ?Transfer@CTavernGameShoveHaPennyDef@@UAEXAAVCPersistContext@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x007D0A40, 1157 bytes, `ret 4`, virtual Transfer of CTavernGameShoveHaPennyDef.
// Callees: CTavernGameDef::Transfer 0x004ED472, CPersistContext::TransferVectorOfSubComponents<CShoveHaPennyRegionDef> 0x007D2740, CPersistContext::CheckCRC 0x00404500 with the empty key 0x0122D70E,
//   CPersistTraits<float>::TransferBinaryIn 0x0040EFB0, CPersistTraits<long>::TransferBinaryIn 0x0040FE60,
//   CDataOutputStream::WriteSLONG 0x00993EB0, CDataOutputStream::WriteFloat 0x00993EE0.
// Shape: each member runs CPersistContext::Transfer(value) of the shared header, expanded in place: the check, then mode 2 loads through the traits and mode 3 saves.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#define FABLE_RETAIL_CPERSISTCONTEXT
#define FABLE_RETAIL_CPERSISTCONTEXT_TRANSFER_BINARY_BODY
#define FABLE_RETAIL_CPERSISTTRAITS
#define FABLE_RETAIL_CPERSISTTRAITS_BINARYIN_BODY
#define FABLE_RETAIL_PASS22_CPSCLIGHT_DATABASE_SERIALISE
#define FABLE_RETAIL_CPERSISTCONTEXT_TRANSFER_SIZE
#define FABLE_RETAIL_CTAVERNGAMESHOVEHAPENNYDEF_VIRTUAL_DECLS
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CMemoryDataInputStream.h"
#include "engine/CDataOutputStream.h"
#include "engine/CTavernGameShoveHaPennyDef.h"
#include "engine/CPersistContext.h"

void CTavernGameShoveHaPennyDef::Transfer(CPersistContext& context)
{
    CTavernGameDef::Transfer(context);
    context.TransferVectorOfSubComponents(Regions);
    context.Transfer(BoardDefIndex);
    context.Transfer(ArrowDefIndex);
    context.Transfer(ImpulseScale);
    context.Transfer(TargetDistanceScale);
    context.Transfer(JoystickScaleXboxX);
    context.Transfer(JoystickScaleXboxY);
    context.Transfer(JoystickScalePCX);
    context.Transfer(JoystickScalePCY);
    context.Transfer(JoystickTranslateY);
    context.Transfer(JoystickMagBelow);
    context.Transfer(AverageJoystickMagAbove);
    context.Transfer(MaxPower);
    context.Transfer(AverageDrift);
    context.Transfer(PositionCoinSpeedXbox);
    context.Transfer(PositionCoinSpeedPC);
    context.Transfer(PositionCoinMinimum);
    context.Transfer(PositionCoinMaximum);
    context.Transfer(PositionCoinDepth);
    context.Transfer(RestSpeed);
    context.Transfer(Rounds);
}
