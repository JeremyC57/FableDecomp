// CPersistContext::TransferMap<float, EObjectAugmentationType>(map<EObjectAugmentationType, float>& map) -- unnamed binary-only map transfer: CRC check, then the binary map reader (Mode 2) or writer (Mode 3)
// Leaf: ??$TransferMap@MW4EObjectAugmentationType@@@CPersistContext@@QAEXAAV?$map@W4EObjectAugmentationType@@MU?$less@W4EObjectAugmentationType@@@std@@V?$allocator@U?$pair@$$CBW4EObjectAugmentationType@@M@std@@@3@@std@@@Z
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) @ 0x00461660, 53 bytes, `ret 4`; ecx = the context, one pushed map address; no frame.
// Identity (V = float, K = EObjectAugmentationType): CArmourDef::Transfer +0x3C (map<EObjectAugmentationType,float>).
//   Ego_r.pdb / FableWin.pdb name the named form ??$TransferMap@MW4EObjectAugmentationType@@@CPersistContext@@QAEXPBDAAV?$map@... for this map, and
//   both stream helpers this row calls: GFSerialiseMapBinaryOut<float,EObjectAugmentationType,less> 0x00461695 (mode 3, the save stream) and
//   GFSerialiseMapBinaryIn<float,EObjectAugmentationType,less> 0x004616D6 (mode 2, the load stream), __fastcall (stream ecx, map edx). The one-argument
//   parameter list is the established descriptive spelling of the unnamed retail-only transfer family (engine/CPersistContext.h
//   `TransferMap(map&)`, the sibling of the landed `Transfer(T&)` rows 0x00431020 / 0x00431143): no PDB carries it (descriptive, NOTES).
// Body: CheckCRC("") (0x00404500, the pooled empty literal 0x0122D70E), then the Mode switch (`dec;dec;je / dec;jne`).
//   Text: engine/CPersistContext.h (FABLE_RETAIL_CPERSISTCONTEXT_TRANSFERMAP_BINARY_BODY).
// The function stands in the unit of CArmourDef's constructor 0x00458573, which is included here (class table, slot 18, Transfer, TransferMap, GFSerialiseMapBinaryOut).
#include "../src/compiled/00/45/CArmourDef_CArmourDef_00458573.cpp"
