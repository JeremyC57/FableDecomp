// GFSerialiseMapBinaryOut<CDefString, EObjectAugmentationType, std::less<EObjectAugmentationType> >(CDataOutputStream& os, const map<EObjectAugmentationType, CDefString>& m) -- writes the entry count, then every key and value in key order
// Leaf: ??$GFSerialiseMapBinaryOut@VCDefString@@W4EObjectAugmentationType@@U?$less@W4EObjectAugmentationType@@@std@@@@YIXAAVCDataOutputStream@@ABV?$map@W4EObjectAugmentationType@@VCDefString@@U?$less@W4EObjectAugmentationType@@@std@@V?$allocator@U?$pair@$$CBW4EObjectAugmentationType@@VCDefString@@@std@@@4@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004EC62F, 61 bytes, __fastcall (stream in ecx, map in edx), `ret`; a size-optimised TU (`pop ecx` after the increment).
// Name: FableWin.pdb names (one PDB) this instance by exactly this spelling; the only caller, CPersistContext::TransferMap<CDefString, EObjectAugmentationType> 0x004EC5FA, binds it.
// Body: engine/CPersistTraits.h (FABLE_RETAIL_GFSERIALISEMAPBINARYOUT). Callees: CDataOutputStream::WriteSLONG 0x00993EB0 (a CDefString writes its table position),
//   std::_Rb_global<bool>::_M_increment 0x004292C0.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCREATUREDEF_TRANSFER   // CDefString::TransferBinaryOut and its traits
#define FABLE_RETAIL_CDEFSTRING_TRANSFER
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_INVENTORY_ITER_CALL_PASS29   // std::_Rb_global<bool>::_M_increment is called (0x004292C0)
#define FABLE_RETAIL_GFSERIALISEMAPBINARYOUT
#include "engine/CDataOutputStream.h"
#include "engine/EObjectAugmentationType.h"
#include "engine/CPersistTraits.h"
#pragma optimize("s", on)

template void __fastcall GFSerialiseMapBinaryOut<CDefString, EObjectAugmentationType, std::less<EObjectAugmentationType> >(
    CDataOutputStream&, const std::map<EObjectAugmentationType, CDefString, std::less<EObjectAugmentationType>, std::allocator<std::pair<const EObjectAugmentationType, CDefString> > >&);
