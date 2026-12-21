// GFSerialiseVectorBinaryOut<unsigned long>(CDataOutputStream& stream, std::vector<unsigned long>& value) -- write the element count, then every element
// Leaf: ??$GFSerialiseVectorBinaryOut@K@@YIXAAVCDataOutputStream@@AAV?$vector@KV?$allocator@K@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0046486F, __fastcall (stream in ecx, vector in edx), plain `ret`, unaligned (size TU): count, then each element through WriteSLONG 0x00993EB0 (primary CPersistTraits<T> writer).
// Name: FableWin.pdb (one PDB). Placement: the GFSerialiseVectorBinaryOut instances are byte-identical across element types of one size, so the
//   instance comes from this address's callers, which bind this exact spelling: 0x00464841 TransferVector<unsigned long> (save arm) and 0x005E9840 (map P1 trk: TransferVector<unsigned long>).
// The symbol map's P1a 'ref' name for this address (<long>) is the byte-identical twin's: <long> is landed at 0x00466A75 and the map gives 0x00465820 the same <long> name, so it is not used (map ruling: never from the map alone for twins); this address's callers are TransferVector<unsigned long>.
// Shape: the shared template body in engine/CPersistContext.h (opt-in FABLE_RETAIL_GFSERIALISEVECTORBINARYOUT_BODY, CX1 GFSER_1 form);
//   this row is the explicit instantiation for its T. Was the made-up ?GFSerialiseVectorBinaryOut_float@@YIXPAVCDataOutputStream@@PAX@Z.
#define FABLE_RETAIL_GFSERIALISEVECTORBINARYOUT_BODY
#include "engine/CDataOutputStream.h"
#include "stlport/fable_containers.h"

#include "engine/CPersistContext.h"
#pragma optimize("s",on)   // the instance only: the inline helpers it pulls in keep the speed form
template void FABLE_FASTCALL GFSerialiseVectorBinaryOut<unsigned long>(CDataOutputStream& stream, std::vector<unsigned long>& value);
