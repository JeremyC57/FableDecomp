// GFSerialiseMultiMapBinaryIn(CMemoryDataInputStream& stream, multimap<CCharString, long>& out) -- clear the multimap, read the count, then read each string key and long value and insert the pair
// Leaf: ??$GFSerialiseMultiMapBinaryIn@JVCCharString@@U?$less@VCCharString@@@std@@@@YIXAAVCMemoryDataInputStream@@AAV?$multimap@VCCharString@@JU?$less@VCCharString@@@std@@V?$allocator@U?$pair@$$CBVCCharString@@J@std@@@3@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00463732, length 233 bytes (__fastcall stream, out).
// Identity: the catalog label GFSerialiseMapBinaryIn<pair<long,long>, CCharString> is propagated; this is the MULTIMAP reader.
// Callees: CCharString() 0x0099E4B0, _Rb_tree::clear 0x0043027A, CDataInputStream::ReadWithSrcChunkOverflow 0x00993CA0, the stream's virtual slot 6
//   ReadNullTerminatedString, CCharString::operator= 0x0099EFB0, ~CCharString 0x0099EAE0, CPersistTraits<long>::TransferBinaryIn 0x0040FE60,
//   CCharString(const CCharString&) 0x0099EC30, _Rb_tree::insert_equal 0x004636CF.
// Model: the shared stream classes, engine/CPersistTraits.h and stlport/fable_map.h, with the switches of the map reader 0x0043151D.
// Shape: `#pragma optimize("y", off)` + `("s", on)` gives retail's frame-pointer size TU.
// Pick-any: the visible reader of long is written once more under the command-line mode, as in 0x0043151D, so that the copy in this object is the one of its home 0x0040FE60.
#pragma optimize("y", off)
#pragma optimize("s", on)
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CDATAINPUTSTREAM_READ_ISVALIDPOSITION
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_CPERSISTTRAITS
#define FABLE_RETAIL_CPERSISTTRAITS_BINARYIN_BODY
#define FABLE_RETAIL_CPERSISTTRAITS_CCHARSTRING_BINARYIN
#define FABLE_RETAIL_CPERSISTTRAITS_CCHARSTRING_BINARYIN_FORCEINLINE
#define FABLE_RETAIL_STLP_PAIR_CONVERT_FORCEINLINE
#define FABLE_RETAIL_STLP_TREE_CLEAR_OUTOFLINE
#include "fable_string.h"
#include "engine/CMemoryDataInputStream.h"
#include "engine/CDataOutputStream.h"
#include "stlport/fable_map.h"
#include "engine/CPersistTraits.h"

#pragma optimize("", on)
template<> inline void CPersistTraits<long>::TransferBinaryIn(CMemoryDataInputStream& is, long& val)
{
    long tval;
    is.Read(&tval, sizeof(long));
    val = tval;
}
#pragma optimize("y", off)
#pragma optimize("s", on)

template <class V, class K, class C>
void __fastcall GFSerialiseMultiMapBinaryIn(CMemoryDataInputStream& is, std::multimap<K, V, C>& m)
{
    CPersistTraits<K> keyTraits;
    CPersistTraits<V> valueTraits;
    m.clear();
    for (long count = is.ReadSLONG(); count > 0; --count) {
        std::pair<K, V> value;
        keyTraits.TransferBinaryIn(is, value.first);
        valueTraits.TransferBinaryIn(is, value.second);
        m.insert(value);
    }
}
template void __fastcall GFSerialiseMultiMapBinaryIn<long, CCharString, std::less<CCharString> >(
    CMemoryDataInputStream& input, std::multimap<CCharString, long, std::less<CCharString> >& out);
