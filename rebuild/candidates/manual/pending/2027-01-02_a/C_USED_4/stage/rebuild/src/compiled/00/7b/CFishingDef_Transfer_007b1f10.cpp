// CFishingDef::Transfer(CPersistContext& context) -- persist the fishing definition: the FishTypes vector, the fishing-spot geometry, fishing speeds, weather weight multipliers, wait/hook timings and hook-press counts
// Leaf: ?Transfer@CFishingDef@@UAEXAAVCPersistContext@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007B1F10, length 1016 bytes, virtual, `ret 4`.
// Callees: CPersistContext::CheckCRC 0x00404500 with the empty key 0x0122D70E,
//   CPersistTraits<float>::TransferBinaryIn 0x0040EFB0, CPersistTraits<long>::TransferBinaryIn 0x0040FE60,
//   GFSerialiseVectorBinaryOut<long> 0x00466A75, GFSerialiseVectorBinaryIn<long> 0x00466AA7,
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
#define FABLE_RETAIL_CFISHINGDEF_PASS22
#define FABLE_RETAIL_CFISHINGDEF_VIRTUAL_DECLS
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CMemoryDataInputStream.h"
#include "engine/CDataOutputStream.h"
#include "engine/CFishingDef.h"
#include "engine/CPersistContext.h"

void CFishingDef::Transfer(CPersistContext& context)
{
    context.TransferVector(FishTypes);
    context.Transfer(FishingSpotProximity);
    context.Transfer(FishingSpotMinDepth);
    context.Transfer(FishingSpotMinHeightDiff);
    context.Transfer(FishingSpotMaxHeightDiff);
    context.Transfer(PointsPerFishingLevel);
    context.Transfer(SlowFishingSpeed);
    context.Transfer(NormalFishingSpeed);
    context.Transfer(FastFishingSpeed);
    context.Transfer(FastestFishingSpeed);
    context.Transfer(FishWeightRainMult);
    context.Transfer(FishWeightSnowMult);
    context.Transfer(FishWeightMistMult);
    context.Transfer(BaseWaitPeriodSeconds);
    context.Transfer(MaxRandomWaitPeriodSeconds);
    context.Transfer(HookWindowSeconds);
    context.Transfer(BaseHookPresses);
    context.Transfer(MaxRandomHookPresses);
    context.Transfer(StrainIncreasePerPress);
}
