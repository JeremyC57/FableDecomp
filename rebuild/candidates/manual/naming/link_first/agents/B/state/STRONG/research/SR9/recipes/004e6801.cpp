// Leaf: ??$GFSerialiseMapBinaryIn@MW4EQuakeStrength@@U?$less@W4EQuakeStrength@@@std@@@@YIXAAVCMemoryDataInputStream@@AAV?$map@W4EQuakeStrength@@MU?$less@W4EQuakeStrength@@@std@@V?$allocator@U?$pair@$$CBW4EQuakeStrength@@M@std@@@3@@std@@@Z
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
enum EQuakeStrength;
#include "engine/CPersistTraits.h"
#pragma optimize("y", off)
#pragma optimize("s", on)
template void FABLE_FASTCALL GFSerialiseMapBinaryIn<float, EQuakeStrength, std::less<EQuakeStrength> >(CMemoryDataInputStream& is, std::map<EQuakeStrength, float, std::less<EQuakeStrength>, std::allocator<std::pair<const EQuakeStrength, float> > >& m);
