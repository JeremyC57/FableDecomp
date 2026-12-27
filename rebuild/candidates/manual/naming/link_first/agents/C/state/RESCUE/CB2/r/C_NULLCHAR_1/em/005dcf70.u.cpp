#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CDEFSTRING_FORCEINLINE_GETSTRING
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_ASSIGN
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_ASSIGN_FORCEINLINE
#define FABLE_RETAIL_CDEFSTRING_EQ_CHARSTRING
#define FABLE_RETAIL_CANIMATIONSET_TRANSFERBINARYIN
#define FABLE_RETAIL_CANIMATIONSET_ANIMS
#define FABLE_RETAIL_CANIMATIONSET_REMOVE
#include "fable_string.h"
#include "engine/CCRC.h"
#include "engine/CAnimationEntry.h"
#include "engine/CAnimationSet.h"

void CAnimationSet::Remove(const CCharString& name)
{
    unsigned long key = CCRC::Calc(0, name.GetAsCharArray(), name.GetLength());
    for (TAnimMap::iterator it = Anims.begin(); it != Anims.end(); ) { if (it->first == key && it->second.GroupName == GetDefaultGroupName()) { TAnimMap::iterator position = it; Anims.erase(position); } else ++it; }
}
