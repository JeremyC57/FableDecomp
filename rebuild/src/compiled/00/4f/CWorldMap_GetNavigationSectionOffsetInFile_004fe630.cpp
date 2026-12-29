// CWorldMap::GetNavigationSectionOffsetInFile(CAFile& file, const set<CCharString>& sections) const -- read the section table of a level file: the first named section that is in the set, else the last unnamed ("NULL" or empty) one, as (name, offset); (empty, -1) when there is neither
// Leaf: ?GetNavigationSectionOffsetInFile@CWorldMap@@IBE?AU?$pair@VCCharString@@J@std@@AAVCAFile@@ABV?$set@VCCharString@@U?$less@VCCharString@@@std@@V?$allocator@VCCharString@@@3@@3@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004FE630, 440 bytes, thiscall, `ret 0Ch` (hidden result pointer, file, sections; `this` is not read).
// Identity: Ego_r.pdb 0x004D24E0; called by CWorldMap::CreateNavMap 0x00500230.
// Callees: CCharString(const char*, long) 0x0099EBF0 / copy 0x0099EC30 / default 0x0099E4B0 / ~CCharString 0x0099EAE0 / operator= 0x0099EFB0 /
//   LoadFromFile 0x0099F2E0, CAFile::ReadVar<int> 0x00516180, CBasicString<char>::operator==(const char*) 0x004115A0,
//   _Rb_tree<CCharString,..>::_M_find 0x004B9370.
// Layout: node key +0x10; pair<CCharString,long> name +0, offset +4.
// Ported from local models (namespace X_004fe630, stand-in bodies of all callees) onto the header set of the caller 0x00500230.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_LESS_INLINE
#define FABLE_RETAIL_CBASICSTRING_COMPARE_BODY
// Inline-budget: noinline CBasicString<char>::operator==(const char*) (the switch below, shared header) -- Fable.exe calls 0x004115A0 for both
// names; without the visible owner body the row differs at 0x79 (442 bytes for 440).
#define FABLE_RETAIL_CBASICSTRING_TEXT_EQ_OWNER_BODY
#define FABLE_RETAIL_STLP_SET
#define FABLE_RETAIL_STLP_TREE_CONSTFIND
// Inline-budget: FABLE_RETAIL_CCHARSTRING_FORCEINLINE_LESS (shared header) -- CCharString::operator< expanded in less<CCharString>, as in 0x0042AAB3;
// without it the unused copy of 0x0042AAB3 is wrong, the row itself does not change.
#define FABLE_RETAIL_CCHARSTRING_FORCEINLINE_LESS
#define FABLE_RETAIL_CBASICSTRING_LESS_BODY
#define FABLE_RETAIL_STLP_LESS_CCHARSTRING_SIZE_BODY    // 0x0042AAB3
#define FABLE_RETAIL_CAFILE
#define FABLE_RETAIL_CAFILE_READVAR_DECL
#define FABLE_RETAIL_CWORLDMAP
#define FABLE_RETAIL_CWORLDMAP_NAVIGATIONSECTION
#include "fable_compiler.h"
#include "fable_string.h"
#include "stlport/fable_map.h"
#include "engine/CAFile.h"
#include "engine/CWorldMap.h"

std::pair<CCharString,long> CWorldMap::GetNavigationSectionOffsetInFile(CAFile& file, const std::set<CCharString>& sections) const
{
    std::pair<CCharString,long> unnamed("", -1);
    std::pair<CCharString,long> found("", -1);
    int count;
    file.ReadVar(count, 0);
    for (int i = 0; i < count; ++i) {
        int length;
        file.ReadVar(length, 0);
        CCharString name;
        name.LoadFromFile(file, 0, length);
        int offset;
        file.ReadVar(offset, 0);
        if (name == "NULL" || name == "") {
            unnamed.first = name;
            unnamed.second = offset;
        } else if (sections.find(name) != sections.end()) {
            found.first = name;
            found.second = offset;
            break;
        }
    }
    if (found.second == -1) {
        found.first = unnamed.first;
        found.second = unnamed.second;
    }
    return std::pair<CCharString,long>(found.first, found.second);
}
