// GFSerialiseMapBinaryOut<float, EObjectAugmentationType, std::less<EObjectAugmentationType> >(CDataOutputStream& os, const map<EObjectAugmentationType, float>& m) -- writes the entry count, then every key and value in key order
// Leaf: ??$GFSerialiseMapBinaryOut@MW4EObjectAugmentationType@@U?$less@W4EObjectAugmentationType@@@std@@@@YIXAAVCDataOutputStream@@ABV?$map@W4EObjectAugmentationType@@MU?$less@W4EObjectAugmentationType@@@std@@V?$allocator@U?$pair@$$CBW4EObjectAugmentationType@@M@std@@@3@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00461695, 61 bytes, __fastcall (stream in ecx, map in edx), `ret`; a size-optimised TU (`pop ecx` after the increment).
// Name: FableWin.pdb names (one PDB) this instance by exactly this spelling; the only caller, CPersistContext::TransferMap<float, EObjectAugmentationType> 0x00461660, binds it.
// Body: engine/CPersistTraits.h (FABLE_RETAIL_GFSERIALISEMAPBINARYOUT). Callees: CDataOutputStream::WriteSLONG 0x00993EB0, WriteFloat 0x00993EE0,
//   std::_Rb_global<bool>::_M_increment 0x004292C0.
#define FABLE_RETAIL_CPERSISTTRAITS_FLOAT_CLASS
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_INVENTORY_ITER_CALL_PASS29   // std::_Rb_global<bool>::_M_increment is called (0x004292C0)
#define FABLE_RETAIL_GFSERIALISEMAPBINARYOUT
#include "engine/EObjectAugmentationType.h"
#include "engine/CDataOutputStream.h"
#include "engine/CPersistTraits.h"
#pragma optimize("s", on)

template void __fastcall GFSerialiseMapBinaryOut<float, EObjectAugmentationType, std::less<EObjectAugmentationType> >(
    CDataOutputStream&, const std::map<EObjectAugmentationType, float, std::less<EObjectAugmentationType>, std::allocator<std::pair<const EObjectAugmentationType, float> > >&);
