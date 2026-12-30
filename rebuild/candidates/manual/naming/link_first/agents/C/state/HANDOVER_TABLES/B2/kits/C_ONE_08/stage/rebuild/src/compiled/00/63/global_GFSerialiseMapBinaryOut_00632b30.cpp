// GFSerialiseMapBinaryOut(CDataOutputStream& stream, const map<unsigned long,CCharString>& value) -- write the element count, then every key and its string (null terminated) in key order
// Leaf: ??$GFSerialiseMapBinaryOut@VCCharString@@KU?$less@K@std@@@@YIXAAVCDataOutputStream@@ABV?$map@KVCCharString@@U?$less@K@std@@V?$allocator@U?$pair@$$CBKVCCharString@@@std@@@3@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00632B30, 90 bytes (+ int3 padding), `ret` (__fastcall: the stream in ecx,
// the map in edx).
// Identity: the only caller is the binary map transfer 0x00632AF0 (mode 3) for PDB CUIDef::ActionMap, a
// map<unsigned long, CCharString>; sibling of 0x006327E0 and the landed 0x00469309. The catalog label
// "CDataOutputStream_WriteMap_CharStringPair" is descriptive.
// Callees: CCharString::CCharString() @ 0x0099E4B0 and ~CCharString @ 0x0099EAE0 (the value traits' default value),
// CDataOutputStream::WriteSLONG @ 0x00993EB0 (the count and each key; WriteULONG folds onto the same body, so one symbol
// names both), CDataOutputStream::WriteNullTerminatedString @ 0x00995AE0, `_Rb_global<bool>::_M_increment` @ 0x004292C0.
// Shape: the GFSerialiseMapBinaryOut template of 0x006327E0; CPersistTraits<CCharString> carries its CCharString default
// value (Ego_r.pdb CPersistTraits<T>::DefaultVal), so the value traits local is the `push ecx` frame word, built first and
// destroyed last; the key traits are empty. Speed TU.
// Model: engine/CDataOutputStream.h + a methods-only writer adapter (as 0x00469309).
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_CPERSISTTRAITS
#define FABLE_RETAIL_STLP_TREE_MERASE_NOINLINE
#define FABLE_RETAIL_STLP_RB_INCREMENT_SIZE_OWNER_PASS27
#define FABLE_RETAIL_SPEECH_GLOBAL_NOINLINE26
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_PASS22_CPSCLIGHT_DATABASE_SERIALISE
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#define FABLE_RETAIL_CDATAINPUTSTREAM
#include "fable_string.h"
#include "engine/CDataOutputStream.h"
#include "stlport/fable_map.h"
#include "engine/CPersistTraits.h"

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

template void __fastcall GFSerialiseMapBinaryOut<CCharString, unsigned long, std::less<unsigned long> >(CDataOutputStream& stream, const std::map<unsigned long, CCharString, std::less<unsigned long> >& value);
