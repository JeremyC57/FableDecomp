// Leaf: ?GetLoadableSections@CWorldMap@@UBE?AV?$set@VCCharString@@U?$less@VCCharString@@@std@@V?$allocator@VCCharString@@@3@@std@@XZ

#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CWORLDMAP
#define FABLE_RETAIL_CQUESTMANAGER
#define FABLE_RETAIL_CQUESTMANAGER_SECTIONNAMES_PASS29
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_STLP_SET
#define FABLE_RETAIL_STLP_SET_COPY
#define FABLE_RETAIL_STLP_TREE_INSERT_UNIQUE_DECL_ONLY
#define FABLE_RETAIL_STLP_TREE_ERASE_NOINLINE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "fable_string.h"
#include "engine/CWorldMap.h"
#include "engine/CQuestManager.h"

std::set<CCharString> CWorldMap::GetLoadableSections() const
{
    std::set<CCharString> sections;
    CQuestManager::Get().GetActiveQuestSectionNames(sections);
    {
        CCharString nullSection("NULL", -1);
        sections.insert(nullSection);
    }
    return sections;
}
