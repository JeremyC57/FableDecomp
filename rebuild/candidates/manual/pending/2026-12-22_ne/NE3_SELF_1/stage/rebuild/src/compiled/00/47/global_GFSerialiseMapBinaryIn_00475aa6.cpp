// GFSerialiseMapBinaryIn<EGameAction, CCharString>(CMemoryDataInputStream&, std::map<CCharString, EGameAction>&) -- read the count, then every entry
// Leaf: ??$GFSerialiseMapBinaryIn@W4EGameAction@@VCCharString@@U?$less@VCCharString@@@std@@@@YIXAAVCMemoryDataInputStream@@AAV?$map@VCCharString@@W4EGameAction@@U?$less@VCCharString@@@std@@V?$allocator@U?$pair@$$CBVCCharString@@W4EGameAction@@@std@@@4@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00475AA6, size-optimised unit.
// Identity: called by CPersistContext::TransferMap<EGameAction, CCharString> 0x0047550F (mode 2).
// Form of the landed 0x0043151D (value long). Was a local copy with the made-up stream class CMemoryDataInputStreamReader.
#pragma optimize("y", off)
#pragma optimize("s", on)
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CDATAINPUTSTREAM_READ_ISVALIDPOSITION
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_CPERSISTTRAITS
#define FABLE_RETAIL_CPERSISTTRAITS_CCHARSTRING_BINARYIN
#define FABLE_RETAIL_CPERSISTTRAITS_CCHARSTRING_BINARYIN_FORCEINLINE
#define FABLE_RETAIL_STLP_PAIR_CONVERT_FORCEINLINE
#define FABLE_RETAIL_GFSERIALISEMAPBINARYIN
#define FABLE_RETAIL_STLP_TREE_CLEAR_OUTOFLINE
#include "fable_string.h"
#include "engine/CMemoryDataInputStream.h"
#include "engine/CDataOutputStream.h"
#include "stlport/fable_map.h"
#include "engine/CPersistTraits.h"

enum EGameAction { EGameAction_Force32 = 0x7fffffff };
template<> FABLE_FORCEINLINE CPersistTraits<EGameAction>::CPersistTraits() : DefaultVal((EGameAction)0) {}   // zeroed in retail; TransferBinaryIn is 0x00475B93
#pragma optimize("y", off)
#pragma optimize("s", on)

template void FABLE_FASTCALL GFSerialiseMapBinaryIn<EGameAction, CCharString, std::less<CCharString> >(CMemoryDataInputStream& is,
    std::map<CCharString, EGameAction, std::less<CCharString>, std::allocator<std::pair<const CCharString, EGameAction> > >& m);
