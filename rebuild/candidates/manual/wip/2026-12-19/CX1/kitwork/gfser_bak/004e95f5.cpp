// GFSerialiseVectorBinaryOut(CDataOutputStream& out, const std::vector<CDefString>& v) -- write the element count, then every element through CPersistTraits<CDefString> (the string table index)
// Leaf: ??$GFSerialiseVectorBinaryOut@VCDefString@@@@YIXAAVCDataOutputStream@@ABV?$vector@VCDefString@@V?$allocator@VCDefString@@@std@@@std@@@Z
#pragma optimize("s",on)
// Retail: Fable.exe (TLC, VC7.1) @ 0x004E95F5, 50 bytes, `__fastcall` (stream in ecx, vector in edx), plain `ret`.
// Names (CX1, link-first group 1): FableWin.pdb 0x01C0C0EB (one PDB). Four rows have these bytes; which element type each one is follows from
//   the address order: the retail neighbour before it is CPersistTraits<CObjectAugmentationParticleSet>::TransferBinaryOut 0x004E959D, its caller; FableWin has the same pair (0x01C0C05F, this).
// Callees: CDataOutputStream::WriteSLONG(long) 0x00993EB0 (count, then each element).
// Shape: the shared template body in engine/CPersistContext.h (opt-in FABLE_RETAIL_GFSERIALISEVECTORBINARYOUT_BODY): a CPersistTraits<T> local,
//   the count as a long, then traits.TransferBinaryOut(stream, element) per element; this row is the explicit instantiation for its T.
#define FABLE_RETAIL_GFSERIALISEVECTORBINARYOUT_BODY
#include "engine/CDataOutputStream.h"
#include "stlport/fable_containers.h"
#define FABLE_RETAIL_CCREATUREDEF_TRANSFER
#define FABLE_RETAIL_CDEFSTRING_TRANSFER
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "engine/CDefString.h"
#include "engine/CPersistContext.h"
template void FABLE_FASTCALL GFSerialiseVectorBinaryOut<CDefString>(CDataOutputStream& stream, const std::vector<CDefString>& value);
