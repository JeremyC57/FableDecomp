// GFSerialiseVectorBinaryOut<CRGBColour>(CDataOutputStream& stream, std::vector<CRGBColour>& value) -- write the element count, then every element
// Leaf: ??$GFSerialiseVectorBinaryOut@VCRGBColour@@@@YIXAAVCDataOutputStream@@AAV?$vector@VCRGBColour@@V?$allocator@VCRGBColour@@@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00468EE2, __fastcall (stream in ecx, vector in edx), plain `ret`, unaligned (size TU): count through WriteSLONG 0x00993EB0, then each element through WriteColour 0x00993F30 (CPersistTraits<CRGBColour>, opt-in FABLE_RETAIL_PASS22_CPSCLIGHT_DATABASE_SERIALISE).
// Name: Ego_r.pdb + FableWin.pdb; symbol map P2 (byt,cf,cdxr) agrees. Placement: the GFSerialiseVectorBinaryOut instances are byte-identical across element types of one size, so the
//   instance comes from this address's callers, which bind this exact spelling: 0x00468EB4 (TransferVector<CRGBColour>).
// Callee respell: the count write was the made-up ?WriteCount@GFSerialiser@@QAEXH@Z (0x00993EB0's own spelling is WriteSLONG).
// Shape: the shared template body in engine/CPersistContext.h (opt-in FABLE_RETAIL_GFSERIALISEVECTORBINARYOUT_BODY, CX1 GFSER_1 form);
//   this row is the explicit instantiation for its T. Was the made-up ?GFSerialiseVectorBinaryOut_C2DVector@@YIXPAUGFSerialiser@@PAX@Z.
#define FABLE_RETAIL_GFSERIALISEVECTORBINARYOUT_BODY
#include "engine/CDataOutputStream.h"
#include "stlport/fable_containers.h"
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#define FABLE_RETAIL_PASS22_CPSCLIGHT_DATABASE_SERIALISE
#include "fable_string.h"
#include "engine/CRGBColour.h"
#include "engine/CPersistContext.h"
#pragma optimize("s",on)   // the instance only: the inline helpers it pulls in keep the speed form
template void FABLE_FASTCALL GFSerialiseVectorBinaryOut<CRGBColour>(CDataOutputStream& stream, std::vector<CRGBColour>& value);
