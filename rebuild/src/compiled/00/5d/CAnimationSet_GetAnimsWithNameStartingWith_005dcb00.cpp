// Leaf: ?GetAnimsWithNameStartingWith@CAnimationSet@@QBEXABVCCharString@@AAV?$vector@PBVCAnimationEntry@@V?$allocator@PBVCAnimationEntry@@@std@@@std@@ABVCAnimFilterBase@@@Z
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_STARTSWITH
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_GET
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_ANIMCOMPONENT
#define FABLE_RETAIL_CDEFSTRING_FORCEINLINE_GETSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CANIMATIONSET_ANIMS
#define FABLE_RETAIL_CANIMATIONSET_QUERIES
#define FABLE_RETAIL_CANIMATIONENTRY_GETCOMPONENT
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#include "fable_string.h"
#include "engine/CDefString.h"
#include "engine/CAnimationEntry.h"
#include "engine/CAnimFilterBase.h"
#include "engine/CAnimationSet.h"

void CAnimationSet::GetAnimsWithNameStartingWith(const CCharString& prefix,
    std::vector<const CAnimationEntry*>& out, const CAnimFilterBase& filter) const
{
    bool skipKey = false;
    unsigned long lastKey = 0;
    for (TAnimMap::const_iterator it = Anims.begin(); it != Anims.end(); ++it) {
        unsigned long key = it->first;
        if (key != lastKey || !skipKey) {
            bool match;
            {
                CCharString name = it->second.AnimName.GetString();
                match = name.StartsWith(prefix);
            }
            if (match) {
                if (filter(it->second))
                    out.push_back(&it->second);
                skipKey = false;
            } else {
                skipKey = true;
            }
            lastKey = key;
        }
    }
}
