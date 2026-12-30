// GFSerialiseVectorBinaryOut<int>(CDataOutputStream& out, std::vector<int>& v) -- write the element count, then every element as a long
// Leaf: ??$GFSerialiseVectorBinaryOut@H@@YIXAAVCDataOutputStream@@AAV?$vector@HV?$allocator@H@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005665B0, 55 bytes, `__fastcall` (stream in ecx, vector in edx), plain `ret`.
// Identity (proven): FableWin.pdb names this instance; its only caller is CPersistContext::TransferVector<int> 0x00569F20, whose text wrapper has the RTTI name
//   .?AV?$CPersistContext_TransferableVector@H@@ in Fable.exe (vtable 0x0124C5CC). The row had the element CTCHeroOnlineScoreboard::EOnlineScoreboardActivity.
// Callee: CDataOutputStream::WriteSLONG(long) 0x00993EB0 (count, then each element).
// Shape: the shared template body in engine/CPersistContext.h (opt-in FABLE_RETAIL_GFSERIALISEVECTORBINARYOUT_BODY): a CPersistTraits<T> local,
//   the count as a long, then traits.TransferBinaryOut(stream, element) for each element; this row is the explicit instantiation for int.
#define FABLE_RETAIL_GFSERIALISEVECTORBINARYOUT_BODY
#include "engine/CDataOutputStream.h"
#include "stlport/fable_containers.h"
#include "engine/CPersistContext.h"
template void FABLE_FASTCALL GFSerialiseVectorBinaryOut<int>(CDataOutputStream& stream, std::vector<int>& value);
