#define FABLE_RETAIL_CCHARSTRING_GETCRC_INLINE
#include "engine/CCRC.h"
#define FABLE_RETAIL_PREALLOC_VECTOR_MAP_BOUND_SEARCH_PASS33
// Flags: /O2 /Oy /W3 /Gd
// Leaf: ?UnpackNames@C3DMeshStats@@ABEXAAV?$vector@VCCharString@@V?$allocator@VCCharString@@@std@@@std@@_NABVCCharString@@1@Z
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#define FABLE_RETAIL_STLP_UNINIT_COPY_FORCEINLINE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_C3DHELPERPOINT_LAYOUT_PASS27
#define FABLE_RETAIL_C3DMESHSTATS_UNPACKNAMES
#define FABLE_RETAIL_C3DMESHSTATS_GENERATORS
#define FABLE_RETAIL_C3DMESHSTATS_INITIALISEFROMFILEDATA
#include "engine/C3DMeshStats.h"
#include "engine/CCRC.h"
#include "fable_compiler.h"
#include <string.h>
#pragma intrinsic(strlen)

void C3DMeshStats::UnpackNames(std::vector<CCharString>& names, bool dummyObjects, const CCharString& prefix, bool once) const
{
    if (!PackedNames)
        return;
    const char* text = PackedNames;
    unsigned long dummyNamesOffset = *(const unsigned short*)text;
    text += sizeof(unsigned short);
    if (dummyObjects)
        text = PackedNames + dummyNamesOffset;
    long prefixLength = prefix.GetLength();
    unsigned long length;
    while ((length = strlen(text)) != 0) {
        if (prefixLength == 0 || strncmp(text, prefix.GetAsCharArray(), prefixLength) == 0) {
            CCharString name(text);
            long count = 1;
            if (!once) {
                if (dummyObjects)
                    count = DummyObjects.Count(name.GetCRC());
                else
                    count = HelperPoints.Count(name.GetCRC());
            }
            for (long i = 0; i < count; ++i)
                names.push_back(name);
        }
        text += length + 1;
    }
}