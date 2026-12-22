// Leaf: ??$GFSerialiseMapBinaryIn@MW4ETargetingType@@U?$less@W4ETargetingType@@@std@@@@YIXAAVCMemoryDataInputStream@@AAV?$map@W4ETargetingType@@MU?$less@W4ETargetingType@@@std@@V?$allocator@U?$pair@$$CBW4ETargetingType@@M@std@@@3@@std@@@Z
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_CPERSISTTRAITS
#define FABLE_RETAIL_CPERSISTTRAITS_BOOL_CLASS
#define FABLE_RETAIL_CPERSISTTRAITS_SCALAR_BINARYIN_SPEED_COPIES
#define FABLE_RETAIL_GFSERIALISEMAPBINARYIN
#define FABLE_RETAIL_STLP_TREE_CLEAR_OUTOFLINE
#include "engine/CMemoryDataInputStream.h"
#include "engine/CDataOutputStream.h"
#include "stlport/fable_map.h"
#include "engine/ETargetingType.h"
#include "engine/CPersistTraits.h"
#pragma optimize("y", off)
#pragma optimize("s", on)
template void FABLE_FASTCALL GFSerialiseMapBinaryIn<float, ETargetingType, std::less<ETargetingType> >(CMemoryDataInputStream& is, std::map<ETargetingType, float, std::less<ETargetingType>, std::allocator<std::pair<const ETargetingType, float> > >& m);
