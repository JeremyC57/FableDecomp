// GFSerialiseVectorBinaryOut<ECreatureGeneratorGenerateType>(CDataOutputStream& stream, std::vector<ECreatureGeneratorGenerateType>& value) -- write the element count, then every element
// Leaf: ??$GFSerialiseVectorBinaryOut@W4ECreatureGeneratorGenerateType@@@@YIXAAVCDataOutputStream@@AAV?$vector@W4ECreatureGeneratorGenerateType@@V?$allocator@W4ECreatureGeneratorGenerateType@@@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00469728, __fastcall (stream in ecx, vector in edx), plain `ret`, unaligned (size TU): count, then each element through WriteSLONG 0x00993EB0.
// Name: Ego_r.pdb + FableWin.pdb. Placement: the GFSerialiseVectorBinaryOut instances are byte-identical across element types of one size, so the
//   instance comes from this address's callers, which bind this exact spelling: 0x004696FA (CCreatureGenerationFamilyDef's TransferVector<ECreatureGeneratorGenerateType>).
// The symbol map has no name here (OPEN).
// Shape: the shared template body in engine/CPersistContext.h (opt-in FABLE_RETAIL_GFSERIALISEVECTORBINARYOUT_BODY, CX1 GFSER_1 form);
//   this row is the explicit instantiation for its T. Was the made-up ?GFSerialiseVectorBinaryOut_float@@YIXPAVCDataOutputStream@@PAX@Z.
#define FABLE_RETAIL_GFSERIALISEVECTORBINARYOUT_BODY
#include "engine/CDataOutputStream.h"
#include "stlport/fable_containers.h"
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_GENERATOR_CREATE_PASS29
#include "engine/CCreatureGenerationFamilyDef.h"
#include "engine/CPersistContext.h"
#pragma optimize("s",on)   // the instance only: the inline helpers it pulls in keep the speed form
template void FABLE_FASTCALL GFSerialiseVectorBinaryOut<ECreatureGeneratorGenerateType>(CDataOutputStream& stream, std::vector<ECreatureGeneratorGenerateType>& value);
