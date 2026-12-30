// 007565e0 GFSerialiseMapBinaryIn
// Flags: /O2 /Oy /W3 /Gr
// Leaf: ??$GFSerialiseMapBinaryIn@U?$pair@JJ@std@@VCCharString@@U?$less@VCCharString@@@2@@@YIXAAVCMemoryDataInputStream@@AAV?$map@VCCharString@@U?$pair@JJ@std@@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@U?$pair@JJ@std@@@std@@@3@@std@@@Z
// Layout: shared stream layout, virtual slot6 returns CCharString, tree header Parent4/Left8/Right12; pair string+two signed dwords.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_CPERSISTTRAITS
#define FABLE_RETAIL_CPERSISTTRAITS_PAIR_LONG_BINARYIN_ONE
#define FABLE_RETAIL_CPERSISTTRAITS_CCHARSTRING_BINARYIN
#define FABLE_RETAIL_GFSERIALISEMAPBINARYIN
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_STLP_TREE_INSERT_UNIQUE_DECL_ONLY
#include "fable_string.h"
#include "engine/CMemoryDataInputStream.h"
#include "engine/CDataOutputStream.h"
#include "stlport/fable_map.h"
#include "engine/CPersistTraits.h"

template void FABLE_FASTCALL GFSerialiseMapBinaryIn<std::pair<long, long>, CCharString, std::less<CCharString> >(CMemoryDataInputStream& is,
    std::map<CCharString, std::pair<long, long>, std::less<CCharString>, std::allocator<std::pair<const CCharString, std::pair<long, long> > > >& m);
