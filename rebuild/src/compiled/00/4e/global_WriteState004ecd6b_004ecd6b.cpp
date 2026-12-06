// GFSerialiseMapBinaryOut(CDataOutputStream&, const std::map<EOpinionAttitudeType,float>&) -- [instantiation <float,EOpinionAttitudeType,std::less<EOpinionAttitudeType> >] binary persist write of a map: the entry count, then every pair from begin() to end() through the key traits (WriteSLONG) and the value traits (WriteFloat)
// Leaf: ??$GFSerialiseMapBinaryOut@MW4EOpinionAttitudeType@@U?$less@W4EOpinionAttitudeType@@@std@@@@YIXAAVCDataOutputStream@@ABV?$map@W4EOpinionAttitudeType@@MU?$less@W4EOpinionAttitudeType@@@std@@V?$allocator@U?$pair@$$CBW4EOpinionAttitudeType@@M@std@@@3@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004ECD6B, 65 bytes, `__fastcall` (ecx = stream, edx = map), plain `ret`, size TU.
// Callees: CDataOutputStream::WriteSLONG 0x00993EB0 / WriteFloat 0x00993EE0 (both traits' writers inline), the out-of-line STLport
//   iterator increment _Rb_global<bool>::_M_increment 0x004292C0 (__cdecl, its argument popped into ecx).
// Identity: FableWin.pdb ??$GFSerialiseMapBinaryOut@MW4EOpinionAttitudeType@@U?$less@W4EOpinionAttitudeType@@@std@@@@YIXAAVCDataOutputStream@@ABV?$map@...@Z
//   (one PDB); bound by its callers 0x004ECD36 (TransferMap<float,EOpinionAttitudeType>) and 0x00679740 (COpinionReactionManagerDef::Transfer).
// PRIORITY def17 (DEF16): was the descriptive C stub WriteState_004ecd6b over a local STree / SNode / CDataOutputStream (DEF15 NAME_FIXES 6);
//   now the map writer template on the shared headers in the 0x006DC350 form (stlport/fable_map.h map, engine/CPersistTraits.h traits:
//   the generic enum writer and the float class specialisation, whose const float& writer is WriteFloat).
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_CPERSISTTRAITS
#define FABLE_RETAIL_CPERSISTTRAITS_FLOAT_CLASS
#include "engine/CDataOutputStream.h"
#include "stlport/fable_map.h"
#include "engine/EOpinionAttitudeType.h"
#include "engine/CPersistTraits.h"
// Size TU. The pragma follows the includes: the header's non-template inlines (e.g. _Rb_tree_base_iterator::operator!=, emitted as a
// pick-any copy of 0x0041C830) keep the /O2 bodies retail links, while this template instance takes the mode at the end of the TU.
#pragma optimize("s", on)

template <class V, class K, class C>
void __fastcall GFSerialiseMapBinaryOut(CDataOutputStream& stream, const std::map<K, V, C>& value)
{
    CPersistTraits<K> keyTraits;
    CPersistTraits<V> valueTraits;
    stream.WriteSLONG(value.size());
    for (typename std::map<K, V, C>::const_iterator it = value.begin(); it != value.end(); ++it) {
        keyTraits.TransferBinaryOut(stream, it->first);
        valueTraits.TransferBinaryOut(stream, it->second);
    }
}
template void __fastcall GFSerialiseMapBinaryOut<float, EOpinionAttitudeType, std::less<EOpinionAttitudeType> >(
    CDataOutputStream& stream, const std::map<EOpinionAttitudeType, float, std::less<EOpinionAttitudeType> >& value);
