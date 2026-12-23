// GFSerialiseMapBinaryOut<long, EIdleStateGroup, std::less<EIdleStateGroup> >(CDataOutputStream& os, const map<EIdleStateGroup, long>& m) -- writes the entry count, then every key and value in key order
// Leaf: ??$GFSerialiseMapBinaryOut@JW4EIdleStateGroup@@U?$less@W4EIdleStateGroup@@@std@@@@YIXAAVCDataOutputStream@@ABV?$map@W4EIdleStateGroup@@JU?$less@W4EIdleStateGroup@@@std@@V?$allocator@U?$pair@$$CBW4EIdleStateGroup@@J@std@@@3@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004E628D, 61 bytes, __fastcall (stream in ecx, map in edx), `ret`; a size-optimised TU (`pop ecx` after the increment).
// Name: FableWin.pdb names (one PDB) this instance by exactly this spelling; the only caller, CPersistContext::TransferMap<long, EIdleStateGroup> 0x004E6258, binds it.
// Body: engine/CPersistTraits.h (FABLE_RETAIL_GFSERIALISEMAPBINARYOUT). Callees: CDataOutputStream::WriteSLONG 0x00993EB0,
//   std::_Rb_global<bool>::_M_increment 0x004292C0.
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_INVENTORY_ITER_CALL_PASS29   // std::_Rb_global<bool>::_M_increment is called (0x004292C0)
#define FABLE_RETAIL_GFSERIALISEMAPBINARYOUT
enum EIdleStateGroup;   // Ego_r.pdb enum, declared as in the shared class headers; only its type is needed
#include "engine/CDataOutputStream.h"
#include "engine/CPersistTraits.h"
#pragma optimize("s", on)

template void __fastcall GFSerialiseMapBinaryOut<long, EIdleStateGroup, std::less<EIdleStateGroup> >(
    CDataOutputStream&, const std::map<EIdleStateGroup, long, std::less<EIdleStateGroup>, std::allocator<std::pair<const EIdleStateGroup, long> > >&);
