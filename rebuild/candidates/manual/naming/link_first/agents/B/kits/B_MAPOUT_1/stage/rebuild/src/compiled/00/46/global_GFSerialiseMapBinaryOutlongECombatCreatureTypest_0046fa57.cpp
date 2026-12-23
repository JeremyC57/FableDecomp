// GFSerialiseMapBinaryOut<long, ECombatCreatureType, std::less<ECombatCreatureType> >(CDataOutputStream& os, const map<ECombatCreatureType, long>& m) -- writes the entry count, then every key and value in key order
// Leaf: ??$GFSerialiseMapBinaryOut@JW4ECombatCreatureType@@U?$less@W4ECombatCreatureType@@@std@@@@YIXAAVCDataOutputStream@@ABV?$map@W4ECombatCreatureType@@JU?$less@W4ECombatCreatureType@@@std@@V?$allocator@U?$pair@$$CBW4ECombatCreatureType@@J@std@@@3@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0046FA57, 61 bytes, __fastcall (stream in ecx, map in edx), `ret`; a size-optimised TU (`pop ecx` after the increment).
// Name: FableWin.pdb names (one PDB) this instance by exactly this spelling; the only caller, CPersistContext::TransferMap<long, ECombatCreatureType> 0x0046FA22, binds it.
// Body: engine/CPersistTraits.h (FABLE_RETAIL_GFSERIALISEMAPBINARYOUT). Callees: CDataOutputStream::WriteSLONG 0x00993EB0,
//   std::_Rb_global<bool>::_M_increment 0x004292C0.
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_INVENTORY_ITER_CALL_PASS29   // std::_Rb_global<bool>::_M_increment is called (0x004292C0)
#define FABLE_RETAIL_GFSERIALISEMAPBINARYOUT
#include "engine/ECombatCreatureType.h"
#include "engine/CDataOutputStream.h"
#include "engine/CPersistTraits.h"
#pragma optimize("s", on)

template void __fastcall GFSerialiseMapBinaryOut<long, ECombatCreatureType, std::less<ECombatCreatureType> >(
    CDataOutputStream&, const std::map<ECombatCreatureType, long, std::less<ECombatCreatureType>, std::allocator<std::pair<const ECombatCreatureType, long> > >&);
