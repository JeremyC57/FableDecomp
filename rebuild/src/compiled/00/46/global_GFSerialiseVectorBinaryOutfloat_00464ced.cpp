// GFSerialiseVectorBinaryOut<float>(CDataOutputStream& os, std::vector<float>& vec) -- the count, then every float
// Leaf: ??$GFSerialiseVectorBinaryOut@M@@YIXAAVCDataOutputStream@@AAV?$vector@MV?$allocator@M@std@@@std@@@Z
// Name: all three PDBs. Retail: Fable.exe (TLC, VC7.1) @ 0x00464CED, 54 bytes.
// Callees: WriteSLONG 0x00993EB0, WriteFloat 0x00993EE0.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_CPERSISTTRAITS_FLOAT_CLASS
#define FABLE_RETAIL_GFSERIALISEVECTORBINARYOUT
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CMemoryDataInputStream.h"
#include "engine/CDataOutputStream.h"
#include "engine/CPersistTraits.h"
#pragma optimize("s", on)

template void FABLE_FASTCALL GFSerialiseVectorBinaryOut<float>(CDataOutputStream&, std::vector<float>&);
