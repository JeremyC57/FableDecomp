// GFSerialiseMapBinaryOut<long, EClothingSuitPart, std::less<EClothingSuitPart> >(CDataOutputStream& os, const map<EClothingSuitPart, long>& m) -- writes the entry count, then every key and value in key order
// Leaf: ??$GFSerialiseMapBinaryOut@JW4EClothingSuitPart@@U?$less@W4EClothingSuitPart@@@std@@@@YIXAAVCDataOutputStream@@ABV?$map@W4EClothingSuitPart@@JU?$less@W4EClothingSuitPart@@@std@@V?$allocator@U?$pair@$$CBW4EClothingSuitPart@@J@std@@@3@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004E5636, 61 bytes, __fastcall (stream in ecx, map in edx), `ret`; a size-optimised TU (`pop ecx` after the increment).
// Name: Ego_r.pdb and FableWin.pdb name this instance by exactly this spelling; the only caller, CPersistContext::TransferMap<long, EClothingSuitPart> 0x004E5601, binds it.
// Body: engine/CPersistTraits.h (FABLE_RETAIL_GFSERIALISEMAPBINARYOUT). Callees: CDataOutputStream::WriteSLONG 0x00993EB0,
//   std::_Rb_global<bool>::_M_increment 0x004292C0.
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_INVENTORY_ITER_CALL_PASS29   // std::_Rb_global<bool>::_M_increment is called (0x004292C0)
#define FABLE_RETAIL_GFSERIALISEMAPBINARYOUT
#include "engine/EClothingSuitPart.h"
#include "engine/CDataOutputStream.h"
#include "engine/CPersistTraits.h"
#pragma optimize("s", on)

template void __fastcall GFSerialiseMapBinaryOut<long, EClothingSuitPart, std::less<EClothingSuitPart> >(
    CDataOutputStream&, const std::map<EClothingSuitPart, long, std::less<EClothingSuitPart>, std::allocator<std::pair<const EClothingSuitPart, long> > >&);
