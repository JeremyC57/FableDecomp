// GFSerialiseVectorBinaryOut<C2DVector>(CDataOutputStream& stream, std::vector<C2DVector>& value) -- write the element count, then every element
// Leaf: ??$GFSerialiseVectorBinaryOut@VC2DVector@@@@YIXAAVCDataOutputStream@@AAV?$vector@VC2DVector@@V?$allocator@VC2DVector@@@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00475DC7, __fastcall (stream in ecx, vector in edx), plain `ret`, unaligned (size TU): count through WriteSLONG 0x00993EB0, then each 8-byte element through Write2DVector 0x00993F90 (CPersistTraits<C2DVector>, opt-in FABLE_RETAIL_CPERSISTTRAITS_VECTOR_DEFAULT_PASS26).
// Name: Ego_r.pdb + FableWin.pdb; symbol map P2 (byt,cf,cdxr) agrees. Placement: the GFSerialiseVectorBinaryOut instances are byte-identical across element types of one size, so the
//   instance comes from this address's callers, which bind this exact spelling: 0x00475D99 (TransferVector<C2DVector>).
// Callee respells: ?WriteCount@GFSerialiser@@QAEXH@Z -> WriteSLONG (0x00993EB0) and ?WriteElem_00993f90@GFSerialiser@@QAEXPAVC2DVector@@@Z -> Write2DVector (0x00993F90), both made-up spellings.
// Shape: the shared template body in engine/CPersistContext.h (opt-in FABLE_RETAIL_GFSERIALISEVECTORBINARYOUT_BODY, CX1 GFSER_1 form);
//   this row is the explicit instantiation for its T. Was the made-up ?GFSerialiseVectorBinaryOut_C2DVector@@YIXPAUGFSerialiser@@PAX@Z.
#define FABLE_RETAIL_GFSERIALISEVECTORBINARYOUT_BODY
#include "engine/CDataOutputStream.h"
#include "stlport/fable_containers.h"
#define FABLE_RETAIL_CPERSISTTRAITS_VECTOR_DEFAULT_PASS26
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#define FABLE_RETAIL_CDATAINPUTSTREAM_READ2DVECTOR
#define FABLE_RETAIL_C2DVECTOR
#include "engine/C2DVector.h"
#include "engine/CMemoryDataInputStream.h"
#include "engine/CPersistContext.h"
#pragma optimize("s",on)   // the instance only: the inline helpers it pulls in keep the speed form
template void FABLE_FASTCALL GFSerialiseVectorBinaryOut<C2DVector>(CDataOutputStream& stream, std::vector<C2DVector>& value);
