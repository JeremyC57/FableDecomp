// GFSerialiseVectorBinaryOut<CHeroMarriageInfo>(CDataOutputStream& os, std::vector<CHeroMarriageInfo>& vec) -- the count, then every marriage
// Leaf: ??$GFSerialiseVectorBinaryOut@VCHeroMarriageInfo@@@@YIXAAVCDataOutputStream@@AAV?$vector@VCHeroMarriageInfo@@V?$allocator@VCHeroMarriageInfo@@@std@@@std@@@Z
// Name: all three PDBs. Retail: Fable.exe (TLC, VC7.1) @ 0x0057F109, 67 bytes.
// Callees: WriteSLONG 0x00993EB0, CPersistTraits<CHeroMarriageInfo>::TransferBinaryOut 0x0057A3CD.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_CPERSISTTRAITS_CHEROMARRIAGEINFO_BINARYOUT
#define FABLE_RETAIL_GFSERIALISEVECTORBINARYOUT
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CMemoryDataInputStream.h"
#include "engine/CDataOutputStream.h"
#include "engine/CPersistTraits.h"
#pragma optimize("s", on)

template void FABLE_FASTCALL GFSerialiseVectorBinaryOut<CHeroMarriageInfo>(CDataOutputStream&, std::vector<CHeroMarriageInfo>&);
