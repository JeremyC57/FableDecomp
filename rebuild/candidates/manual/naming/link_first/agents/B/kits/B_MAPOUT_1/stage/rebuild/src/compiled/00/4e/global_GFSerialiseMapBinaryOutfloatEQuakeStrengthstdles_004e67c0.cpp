// GFSerialiseMapBinaryOut<float, EQuakeStrength, std::less<EQuakeStrength> >(CDataOutputStream& os, const map<EQuakeStrength, float>& m) -- writes the entry count, then every key and value in key order
// Leaf: ??$GFSerialiseMapBinaryOut@MW4EQuakeStrength@@U?$less@W4EQuakeStrength@@@std@@@@YIXAAVCDataOutputStream@@ABV?$map@W4EQuakeStrength@@MU?$less@W4EQuakeStrength@@@std@@V?$allocator@U?$pair@$$CBW4EQuakeStrength@@M@std@@@3@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004E67C0, 61 bytes, __fastcall (stream in ecx, map in edx), `ret`; a size-optimised TU (`pop ecx` after the increment).
// Name: FableWin.pdb names (one PDB) this instance by exactly this spelling; the only caller, CPersistContext::TransferMap<float, EQuakeStrength> 0x004E678B, binds it.
// Body: engine/CPersistTraits.h (FABLE_RETAIL_GFSERIALISEMAPBINARYOUT). Callees: CDataOutputStream::WriteSLONG 0x00993EB0, WriteFloat 0x00993EE0,
//   std::_Rb_global<bool>::_M_increment 0x004292C0.
#define FABLE_RETAIL_CPERSISTTRAITS_FLOAT_CLASS
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_INVENTORY_ITER_CALL_PASS29   // std::_Rb_global<bool>::_M_increment is called (0x004292C0)
#define FABLE_RETAIL_GFSERIALISEMAPBINARYOUT
enum EQuakeStrength;   // Ego_r.pdb enum, declared as in the shared class headers; only its type is needed
#include "engine/CDataOutputStream.h"
#include "engine/CPersistTraits.h"
#pragma optimize("s", on)

template void __fastcall GFSerialiseMapBinaryOut<float, EQuakeStrength, std::less<EQuakeStrength> >(
    CDataOutputStream&, const std::map<EQuakeStrength, float, std::less<EQuakeStrength>, std::allocator<std::pair<const EQuakeStrength, float> > >&);
