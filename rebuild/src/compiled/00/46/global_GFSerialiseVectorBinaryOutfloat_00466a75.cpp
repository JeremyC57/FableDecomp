// GFSerialiseVectorBinaryOut<long>(CDataOutputStream& stream, std::vector<long>& value) -- write the element count, then every element as a signed long
// Leaf: ??$GFSerialiseVectorBinaryOut@J@@YIXAAVCDataOutputStream@@AAV?$vector@JV?$allocator@J@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00466A75, 50 bytes, __fastcall (stream in ecx, vector in edx), plain `ret`; size TU
//   (count = (finish - start) >> 2 through WriteSLONG 0x00993EB0, then `push [start + i*4]` through the same WriteSLONG).
// Identity: called from TransferVector<long> 0x00466A47 (the save arm, 0x00466A62) and nine other retail sites (0x0058160C, 0x006751DC,
//   0x00675ECB, 0x00675EF6, 0x006D8F35, 0x006D8F60, 0x006D8F8B, 0x0074C615, 0x007B1F35); 0x00466A47 already binds this spelling.
//   FableWin.pdb name ??$GFSerialiseVectorBinaryOut@J@@YIXAAVCDataOutputStream@@AAV?$vector@JV?$allocator@J@std@@@std@@@Z
//   (one PDB). The same 50 bytes are also at 0x004720F1 (the <EOpinionAttitudeType> instance): two template instances,
//   one name per address (NF529-1).
// NF566 (2026-12-01; F564-6): the member template body on the shared headers (engine/CDataOutputStream.h retail branch, engine/CPersistTraits.h
//   primary TransferBinaryOut `stream.WriteSLONG((long)value)`, STLport std::vector), explicitly instantiated for long.
//   Was the free stand-in ?GFSerialiseVectorBinaryOut_float@@YIXPAVCDataOutputStream@@PAX@Z (shared by 0x004720F1 and 0x00466A75).
// Callee: ?WriteSLONG@CDataOutputStream@@QAEXJ@Z 0x00993EB0.
#include "fable_compiler.h"
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_CPERSISTCONTEXT
#include "stlport/fable_containers.h"
#include "engine/CDataOutputStream.h"
#include "engine/CPersistContext.h"
#include "engine/CPersistTraits.h"

#pragma optimize("s", on)

template <class T> void FABLE_FASTCALL GFSerialiseVectorBinaryOut(CDataOutputStream& stream, std::vector<T, std::allocator<T> >& value)
{
    CPersistTraits<T> traits;
    long count = value.size();
    stream.WriteSLONG(count);
    for (long i = 0; i < count; ++i)
        traits.TransferBinaryOut(stream, value[i]);
}

template void FABLE_FASTCALL GFSerialiseVectorBinaryOut<long>(CDataOutputStream& stream, std::vector<long, std::allocator<long> >& value);
