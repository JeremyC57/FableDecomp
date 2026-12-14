// Leaf: ??8@YIHABUCSoundPosition@@0@Z
// Flags: /O2 /Oy /W3
// Descriptive: libpk holder names use the event field and operation.
#include "rebuild_abi.h"
#define FABLE_RETAIL_LIBPK_TRACKED_POSITION_PASS33
#define FABLE_RETAIL_CSOUNDEVENT_LAYOUT_PASS32
#define FABLE_RETAIL_C3DVECTOR_LIBPK_IMPLICIT_COPY_PASS23
#include "libpk/CSoundPosition.h"

int FABLE_FASTCALL operator==(const CSoundPosition& a,const CSoundPosition& b)
{
    return a.Relative == b.Relative && static_cast<unsigned char>(a.Position == b.Position);
}
