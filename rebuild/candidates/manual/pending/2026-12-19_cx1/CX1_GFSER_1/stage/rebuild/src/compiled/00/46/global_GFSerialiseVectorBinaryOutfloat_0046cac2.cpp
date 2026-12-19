// GFSerialiseVectorBinaryOut(CDataOutputStream& out, std::vector<EActionRegisteredType>& v) -- write the element count, then every element as a long
// Leaf: ??$GFSerialiseVectorBinaryOut@W4EActionRegisteredType@@@@YIXAAVCDataOutputStream@@AAV?$vector@W4EActionRegisteredType@@V?$allocator@W4EActionRegisteredType@@@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0046CAC2, 50 bytes, `__fastcall` (stream in ecx, vector in edx), plain `ret`.
// Names (CX1, link-first group 1): FableWin.pdb 0x019DBA77 (one PDB). Four rows have these bytes; which element type each one is follows from
//   the address order: the retail neighbours are CCombatSequenceDef::Transfer 0x0046C6F0 and the vector<EActionRegisteredType> erase 0x0046CBC2; FableWin has the same run (the CCombatSequence GetDefaultVal / Transfer instances, this, GFSerialiseVectorBinaryIn<EActionRegisteredType>).
// Callees: CDataOutputStream::WriteSLONG(long) 0x00993EB0 (count, then each element).
// Shape: the shared template body in engine/CPersistContext.h (opt-in FABLE_RETAIL_GFSERIALISEVECTORBINARYOUT_BODY): a CPersistTraits<T> local,
//   the count as a long, then traits.TransferBinaryOut(stream, element) per element; this row is the explicit instantiation for its T.
#define FABLE_RETAIL_GFSERIALISEVECTORBINARYOUT_BODY
#include "engine/CDataOutputStream.h"
#include "stlport/fable_containers.h"
#include "engine/EActionRegisteredType.h"
#include "engine/CPersistContext.h"
#pragma optimize("s",on)   // the instance only: the inline helpers it pulls in (CDefString() = 0x0042D9D0) keep the speed form
template void FABLE_FASTCALL GFSerialiseVectorBinaryOut<EActionRegisteredType>(CDataOutputStream& stream, std::vector<EActionRegisteredType>& value);
