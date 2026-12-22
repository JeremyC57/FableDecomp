// Leaf: ?GetNavigationSectionOffsetInFile@CWorldMap@@IBE?AU?$pair@VCCharString@@J@std@@AAVCAFile@@ABV?$set@VCCharString@@U?$less@VCCharString@@@std@@V?$allocator@VCCharString@@@3@@3@@Z
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CAFILE
#define FABLE_RETAIL_CAFILE_READVAR_DECL
#define FABLE_RETAIL_CWORLDMAP
#define FABLE_RETAIL_CWORLDMAP_NAVIGATIONSECTION
#define FABLE_RETAIL_STLP_SET
#define FABLE_RETAIL_STLP_TREE_CONSTFIND
#define FABLE_RETAIL_STLP_TREE_MFIND_DECL
#define FABLE_RETAIL_CCHARSTRING_FORCEINLINE_TEXT_EQ
#define FABLE_RETAIL_CBASICSTRING_COMPARE_BODY
#define FABLE_RETAIL_CBASICSTRING_TEXT_EQ_OWNER_BODY
#include "fable_compiler.h"
#include <string.h>
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
#include "engine/CAFile.h"
#include "engine/CMapInfo.h"
#include "engine/CWorldMap.h"

std::pair<CCharString,long> CWorldMap::GetNavigationSectionOffsetInFile(CAFile& file, const std::set<CCharString>& sections) const   // 0x004FE630
{
    std::pair<CCharString,long> fallback("", -1);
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
            fallback.first = name;
            fallback.second = offset;
        } else {
            std::set<CCharString>::iterator section = sections.find(name);
            if (section != sections.end()) {
                found.first = name;
                found.second = offset;
                break;
            }
        }
    }
    if (found.second == -1) {
        found.first = fallback.first;
        found.second = fallback.second;
    }
    return std::pair<CCharString,long>(found.first, found.second);
}
