// Leaf: ?SetUserPitch@CQuadHolder@@QAEHM@Z
// Flags: /O2 /Oy /W3
// Descriptive: libpk holder names use the event field and operation.
#include "rebuild_abi.h"
#define FABLE_RETAIL_LIBPK_TRACKED_POSITION_PASS33
#define FABLE_RETAIL_CSOUNDEVENT_LAYOUT_PASS32
#define FABLE_RETAIL_C3DVECTOR_LIBPK_IMPLICIT_COPY_PASS23
#include "libpk/CSoundPosition.h"
int CQuadHolder::SetUserPitch(float value) {
    if (m_userPitch == value) return 0;
    m_userPitch=value;
    return 1;
}
