// GFSerialiseVectorBinaryOut(CDataOutputStream& stream, std::vector<pair<CCharString, long> >& value) -- writes the count and every element, the name and then the number
// Leaf: ??$GFSerialiseVectorBinaryOut@U?$pair@VCCharString@@J@std@@@@YIXAAVCDataOutputStream@@AAV?$vector@U?$pair@VCCharString@@J@std@@V?$allocator@U?$pair@VCCharString@@J@std@@@2@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006D3A30, `__fastcall`.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_CPERSISTTRAITS_PAIR_CCHARSTRING_LONG
#define FABLE_RETAIL_CPERSISTTRAITS_PAIR_CCHARSTRING_LONG_BINARYOUT
#define FABLE_RETAIL_GFSERIALISEVECTORBINARYOUT
#include "fable_string.h"
#include "engine/CDataOutputStream.h"
#include "engine/CPersistTraits.h"
template void FABLE_FASTCALL GFSerialiseVectorBinaryOut(CDataOutputStream&, std::vector<std::pair<CCharString, long> >&);
