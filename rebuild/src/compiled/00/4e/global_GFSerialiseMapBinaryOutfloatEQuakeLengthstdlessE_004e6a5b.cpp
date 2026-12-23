// GFSerialiseMapBinaryOut<float, EQuakeLength, std::less<EQuakeLength> >(CDataOutputStream& os, const map<EQuakeLength, float>& m) -- writes the entry count, then every key and value in key order
// Leaf: ??$GFSerialiseMapBinaryOut@MW4EQuakeLength@@U?$less@W4EQuakeLength@@@std@@@@YIXAAVCDataOutputStream@@ABV?$map@W4EQuakeLength@@MU?$less@W4EQuakeLength@@@std@@V?$allocator@U?$pair@$$CBW4EQuakeLength@@M@std@@@3@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004E6A5B, 61 bytes, __fastcall (stream in ecx, map in edx), `ret`; a size-optimised TU (`pop ecx` after the increment).
// Name: Ego_r.pdb and FableWin.pdb name this instance by exactly this spelling; the only caller, CPersistContext::TransferMap<float, EQuakeLength> 0x004E6A26, binds it.
// Body: engine/CPersistTraits.h (FABLE_RETAIL_GFSERIALISEMAPBINARYOUT). Callees: CDataOutputStream::WriteSLONG 0x00993EB0, WriteFloat 0x00993EE0,
//   std::_Rb_global<bool>::_M_increment 0x004292C0.
#define FABLE_RETAIL_CPERSISTTRAITS_FLOAT_CLASS
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_INVENTORY_ITER_CALL_PASS29   // std::_Rb_global<bool>::_M_increment is called (0x004292C0)
#define FABLE_RETAIL_GFSERIALISEMAPBINARYOUT
enum EQuakeLength;   // Ego_r.pdb enum, declared as in the shared class headers; only its type is needed
#include "engine/CDataOutputStream.h"
#include "engine/CPersistTraits.h"
#pragma optimize("s", on)

template void __fastcall GFSerialiseMapBinaryOut<float, EQuakeLength, std::less<EQuakeLength> >(
    CDataOutputStream&, const std::map<EQuakeLength, float, std::less<EQuakeLength>, std::allocator<std::pair<const EQuakeLength, float> > >&);
