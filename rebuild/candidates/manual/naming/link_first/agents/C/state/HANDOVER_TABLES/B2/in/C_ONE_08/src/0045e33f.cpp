// GFSerialiseMapBinaryOut(CDataOutputStream& out, const std::map<EOpinionDeedType, bool>& m) -- write the count, then every (key, flag)
// Leaf: ??$GFSerialiseMapBinaryOut@_NW4EOpinionDeedType@@U?$less@W4EOpinionDeedType@@@std@@@@YIXAAVCDataOutputStream@@ABV?$map@W4EOpinionDeedType@@_NU?$less@W4EOpinionDeedType@@@std@@V?$allocator@U?$pair@$$CBW4EOpinionDeedType@@_N@std@@@3@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0045E33F, 64 bytes, `__fastcall` (stream in ecx, map in edx), plain `ret` (size-optimised module).
// Identity (proven): reached through 0x0045E30A from COpinionDeedMaskDef::Transfer 0x0045E2E9: Ego_r.pdb COpinionDeedMaskDef::DeedEnabled is map<EOpinionDeedType, bool>; Ego_r.pdb ??$GFSerialiseMapBinaryOut@_NW4EOpinionDeedType@@....
// Callees: CDataOutputStream::WriteSLONG 0x00993EB0, CDataOutputStream::WriteEBOOL 0x00993E30, std::_Rb_global<bool>::_M_increment
//   0x004292C0 (cdecl).
// Shape (family M044, representative 0x0045DF1E): as M024 (traits objects, count, per-node key/value) -- the enum and bool
//   traits have no state to construct, so no frame; the bool is widened with `xor eax,eax ; mov al,[esi+14h]` (`optimize("s")`).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_CPERSISTTRAITS
#define FABLE_RETAIL_PASS22_CPSCLIGHT_DATABASE_SERIALISE
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27
#define FABLE_RETAIL_STLP_MAP
#include "fable_string.h"
#include "engine/CDataOutputStream.h"
#include "stlport/fable_map.h"
#include "engine/CPersistTraits.h"
#include "engine/EOpinionDeedType.h"
template <> class CPersistTraits<EOpinionDeedType> { public:
    void TransferBinaryOut(CDataOutputStream& stream, const EOpinionDeedType& value) const { stream.WriteSLONG((long)value); }
};
#pragma optimize("s", on)

template <class V, class K, class C>
void __fastcall GFSerialiseMapBinaryOut(CDataOutputStream& stream, const std::map<K, V, C>& value)
{
    CPersistTraits<K> keyTraits;
    CPersistTraits<V> valueTraits;
    stream.WriteSLONG(value.size());
    for (typename std::map<K, V, C>::const_iterator it = value.begin(); it != value.end(); it._M_node = std::_Rb_global_inst::_M_increment(it._M_node)) {   // ++it, without a size-mode copy of its operator (0x006856C0 is speed code)
        keyTraits.TransferBinaryOut(stream, it->first);
        valueTraits.TransferBinaryOut(stream, it->second);
    }
}

template void __fastcall GFSerialiseMapBinaryOut<bool, EOpinionDeedType, std::less<EOpinionDeedType> >(CDataOutputStream& stream, const std::map<EOpinionDeedType, bool, std::less<EOpinionDeedType> >& value);
