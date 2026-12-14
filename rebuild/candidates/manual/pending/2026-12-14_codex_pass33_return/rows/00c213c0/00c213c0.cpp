// Flags: /O2 /Oy /W3
// Descriptive: flags select tracked event parameters supplied by LHA::CEventParamsCallback.
// Leaf: ?UpdateTrackedParameters@CSoundEvent@@QAEXPAUCSoundEventManager@@@Z
#define FABLE_RETAIL_CSOUNDEVENT_LAYOUT_PASS32
#define FABLE_RETAIL_CSOUNDEVENTGROUP
#define FABLE_RETAIL_C3DVECTOR_LIBPK_IMPLICIT_COPY_PASS23
#include "libpk/CSoundEventGroup.h"
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_STREAMED_PASS23
#define FABLE_RETAIL_EVENT_PARAMS_CALLBACK_PASS32
#include "libpk/CSoundEventManager.h"
#define FABLE_RETAIL_ASSERT_DEAD_ARM
#include "fable_assert.h"

// Inline-budget: 00C21427 and 00C2143F call GetMode, which calls CheckState at 00C20EE2.
// The two real member bodies give the compiler the call-clobber information visible in the caller.
// Inferred: the release assertion predicates follow the 48 callers documented at 00C20720.
#ifdef _MSC_VER
#pragma auto_inline(off)
#endif
void CSoundEvent::CheckState(long expected)
{
    switch (State) {
    case 0:
        FABLE_RETAIL_ASSERT(expected == -1 || expected == 0);
        break;
    case 1:
        FABLE_RETAIL_ASSERT(expected == -1 || expected == 1);
        break;
    case 2:
        FABLE_RETAIL_ASSERT(expected == -1 || expected == 2);
        break;
    case 3:
        FABLE_RETAIL_ASSERT(expected == -1 || expected == 3);
        break;
    case 4:
        FABLE_RETAIL_ASSERT(expected == -1 || expected == 4);
        break;
    case 5:
        FABLE_RETAIL_ASSERT(expected == -1 || expected == 5);
        break;
    case 6:
        FABLE_RETAIL_ASSERT(expected == -1 || expected == 6);
        break;
    }
}

long CSoundEvent::GetMode()
{
    CheckState(-1);
    return PositionHolder.m_mode;
}

#ifdef _MSC_VER
#pragma auto_inline(on)
#endif

void CSoundEvent::UpdateTrackedParameters(CSoundEventManager* manager)
{
    unsigned short flags = TrackFlags;
    if (!flags || !manager->EventParamsCallback)
        return;

    float gain, pitch, pan;
    LHA::CVector position;
    float* pGain = (flags & 1) ? &gain : 0;
    float* pPitch = (flags & 2) ? &pitch : 0;
    LHA::CVector* pPosition = (GetMode() && (flags & 4)) ? &position : 0;
    float* pPan = (!GetMode() && (flags & 4)) ? &pan : 0;

    if (pGain)
        *pGain = PositionHolder.m_userGain;
    if (pPitch)
        *pPitch = PositionHolder.m_userPitch;
    if (pPosition) {
        const CSoundPosition& record = PositionHolder.GetValue();
        pPosition->X = record.Position.X;
        pPosition->Y = record.Position.Y;
        pPosition->Z = record.Position.Z;
    } else if (pPan) {
        *pPan = PositionHolder.m_pan;
    }

    manager->EventParamsCallback->GetParams(Sample.Key3, pGain, pPitch, pPosition, pPan);

    if (pGain && *pGain != PositionHolder.m_userGain)
        SetUserGain(*pGain);
    if (pPitch && *pPitch != PositionHolder.m_userPitch)
        SetUserPitch(*pPitch);
    if (pPosition) {
        CSoundPosition record = PositionHolder.GetValue();
        record.Position.X = pPosition->X;
        record.Position.Y = pPosition->Y;
        record.Position.Z = pPosition->Z;
        Set3DPosition(record);
    } else if (pPan && *pPan != PositionHolder.m_pan) {
        Set2DPosition(*pPan);
    }
}
