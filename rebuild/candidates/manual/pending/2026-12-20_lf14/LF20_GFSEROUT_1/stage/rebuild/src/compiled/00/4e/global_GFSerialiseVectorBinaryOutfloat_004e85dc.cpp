// GFSerialiseVectorBinaryOut<EVillageTaskType>(CDataOutputStream& stream, std::vector<EVillageTaskType>& value) -- write the element count, then every element
// Leaf: ??$GFSerialiseVectorBinaryOut@W4EVillageTaskType@@@@YIXAAVCDataOutputStream@@AAV?$vector@W4EVillageTaskType@@V?$allocator@W4EVillageTaskType@@@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004E85DC, __fastcall (stream in ecx, vector in edx), plain `ret`, unaligned (size TU): count, then each element through WriteSLONG 0x00993EB0.
// Name: FableWin.pdb (one PDB). Placement: the GFSerialiseVectorBinaryOut instances are byte-identical across element types of one size, so the
//   instance comes from this address's callers, which bind this exact spelling: 0x004E85AE (TransferVector<EVillageTaskType>, CVillageDef::Tasks).
// The symbol map has no name here (OPEN).
// Shape: the shared template body in engine/CPersistContext.h (opt-in FABLE_RETAIL_GFSERIALISEVECTORBINARYOUT_BODY, CX1 GFSER_1 form);
//   this row is the explicit instantiation for its T. Was the made-up ?GFSerialiseVectorBinaryOut_float@@YIXPAVCDataOutputStream@@PAX@Z.
#define FABLE_RETAIL_GFSERIALISEVECTORBINARYOUT_BODY
#include "engine/CDataOutputStream.h"
#include "stlport/fable_containers.h"
#define FABLE_RETAIL_BASE_OBJECT
#include "engine/CVillageTaskBase.h"
#include "engine/CPersistContext.h"
#pragma optimize("s",on)   // the instance only: the inline helpers it pulls in keep the speed form
template void FABLE_FASTCALL GFSerialiseVectorBinaryOut<EVillageTaskType>(CDataOutputStream& stream, std::vector<EVillageTaskType>& value);
