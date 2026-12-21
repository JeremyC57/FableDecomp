// GFSerialiseVectorBinaryOut<CDefString>(CDataOutputStream& stream, std::vector<CDefString>& value) -- write the element count, then every element
// Leaf: ??$GFSerialiseVectorBinaryOut@VCDefString@@@@YIXAAVCDataOutputStream@@AAV?$vector@VCDefString@@V?$allocator@VCDefString@@@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00465820, __fastcall (stream in ecx, vector in edx), plain `ret`, unaligned (size TU): count, then each element through CDefString::TransferBinaryOut (inline: WriteSLONG 0x00993EB0 of the def index).
// Name: FableWin.pdb (one PDB; the const-vector overload is 0x004E95F5). Placement: the GFSerialiseVectorBinaryOut instances are byte-identical across element types of one size, so the
//   instance comes from this address's callers, which bind this exact spelling: 0x004657F2, 0x00675E20, 0x00F333B0 (TransferVector<CDefString> callers).
// The symbol map's P1a 'ref' name (<long>) is the twin propagation noted at 0x0046486F; not used.
// Shape: the shared template body in engine/CPersistContext.h (opt-in FABLE_RETAIL_GFSERIALISEVECTORBINARYOUT_BODY, CX1 GFSER_1 form);
//   this row is the explicit instantiation for its T. Was the made-up ?GFSerialiseVectorBinaryOut_float@@YIXPAVCDataOutputStream@@PAX@Z.
#define FABLE_RETAIL_GFSERIALISEVECTORBINARYOUT_BODY
#include "engine/CDataOutputStream.h"
#include "stlport/fable_containers.h"
#define FABLE_RETAIL_CCREATUREDEF_TRANSFER
#define FABLE_RETAIL_CDEFSTRING_TRANSFER
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "engine/CDefString.h"
#include "engine/CPersistContext.h"
#pragma optimize("s",on)   // the instance only: the inline helpers it pulls in keep the speed form
template void FABLE_FASTCALL GFSerialiseVectorBinaryOut<CDefString>(CDataOutputStream& stream, std::vector<CDefString>& value);
