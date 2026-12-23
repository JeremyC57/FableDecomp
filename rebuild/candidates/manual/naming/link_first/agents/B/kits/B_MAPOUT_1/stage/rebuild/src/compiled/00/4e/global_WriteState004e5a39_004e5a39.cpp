// GFSerialiseMapBinaryOut<long, CDefString, CCompareDefString<long> >(CDataOutputStream& os, const map<CDefString, long>& m) -- writes the entry count, then every key and value in key order
// Leaf: ??$GFSerialiseMapBinaryOut@JVCDefString@@V?$CCompareDefString@J@@@@YIXAAVCDataOutputStream@@ABV?$map@VCDefString@@JV?$CCompareDefString@J@@V?$allocator@U?$pair@$$CBVCDefString@@J@std@@@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004E5A39, 61 bytes, __fastcall (stream in ecx, map in edx), `ret`; a size-optimised TU (`pop ecx` after the increment).
// Name: FableWin.pdb names (one PDB) this instance by exactly this spelling; the only caller, CPersistContext::Transfer<CFireEffectCreationSet> 0x004E59E1, binds it.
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
#define FABLE_RETAIL_CDEFSTRING_COMPARE_FRIEND
#include "engine/CFireEffectCreationSet.h"
#include "engine/CPersistTraits.h"
#pragma optimize("s", on)

template void __fastcall GFSerialiseMapBinaryOut<long, CDefString, CCompareDefString<long> >(
    CDataOutputStream&, const std::map<CDefString, long, CCompareDefString<long>, std::allocator<std::pair<const CDefString, long> > >&);
