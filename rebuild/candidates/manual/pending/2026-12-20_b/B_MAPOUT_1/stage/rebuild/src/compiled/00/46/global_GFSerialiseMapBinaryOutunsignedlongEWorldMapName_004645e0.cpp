// GFSerialiseMapBinaryOut<unsigned long, EWorldMapNameGraphic, std::less<EWorldMapNameGraphic> >(CDataOutputStream& os, const map<EWorldMapNameGraphic, unsigned long>& m) -- writes the entry count, then every key and value in key order
// Leaf: ??$GFSerialiseMapBinaryOut@KW4EWorldMapNameGraphic@@U?$less@W4EWorldMapNameGraphic@@@std@@@@YIXAAVCDataOutputStream@@ABV?$map@W4EWorldMapNameGraphic@@KU?$less@W4EWorldMapNameGraphic@@@std@@V?$allocator@U?$pair@$$CBW4EWorldMapNameGraphic@@K@std@@@3@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004645E0, 61 bytes, __fastcall (stream in ecx, map in edx), `ret`; a size-optimised TU (`pop ecx` after the increment).
// Name: FableWin.pdb names (one PDB) this instance by exactly this spelling; the only caller, CPersistContext::TransferMap<unsigned long, EWorldMapNameGraphic> 0x004645AB, binds it.
// Body: engine/CPersistTraits.h (FABLE_RETAIL_GFSERIALISEMAPBINARYOUT). Callees: CDataOutputStream::WriteSLONG 0x00993EB0,
//   std::_Rb_global<bool>::_M_increment 0x004292C0.
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_INVENTORY_ITER_CALL_PASS29   // std::_Rb_global<bool>::_M_increment is called (0x004292C0)
#define FABLE_RETAIL_GFSERIALISEMAPBINARYOUT
enum EWorldMapNameGraphic;   // Ego_r.pdb enum, declared as in the shared class headers; only its type is needed
#include "engine/CDataOutputStream.h"
#include "engine/CPersistTraits.h"
#pragma optimize("s", on)

template void __fastcall GFSerialiseMapBinaryOut<unsigned long, EWorldMapNameGraphic, std::less<EWorldMapNameGraphic> >(
    CDataOutputStream&, const std::map<EWorldMapNameGraphic, unsigned long, std::less<EWorldMapNameGraphic>, std::allocator<std::pair<const EWorldMapNameGraphic, unsigned long> > >&);
