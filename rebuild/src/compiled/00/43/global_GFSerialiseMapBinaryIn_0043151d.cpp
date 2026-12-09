// GFSerialiseMapBinaryIn<long, CCharString, less<CCharString> >(CMemoryDataInputStream& is, std::map<CCharString, long>& m) -- clear the map, read the count, then read each string key and long value and insert the pair (CCreatureDef::PhonemeAnim)
// Leaf: ??$GFSerialiseMapBinaryIn@JVCCharString@@U?$less@VCCharString@@@std@@@@YIXAAVCMemoryDataInputStream@@AAV?$map@VCCharString@@JU?$less@VCCharString@@@std@@V?$allocator@U?$pair@$$CBVCCharString@@J@std@@@3@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0043151D, length 233 bytes (__fastcall: stream in ecx, map in edx, plain `ret`).
// Identity: Ego_r.pdb + FableWin.pdb ??$GFSerialiseMapBinaryIn@JVCCharString@@U?$less@VCCharString@@@std@@@@YIXAAVCMemoryDataInputStream@@...
//   (the instance <long, CCharString, less<CCharString> >); the caller CPersistContext::TransferMap<long, CCharString> 0x00431493 binds it
//   (T3 nf291). The catalog label <pair<long,long>, CCharString> is propagated; the map here is <CCharString, long>.
// Callees: CCharString() 0x0099E4B0, _Rb_tree<CCharString, pair<const CCharString, long>, ...>::clear 0x0043027A,
//   CDataInputStream::ReadWithSrcChunkOverflow 0x00993CA0, the stream's virtual slot 6 ReadNullTerminatedString (hidden CCharString
//   result), CCharString::operator= 0x0099EFB0, ~CCharString 0x0099EAE0, CPersistTraits<long>::TransferBinaryIn 0x0040FE60,
//   CCharString(const CCharString&) 0x0099EC30, _Rb_tree<...>::insert_unique 0x00431606.
// Port (DEF78, T3 nf291 self port): the shared GFSerialiseMapBinaryIn body (engine/CPersistTraits.h FABLE_RETAIL_GFSERIALISEMAPBINARYIN)
//   on stlport/fable_map.h, the retail stream models and fable_string.h, as row 0x007ADBF0 (<bool, CCharString>) and 0x00632B90; the
//   CCharString key reader is the inline FABLE_RETAIL_CPERSISTTRAITS_CCHARSTRING_BINARYIN, the long reader the generic body kept visible
//   (FABLE_RETAIL_CPERSISTTRAITS_BINARYIN_BODY), the tree's clear out of line (FABLE_RETAIL_STLP_TREE_CLEAR_OUTOFLINE). The row-local stream
//   reader adapter, std pair / map models and the same-TU long-traits stand-in are gone. Two new add-only opt-ins force what this size TU
//   expands in place and a plain inline leaves a call under optimize("s"): the CCharString key read
//   (FABLE_RETAIL_CPERSISTTRAITS_CCHARSTRING_BINARYIN_FORCEINLINE, 0x00431598..0x004315B3) and the pair<const K,V>(const pair<K,V>&)
//   conversion before insert_unique (FABLE_RETAIL_STLP_PAIR_CONVERT_FORCEINLINE in stlport/fable_containers.h, 0x004315C5..0x004315D7).
// Shape: `#pragma optimize("y", off)` + `("s", on)` gives retail's frame-pointer size TU.
// Pick-any (DEF78; Fidelity: scaffolding, not retail; the R46-1 form of row 0x00A96E40): the visible generic long reader makes this TU emit
//   a COMDAT copy of CPersistTraits<long>::TransferBinaryIn, and under optimize("s") that copy is 99 bytes, NEQ to retail's 129-byte /O2 body
//   at 0x0040FE60 (R524-1). The explicit specialization below repeats the header's generic body text (engine/CPersistTraits.h
//   FABLE_RETAIL_CPERSISTTRAITS_BINARYIN_BODY) and compiles it under the command-line settings (optimize("", on)); with the add-only
//   FABLE_RETAIL_CDATAINPUTSTREAM_READ_ISVALIDPOSITION Read (the IsValidPosition / size<=remaining spelling of the landed rows 0x00757990,
//   0x00755D00, 0x007AD7F0) the copy is byte-EQ to 0x0040FE60 and the leaf is unchanged (233 bytes EQ).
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
#define FABLE_RETAIL_GFSERIALISEMAPBINARYIN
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

template void FABLE_FASTCALL GFSerialiseMapBinaryIn<long, CCharString, std::less<CCharString> >(CMemoryDataInputStream& is,
    std::map<CCharString, long, std::less<CCharString>, std::allocator<std::pair<const CCharString, long> > >& m);
