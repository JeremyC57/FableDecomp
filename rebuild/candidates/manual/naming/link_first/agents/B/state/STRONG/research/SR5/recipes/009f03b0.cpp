// Leaf: ?DeregisterSection@CCodeSectionManager@@QAEXVCCharString@@@Z
#define FABLE_RETAIL_STLP_TREE_FIND_MEMBER_TEMPLATE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_LESS_INLINE
#define FABLE_RETAIL_CBASICSTRING_LESS_BODY
#define FABLE_RETAIL_CCODESECTIONMANAGER_DEREGISTERSECTION
#define FABLE_RETAIL_CCODESECTIONMANAGER_GETSECTIONDESC
#define FABLE_RETAIL_STLP_TREE_ERASE
#define FABLE_RETAIL_STLP_TREE_ERASE_BODY
#include "engine/CCodeSectionManager.h"

void CCodeSectionManager::DeregisterSection(CCharString short_name)
{
    std::map<CCharString, unsigned long>::iterator it = ShortNameToHandle.find(short_name);
    if (it != ShortNameToHandle.end()) {
        unsigned long handle = it->second;
        if (GetSectionDesc(handle).Loaded && handle != ~0UL && GetSectionDesc(handle).Loaded)
            GetSectionDesc(handle).Loaded = false;
        ShortNameToHandle.erase(it);
        if (handle > 0) {
            CCharString long_name(GetSectionDesc(handle).LongName);
            std::map<CCharString, unsigned long>::iterator long_it = LongNameToHandle.find(long_name);
            if (long_it != LongNameToHandle.end())
                LongNameToHandle.erase(long_it);
            std::map<unsigned long, CSectionDesc>::iterator desc = SectionDesc.find(handle);
            if (desc != SectionDesc.end())
                SectionDesc.erase(desc);
        }
    }
}
