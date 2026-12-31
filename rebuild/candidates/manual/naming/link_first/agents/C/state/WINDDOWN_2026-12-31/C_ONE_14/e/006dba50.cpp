// GFSerialiseMapBinaryIn(CMemoryDataInputStream&, std::map<long,CDefString>&) -- [instantiation <CDefString,long,std::less<long> >] binary persist read of a long-to-def-string map: clear it, read the count, then per entry read the key and the def string and insert the pair
// Leaf: ??$GFSerialiseMapBinaryIn@VCDefString@@JU?$less@J@std@@@@YIXAAVCMemoryDataInputStream@@AAV?$map@JVCDefString@@U?$less@J@std@@V?$allocator@U?$pair@$$CBJVCDefString@@@std@@@3@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006DBA50, 228 bytes, `__fastcall` (ecx = stream, edx = map), plain `ret`.
// Callees: _Rb_tree::_M_erase @ 0x004DA27F, CDataInputStream::ReadWithSrcChunkOverflow @ 0x00993CA0, CPersistTraits<long>::
//   TransferBinaryIn @ 0x0040FE60, CDefString::TransferBinaryIn(CDataInputStream&) @ 0x0044FC00, map insert @ 0x006DB450.
// Identity: FableWin.pdb ??$GFSerialiseMapBinaryIn@VCDefString@@JU?$less@J@std@@@@...; the callers are CHeroExperienceDef::Transfer
//   (0x006D90C3 ..) for its five map<long,CDefString> members (SoundIntensityThresholds, ComboMultiplierIncrease, ..).
//   The catalog's list<COpinionTransientOffset> label is wrong.
// Layout: STLport map = 12 bytes {header node*, node count, empty less<>}; header parent +4, left +8, right +0xC; the
//   8-byte pairs on the frame make VC7.1 align it (`and esp,-8`).
// Shape: inline clear(); the count through an inlined CPersistTraits<long>::TransferBinaryIn (fast path into ebx); the
//   loop value-initialises the pair (key 0, CDefString's default TablePos -1), reads the key through an empty long-traits
//   temporary homed on the pair's first word and the def string through its own member TransferBinaryIn.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CDEFSTRING_TRANSFER
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CDATAINPUTSTREAM_READ_ISVALIDPOSITION
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_CPERSISTTRAITS
#define FABLE_RETAIL_CPERSISTTRAITS_BINARYIN_BODY
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_GFSERIALISEMAPBINARYIN
#include "fable_string.h"
#include "engine/CMemoryDataInputStream.h"
#include "engine/CDataOutputStream.h"
#include "engine/CDefString.h"
#include "stlport/fable_map.h"
#include "engine/CPersistTraits.h"
#ifdef _MSC_VER
#pragma optimize("s", on)
#endif
template<> FABLE_FORCEINLINE void std::_Rb_tree<long, std::pair<const long, CDefString>, std::_Select1st<std::pair<const long, CDefString> >, std::less<long>, std::allocator<std::pair<const long, CDefString> > >::clear()
{
    if (_M_node_count != 0) {
        _M_erase(static_cast<_Rb_tree_node<std::pair<const long, CDefString> >*>(this->_M_header._M_data->_M_parent));
        this->_M_header._M_data->_M_left = this->_M_header._M_data;
        this->_M_header._M_data->_M_parent = 0;
        this->_M_header._M_data->_M_right = this->_M_header._M_data;
        _M_node_count = 0;
    }
}
#ifdef _MSC_VER
#pragma optimize("", on)
#endif
template<> inline void CPersistTraits<CDefString>::TransferBinaryIn(CMemoryDataInputStream& is, CDefString& value) { value.TransferBinaryIn(is); }

template void FABLE_FASTCALL GFSerialiseMapBinaryIn<CDefString, long, std::less<long> >(CMemoryDataInputStream& is,
    std::map<long, CDefString, std::less<long>, std::allocator<std::pair<const long, CDefString> > >& m);
