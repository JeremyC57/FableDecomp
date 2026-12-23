// std::map<CWideString, CChecksumCacheFile::CEntry>::clear() -- STLport 4.6 map.h clear(): _M_t.clear() inline (when the tree holds nodes, _M_erase 0x00A60A00 on the root,
//   then the header's left / parent / right reset and the count zeroed)
// Leaf: ?clear@?$map@VCWideString@@UCEntry@CChecksumCacheFile@@U?$less@VCWideString@@@std@@V?$allocator@U?$pair@$$CBVCWideString@@UCEntry@CChecksumCacheFile@@@std@@@5@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A61400, 51-byte shape, speed TU; unreferenced (no call or address reference in Fable.exe; /OPT:NOREF).
// Identity (B1b, B_RTREECLEAR_8; re-based by B1c, B_RTREECLEAR_8_2): the tree type is the proven callee's: 0x00A60A00 is STLport _M_erase of map<CWideString, CChecksumCacheFile::CEntry> (CChecksumCacheFile::Entries, Ego_r.pdb; see that
//   row). Retail holds two byte-identical clear bodies over that callee, 0x00A61210 and 0x00A61400 (no identical-code folding): the container's
//   clear (STLport's inline forwarder to _M_t.clear(), emitted out of line with the tree's body) and the tree's own _Rb_tree::clear.
// Order: VC7.1 writes a called function before its caller into the object, so the lower address 0x00A61210 is the tree's own clear and the higher one 0x00A61400 the container's
//   (both in lib_checksum_cache_file.obj; one unit). Trials and table: CLEAR_ORDER in the notes of the kit. The two rows had these names the other way round.
// Was the stand-in free function CTCCarryable_OnKill over a local model (group-1 collision, 38 bodies on B_LIST).
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CBANKFILE_UPDATE_PASS27
#define FABLE_RETAIL_STLP_MAP
#include "engine/CChecksumCacheFile.h"

template void std::map<CWideString, CChecksumCacheFile::CEntry>::clear();

