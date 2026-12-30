// GFSerialiseMapBinaryOut<float, EObjectAugmentationType, std::less<EObjectAugmentationType> >(CDataOutputStream& os, const map<EObjectAugmentationType, float>& m) -- writes the entry count, then every key and value in key order
// Leaf: ??$GFSerialiseMapBinaryOut@MW4EObjectAugmentationType@@U?$less@W4EObjectAugmentationType@@@std@@@@YIXAAVCDataOutputStream@@ABV?$map@W4EObjectAugmentationType@@MU?$less@W4EObjectAugmentationType@@@std@@V?$allocator@U?$pair@$$CBW4EObjectAugmentationType@@M@std@@@3@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00461695, 65 bytes, __fastcall (stream in ecx, map in edx), `ret`; a size-optimised TU (`pop ecx` after the increment).
// Name: FableWin.pdb names (one PDB) this instance by exactly this spelling; the only caller, CPersistContext::TransferMap<float, EObjectAugmentationType> 0x00461660, binds it.
// Body: engine/CPersistTraits.h (FABLE_RETAIL_GFSERIALISEMAPBINARYOUT). Callees: CDataOutputStream::WriteSLONG 0x00993EB0, WriteFloat 0x00993EE0,
//   std::_Rb_global<bool>::_M_increment 0x004292C0.
// The function stands in the unit of CArmourDef's constructor 0x00458573, which is included here (class table, slot 18, Transfer, TransferMap, GFSerialiseMapBinaryOut).
#include "../src/compiled/00/45/CArmourDef_CArmourDef_00458573.cpp"
