// GFSerialiseMapBinaryOut(CDataOutputStream& stream, const map<ETableSprites,long>& value) -- write the element count, then every sprite key and its long value in key order
// Leaf: ??$GFSerialiseMapBinaryOut@JW4ETableSprites@NUISystem@@U?$less@W4ETableSprites@NUISystem@@@std@@@@YIXAAVCDataOutputStream@@ABV?$map@W4ETableSprites@NUISystem@@JU?$less@W4ETableSprites@NUISystem@@@std@@V?$allocator@U?$pair@$$CBW4ETableSprites@NUISystem@@J@std@@@4@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006327E0, 75 bytes (+ int3 padding), `ret` (__fastcall: the stream in ecx,
// the map in edx).
// Identity: the only caller is the binary map transfer 0x006327A0 (mode 3) for PDB CUIDef::Sprites, a
// map<NUISystem::ETableSprites, long>; the writer twin of the landed GFSerialiseMapBinaryOut<CBlendedParticleEffectSet, long>
// 0x00469309. The catalog label "CDataOutputStream_WriteMemoryAreas" is wrong.
// Callees: CDataOutputStream::WriteSLONG @ 0x00993EB0 (the count, each key and each value), `_Rb_global<bool>::_M_increment`
// @ 0x004292C0 (STLport's out-of-line successor step, __cdecl, `add esp,4`).
// Shape: `stream.WriteSLONG(size()); for (it = begin(); it != end(); ++it) { keyTraits.TransferBinaryOut(stream, it->first);
// valueTraits.TransferBinaryOut(stream, it->second); }` with both (empty) traits inlined to WriteSLONG; begin() is
// header->_M_left, end() re-reads the header from the map every pass. Speed TU (aligned loop head, `add esp,4`).
// Model: engine/CDataOutputStream.h + a methods-only writer adapter (as 0x00469309).
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_CPERSISTTRAITS
#define FABLE_RETAIL_STLP_TREE_MERASE_NOINLINE
#define FABLE_RETAIL_STLP_RB_INCREMENT_SIZE_OWNER_PASS27
#define FABLE_RETAIL_SPEECH_GLOBAL_NOINLINE26
#include "engine/CDataOutputStream.h"
#include "stlport/fable_map.h"
#include "engine/CPersistTraits.h"
namespace NUISystem { enum ETableSprites; }
template <> struct CPersistTraits<NUISystem::ETableSprites> {
    void TransferBinaryOut(CDataOutputStream& stream, const NUISystem::ETableSprites& value) const { stream.WriteSLONG(value); }
};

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

template void __fastcall GFSerialiseMapBinaryOut<long, NUISystem::ETableSprites, std::less<NUISystem::ETableSprites> >(CDataOutputStream& stream, const std::map<NUISystem::ETableSprites, long, std::less<NUISystem::ETableSprites> >& value);
