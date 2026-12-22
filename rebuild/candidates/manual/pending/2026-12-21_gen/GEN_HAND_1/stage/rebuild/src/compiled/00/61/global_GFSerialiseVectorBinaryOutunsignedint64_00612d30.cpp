// GFSerialiseVectorBinaryOut<unsigned __int64>(CDataOutputStream& stream, std::vector<unsigned __int64>& value) -- write the element count, then every value
// Leaf: ??$GFSerialiseVectorBinaryOut@_K@@YIXAAVCDataOutputStream@@AAV?$vector@_KV?$allocator@_K@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00612D30, 60 bytes, __fastcall (stream in ecx, vector in edx), plain `ret`.
// Identity: in the PDB name sets (Ego_r.pdb, FableWin.pdb). Its one caller is CPersistContext::TransferVector<unsigned __int64> 0x006192F0.
// Callees: CDataOutputStream::WriteSLONG 0x00993EB0, WriteUHUGE 0x00993EC0 (the inline CPersistTraits<unsigned __int64>::TransferBinaryOut).
// Body: engine/CPersistContext.h's shared GFSerialiseVectorBinaryOut body opt-in, explicitly instantiated. Speed TU, no pragma.
// Naming (GEN5, 2026-12-21, hand kit 1): the self was the stand-in ??$GFSerialiseVectorBinaryOut@_K@@YIXAAVCDataOutputStream@@AAV?$vector@_K@std@@@Z.
#define FABLE_RETAIL_GFSERIALISEVECTORBINARYOUT_BODY
#include "engine/CDataOutputStream.h"
#include "stlport/fable_containers.h"
#include "engine/CPersistContext.h"

template void FABLE_FASTCALL GFSerialiseVectorBinaryOut<unsigned __int64>(CDataOutputStream& stream, std::vector<unsigned __int64>& value);
