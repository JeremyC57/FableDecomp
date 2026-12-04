// Leaf: ??1C3DAnimationInfo@@UAE@XZ
#define FABLE_RETAIL_C3DANIMATIONINFO
#define FABLE_RETAIL_C3DANIMATIONINFO_BUILD
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_CONVERT
#define FABLE_RETAIL_GFPSIZEOF_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CMESHDATABANK
#define FABLE_RETAIL_C3DVECTOR
#include "engine/C3DAnimationInfo.h"

inline CMeshDataBankEntry::~CMeshDataBankEntry() {}
C3DAnimationInfo::~C3DAnimationInfo()
{
    if (!Data.IsNull()) {
        for (TAnimationMap::iterator it=Data->Animations.begin(); it!=Data->Animations.end(); ++it) {
        }
    }
}
