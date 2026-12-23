// GFSerialiseMapBinaryOut<long, long, std::less<long> >(CDataOutputStream& os, const map<long, long>& m) -- writes the entry count, then every key and value in key order
// Leaf: ??$GFSerialiseMapBinaryOut@JJU?$less@J@std@@@@YIXAAVCDataOutputStream@@ABV?$map@JJU?$less@J@std@@V?$allocator@U?$pair@$$CBJJ@std@@@2@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004E52B3, 61 bytes, __fastcall (stream in ecx, map in edx), `ret`; a size-optimised TU (`pop ecx` after the increment).
// Name: Ego_r.pdb and FableWin.pdb name this instance by exactly this spelling; the only caller, CPersistContext::TransferMap<long, long> 0x004E527E, binds it.
// Body: engine/CPersistTraits.h (FABLE_RETAIL_GFSERIALISEMAPBINARYOUT). Callees: CDataOutputStream::WriteSLONG 0x00993EB0,
//   std::_Rb_global<bool>::_M_increment 0x004292C0.
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_INVENTORY_ITER_CALL_PASS29   // std::_Rb_global<bool>::_M_increment is called (0x004292C0)
#define FABLE_RETAIL_GFSERIALISEMAPBINARYOUT
#include "engine/CDataOutputStream.h"
#include "engine/CPersistTraits.h"
#pragma optimize("s", on)

template void __fastcall GFSerialiseMapBinaryOut<long, long, std::less<long> >(
    CDataOutputStream&, const std::map<long, long, std::less<long>, std::allocator<std::pair<const long, long> > >&);
