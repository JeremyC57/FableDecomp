// GFSerialiseVectorBinaryOut<EOpinionAttitudeType>(CDataOutputStream& stream, std::vector<EOpinionAttitudeType>& value) -- write the element count, then every element as a signed long
// Leaf: ??$GFSerialiseVectorBinaryOut@W4EOpinionAttitudeType@@@@YIXAAVCDataOutputStream@@AAV?$vector@W4EOpinionAttitudeType@@V?$allocator@W4EOpinionAttitudeType@@@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004720F1, 50 bytes, __fastcall (stream in ecx, vector in edx), plain `ret`; size TU
//   (count = (finish - start) >> 2 through WriteSLONG 0x00993EB0, then `push [start + i*4]` through the same WriteSLONG).
// Identity: called only from TransferVector<EOpinionAttitudeType> 0x004720C3 (the save arm, 0x004720DE), whose landed object binds this
//   spelling (NF564's table line, witness 0x004720C3).
//   FableWin.pdb name ??$GFSerialiseVectorBinaryOut@W4EOpinionAttitudeType@@@@YIXAAVCDataOutputStream@@AAV?$vector@W4EOpinionAttitudeType@@V?$allocator@W4EOpinionAttitudeType@@@std@@@std@@@Z
//   (one PDB). The same 50 bytes are also at 0x00466A75 (the <long> instance): two template instances,
//   one name per address (NF529-1).
// NF566 (2026-12-01; F564-6): the member template body on the shared headers (engine/CDataOutputStream.h retail branch, engine/CPersistTraits.h
//   primary TransferBinaryOut `stream.WriteSLONG((long)value)`, STLport std::vector), explicitly instantiated for EOpinionAttitudeType.
//   Was the free stand-in ?GFSerialiseVectorBinaryOut_float@@YIXPAVCDataOutputStream@@PAX@Z (shared by 0x004720F1 and 0x00466A75).
// Callee: ?WriteSLONG@CDataOutputStream@@QAEXJ@Z 0x00993EB0.
#include "fable_compiler.h"
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_CPERSISTCONTEXT
#include "stlport/fable_containers.h"
#include "engine/CDataOutputStream.h"
#include "engine/CPersistContext.h"
#include "engine/CPersistTraits.h"
#include "engine/EOpinionAttitudeType.h"
#pragma optimize("s", on)

template <class T> void FABLE_FASTCALL GFSerialiseVectorBinaryOut(CDataOutputStream& stream, std::vector<T, std::allocator<T> >& value)
{
    CPersistTraits<T> traits;
    long count = value.size();
    stream.WriteSLONG(count);
    for (long i = 0; i < count; ++i)
        traits.TransferBinaryOut(stream, value[i]);
}

template void FABLE_FASTCALL GFSerialiseVectorBinaryOut<EOpinionAttitudeType>(CDataOutputStream& stream, std::vector<EOpinionAttitudeType, std::allocator<EOpinionAttitudeType> >& value);
