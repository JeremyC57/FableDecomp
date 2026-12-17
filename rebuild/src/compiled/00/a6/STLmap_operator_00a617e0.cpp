// std::map::operator[](const CWideString& k) -- map<CWideString, CChecksumCacheFile::CEntry> subscript: lower_bound(k); when that is end() or a greater key, insert (k, CEntry()) at that hint; return the mapped CEntry
// Leaf: ??A?$map@VCWideString@@UCEntry@CChecksumCacheFile@@U?$less@VCWideString@@@std@@V?$allocator@U?$pair@$$CBVCWideString@@UCEntry@CChecksumCacheFile@@@std@@@5@@std@@QAEAAUCEntry@CChecksumCacheFile@@ABVCWideString@@@Z
// Port (P4B_R7FIX2; PLAN4 rulings R7 / C5-R1, R7f follow-on): P4B_STL4's measured port, held on R7b until P4B_R7FIX gave
//   stlport/fable_map.h the STLport 4.6.2 `_Link_type` bound return. The row-local STLport model is replaced by the unmodified
//   stlport/fable_map.h (FABLE_RETAIL_STLP_TREE_BOUNDS_OUTOFLINE, FABLE_RETAIL_STLP_TREE_INSERT_UNIQUE_HINT_BODY, FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY, FABLE_RETAIL_STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27, FABLE_RETAIL_STLP_RB_GLOBAL_DECREMENT_SIZE_BODY, FABLE_RETAIL_STLP_MAP); the row keeps its element types. LEAFEQ PASS against HEAD (same bytes and
//   relocations under the callee map; the private _M_lower_bound is now spelt as STLport declares it).
//   Was ??A?$map@VCWideString@@UCEntry@CChecksumCacheFile@@U?$less@VCWideString@@@std@@V?$allocator@V?$pair@$$CBVCWideString@@UCEntry@CChecksumCacheFile@@@std@@@5@@std@@QAEAAUCEntry@CChecksumCacheFile@@ABVCWideString@@@Z.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A617E0, 136 bytes, `ret 4`, 0x44-byte frame (the CEntry()
//   temporary +0x10, the value_type temporary +0x30).
// Callees: _Rb_tree::_M_lower_bound @ 0x00A609C0, CWideString::operator< @ 0x0099AF70 (less<CWideString> inline),
//   CDateAndTime::CDateAndTime() @ 0x009E9AB0 (CEntry's implicit default ctor), CWideString(const CWideString&)
//   @ 0x0099B720, _Rb_tree::insert_unique(iterator, const value_type&) @ 0x00A614B0, ~CWideString @ 0x0099B510.
// Label: the manifest's `TreeNode_GetByKey` is a guess; STLport 4.6 `map::operator[]`.
// Layout (FableWin/Ego_r PDB): CChecksumCacheFile::CEntry = { CDateAndTime TimeStamp +0 (0x1c), ulong Checksum +0x1c };
//   node value at +0x10 (key) / +0x14 (mapped).
#define FABLE_RETAIL_STLP_TREE_BOUNDS_OUTOFLINE
#define FABLE_RETAIL_STLP_TREE_INSERT_UNIQUE_HINT_BODY
#define FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY
#define FABLE_RETAIL_STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27
#define FABLE_RETAIL_STLP_RB_GLOBAL_DECREMENT_SIZE_BODY
#define FABLE_RETAIL_STLP_MAP
#include <new>
#include "stlport/fable_map.h"

class CWideString {
public:
    void* PStringData;
    CWideString(const CWideString& other);                  // 0x0099B720
    ~CWideString();                                         // 0x0099B510
    bool operator<(const CWideString& other) const;         // 0x0099AF70
};
class CDateAndTime {
public:
    long          Year;                                     // +0x00
    unsigned long Month;                                    // +0x04
    unsigned long Day;                                      // +0x08
    unsigned long Hour;                                     // +0x0c
    unsigned long Minute;                                   // +0x10
    unsigned long Second;                                   // +0x14
    unsigned long Millisecond;                              // +0x18
    CDateAndTime();                                         // 0x009E9AB0
};
class CChecksumCacheFile {
public:
    struct CEntry {
    public:
        CDateAndTime  TimeStamp;                            // +0x00
        unsigned long Checksum;                             // +0x1c
    };
};

namespace std {
template CChecksumCacheFile::CEntry& map<CWideString, CChecksumCacheFile::CEntry, less<CWideString>, allocator<pair<const CWideString, CChecksumCacheFile::CEntry> > >::operator[](const CWideString&);
}
   // namespace std
