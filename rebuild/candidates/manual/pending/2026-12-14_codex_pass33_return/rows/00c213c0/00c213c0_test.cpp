#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define FABLE_RETAIL_CSOUNDEVENT_LAYOUT_PASS32
#define FABLE_RETAIL_CSOUNDEVENTGROUP
#define FABLE_RETAIL_C3DVECTOR_LIBPK_IMPLICIT_COPY_PASS23
#include "libpk/CSoundEventGroup.h"
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_STREAMED_PASS23
#define FABLE_RETAIL_EVENT_PARAMS_CALLBACK_PASS32
#include "libpk/CSoundEventManager.h"

// The fixture supplies aligned retail-sized event and manager images. These rows
// use direct member calls and never dispatch through the two images' own vptrs.
union EventImage { unsigned long align; unsigned char bytes[sizeof(CSoundEvent)]; };
union ManagerImage { unsigned long align; unsigned char bytes[sizeof(CSoundEventManager)]; };
class Probe : public LHA::CEventParamsCallback {
public:
    void GetParams(unsigned int id, float* gain, float* pitch, LHA::CVector* pos, float* pan);
};

static float oldGain, oldPitch, oldPan, dx;
static unsigned int expectedId, flags, mode, mutation, observed, errors, checks, setterOrder, setters;
static CSoundEvent* current;
static void check(bool ok) { ++checks; if (!ok) ++errors; }
static void logSetter(unsigned int n) { setterOrder = setterOrder * 5 + n; ++setters; }
void Probe::GetParams(unsigned int id, float* gain, float* pitch, LHA::CVector* pos, float* pan) {
    ++observed;
    check(expectedId == id);
    check((gain != 0) == ((flags & 1) != 0));
    check((pitch != 0) == ((flags & 2) != 0));
    check((pos != 0) == (mode != 0 && (flags & 4) != 0));
    check((pan != 0) == (mode == 0 && (flags & 4) != 0));
    if (gain) { check(*gain == oldGain); if (mutation & 1) *gain += 2; }
    if (pitch) { check(*pitch == oldPitch); if (mutation & 2) *pitch -= 3; }
    if (pos) {
        check(pos->X == dx && pos->Y == dx + 1 && pos->Z == dx + 2);
        if (mutation & 4) { pos->X += 3; pos->Y -= 4; pos->Z += 5; }
        if (mutation & 8) current->PositionHolder.Value.Relative = !current->PositionHolder.Value.Relative;
    }
    if (pan) { check(*pan == oldPan); if (mutation & 4) *pan += 4; }
}
inline CSoundPosition CQuadHolder::GetValue() const { return Value; }
inline void CSoundEvent::SetUserGain(float val) { logSetter(1); PositionHolder.m_userGain = val; }
inline void CSoundEvent::SetUserPitch(float val) { logSetter(2); PositionHolder.m_userPitch = val; }
inline void CSoundEvent::Set3DPosition(const CSoundPosition& pos) { logSetter(3); PositionHolder.Value = pos; }
inline void CSoundEvent::Set2DPosition(float val) { logSetter(4); PositionHolder.m_pan = val; }
int main() {
    Probe callback;
    EventImage eventImage;
    ManagerImage managerImage;
    CSoundEvent* event = reinterpret_cast<CSoundEvent*>(eventImage.bytes);
    CSoundEventManager* manager = reinterpret_cast<CSoundEventManager*>(managerImage.bytes);
    current = event;
    // Exercise every setter fixture on a separate reset image before checking the callback paths.
    memset(&eventImage, 0, sizeof(eventImage));
    CSoundPosition pos = event->PositionHolder.GetValue();
    event->SetUserGain(2);
    event->SetUserPitch(3);
    event->Set3DPosition(pos);
    event->Set2DPosition(-1);
    if (setters != 4 || setterOrder != 194 || event->PositionHolder.m_pan != -1) return 2;
    int cases = 0;
    for (unsigned int sample = 0; sample < 4096; ++sample) {
        memset(&eventImage, 0xa5, sizeof(eventImage));
        memset(&managerImage, 0x5a, sizeof(managerImage));
        expectedId = 0xf0000000u + sample;
        flags = (sample & 7) | ((sample & 0x100) ? 0x8000 : 0);
        mode = (sample & 8) ? (sample & 0x400 ? 0xffffffff : 1) : 0;
        mutation = (sample >> 4) & 15;
        bool haveCallback = (sample & 0x200) != 0;
        bool initialRelative = (sample & 0x800) != 0;
        observed = setterOrder = setters = 0;
        event->TrackFlags = (unsigned short)flags;
        event->Sample.Key3 = (long)expectedId;
        event->State = (unsigned short)(sample % 10);
        event->PositionHolder.m_mode = mode;
        event->PositionHolder.m_userGain = oldGain = sample * 0.5f;
        event->PositionHolder.m_userPitch = oldPitch = 15.0f - sample * 0.25f;
        event->PositionHolder.m_pan = oldPan = sample * 0.125f - 40;
        dx = 0.25f * sample;
        event->PositionHolder.Value.Position.X = dx;
        event->PositionHolder.Value.Position.Y = dx + 1;
        event->PositionHolder.Value.Position.Z = dx + 2;
        event->PositionHolder.Value.Relative = initialRelative;
        manager->EventParamsCallback = haveCallback ? &callback : 0;
        event->UpdateTrackedParameters(manager);
        bool active = flags != 0 && haveCallback;
        bool g = active && (flags & mutation & 1);
        bool p = active && (flags & mutation & 2);
        bool pos = active && mode && (flags & 4);
        bool pan = active && !mode && (flags & mutation & 4);
        unsigned int order = 0;
        if (g) order = 1;
        if (p) order = order * 5 + 2;
        if (pos) order = order * 5 + 3;
        if (pan) order = order * 5 + 4;
        check(observed == (unsigned int)active);
        check(order == setterOrder);
        check(setters == (unsigned int)(g + p + pos + pan));
        check(event->PositionHolder.m_userGain == oldGain + (g ? 2 : 0));
        check(event->PositionHolder.m_userPitch == oldPitch - (p ? 3 : 0));
        check(event->PositionHolder.m_pan == oldPan + (pan ? 4 : 0));
        bool change = pos && (mutation & 4);
        CSoundPosition actual = event->PositionHolder.GetValue();
        check(actual.Position.X == dx + (change ? 3 : 0));
        check(actual.Position.Y == dx + 1 - (change ? 4 : 0));
        check(actual.Position.Z == dx + 2 + (change ? 5 : 0));
        check(actual.Relative == (pos && (mutation & 8) ? !initialRelative : initialRelative));
        ++cases;
    }
    if (errors) { printf("failed %u/%u\n", errors, checks); return 1; }
    printf("00c213c0_TEST PASS %d cases, %u checks\n", cases, checks);
    puts("00c213c0_TEST PASS");
    return 0;
}
