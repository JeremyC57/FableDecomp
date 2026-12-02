// GFSerialiseVectorBinaryIn<CHeroMarriageInfo>(CMemoryDataInputStream& stream, vector<CHeroMarriageInfo>& out) -- read the count, resize the marriage vector, then read every record in place
// Leaf: ??$GFSerialiseVectorBinaryIn@VCHeroMarriageInfo@@@@YIXAAVCMemoryDataInputStream@@AAV?$vector@VCHeroMarriageInfo@@V?$allocator@VCHeroMarriageInfo@@@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00581404, 137 bytes, plain `ret` (`__fastcall` stream, out).
// Callees: CDataInputStream::ReadWithSrcChunkOverflow @ 0x00993CA0 (the slow arm of the inline 4-byte read),
// vector<CHeroMarriageInfo>::resize(n) @ 0x00581284 (builds the zeroed T() and calls resize(n, x) 0x005811F1),
// CPersistTraits<CHeroMarriageInfo>::TransferBinaryIn(stream, T&) @ 0x0057F9E9 (24-byte records, `add esi,18h`).
// Only caller 0x005816A0 (the CPersistContext vector transfer of the CTCHeroStats TU).
// Label: the catalog "<CBrainUpdateZone>" instantiation is propagated: the element size (0x18), the traits callee and
// the resize callee are the CHeroMarriageInfo ones of this TU.
// Shape: the shared GFSerialiseVectorBinaryIn body of engine/CPersistTraits.h (the landed 0x00475DFA recipe): the count through
// the inline CDataInputStream::ReadSLONG (64-bit position guard, the high word a constant zero), `out` spilled to [ebp-8], the
// traits object (a 24-byte DefaultVal that a POD record leaves unconstructed) in the frame, `vec[i]` as a byte-offset induction
// register. Frame-pointer size TU: `optimize("y", off)` + `optimize("s", on)`.
// wfr3 C19 (u5): the local CMemoryDataInputStreamReader / allocator-less std::vector / CPersistTraits models are replaced by
//   engine/CMemoryDataInputStream.h (retail stream branches), stlport/fable_containers.h (FABLE_RETAIL_STLP_VECTOR_RESIZE_ONE_DECL:
//   resize(n) out of line, 0x00581284 ?resize@?$vector@VCHeroMarriageInfo@@V?$allocator@VCHeroMarriageInfo@@@std@@@std@@QAEXI@Z),
//   engine/CHeroMarriageInfo.h and engine/CPersistTraits.h (the primary template's TransferBinaryIn(CMemoryDataInputStream&, T&),
//   0x0057F9E9 ?TransferBinaryIn@?$CPersistTraits@VCHeroMarriageInfo@@@@QAEXAAVCMemoryDataInputStream@@AAVCHeroMarriageInfo@@@Z).
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_ONE_DECL
#define FABLE_RETAIL_GFSERIALISEVECTORBINARYIN
#include "engine/CMemoryDataInputStream.h"
#include "engine/CDataOutputStream.h"
#include "stlport/fable_containers.h"
#include "engine/CHeroMarriageInfo.h"
#include "engine/CPersistTraits.h"
// Size TU pragmas after the includes (F519-3, GOTCHAS: the header inline bodies keep their /O2 form).
#pragma optimize("y", off)
#pragma optimize("s", on)

template void FABLE_FASTCALL GFSerialiseVectorBinaryIn<CHeroMarriageInfo>(CMemoryDataInputStream& is, std::vector<CHeroMarriageInfo>& vec);
