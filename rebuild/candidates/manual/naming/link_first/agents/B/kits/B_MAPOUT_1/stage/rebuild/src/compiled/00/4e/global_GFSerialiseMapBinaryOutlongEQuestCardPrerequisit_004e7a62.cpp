// GFSerialiseMapBinaryOut<long, EQuestCardPrerequisite, std::less<EQuestCardPrerequisite> >(CDataOutputStream& os, const map<EQuestCardPrerequisite, long>& m) -- writes the entry count, then every key and value in key order
// Leaf: ??$GFSerialiseMapBinaryOut@JW4EQuestCardPrerequisite@@U?$less@W4EQuestCardPrerequisite@@@std@@@@YIXAAVCDataOutputStream@@ABV?$map@W4EQuestCardPrerequisite@@JU?$less@W4EQuestCardPrerequisite@@@std@@V?$allocator@U?$pair@$$CBW4EQuestCardPrerequisite@@J@std@@@3@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004E7A62, 61 bytes, __fastcall (stream in ecx, map in edx), `ret`; a size-optimised TU (`pop ecx` after the increment).
// Name: FableWin.pdb names (one PDB) this instance by exactly this spelling; the only caller, CPersistContext::TransferMap<long, EQuestCardPrerequisite> 0x004E7A2D, binds it.
// Body: engine/CPersistTraits.h (FABLE_RETAIL_GFSERIALISEMAPBINARYOUT). Callees: CDataOutputStream::WriteSLONG 0x00993EB0,
//   std::_Rb_global<bool>::_M_increment 0x004292C0.
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_INVENTORY_ITER_CALL_PASS29   // std::_Rb_global<bool>::_M_increment is called (0x004292C0)
#define FABLE_RETAIL_GFSERIALISEMAPBINARYOUT
enum EQuestCardPrerequisite;   // Ego_r.pdb enum, declared as in the shared class headers; only its type is needed
#include "engine/CDataOutputStream.h"
#include "engine/CPersistTraits.h"
#pragma optimize("s", on)

template void __fastcall GFSerialiseMapBinaryOut<long, EQuestCardPrerequisite, std::less<EQuestCardPrerequisite> >(
    CDataOutputStream&, const std::map<EQuestCardPrerequisite, long, std::less<EQuestCardPrerequisite>, std::allocator<std::pair<const EQuestCardPrerequisite, long> > >&);
