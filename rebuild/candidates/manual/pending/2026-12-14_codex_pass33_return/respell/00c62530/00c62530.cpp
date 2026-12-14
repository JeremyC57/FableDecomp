// Leaf: ?Play@CAmbientTrigger@@QAEXPAVCAmbientSource@@@Z
// Flags: /O2 /Oy /W3
// Descriptive: audio fields follow the existing libpk names and native widths.
#define FABLE_RETAIL_AMBIENT_DISTANCE_PASS33
#define FABLE_RETAIL_C3DVECTOR_LIBPK_IMPLICIT_COPY_PASS23
#define FABLE_RETAIL_AUDIO_GRID_CURSOR_PASS32
#define FABLE_RETAIL_CPKVOICEPARAMS_FIELDS_P50
#define FABLE_RETAIL_CPKVOICEPARAMS_LOAD_P50
#define FABLE_RETAIL_AMBIENT_EVENT_PASS32
#define FABLE_RETAIL_AMBIENT_CUBE_INTERPOLATE_PASS29
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_STREAMED_PASS23
#define FABLE_RETAIL_PACKED_RESOURCE_OPTIONS_PASS31
#define FABLE_RETAIL_CUSTOM_DRIVERS_PASS32
#include "libpk/CAmbientEvent.h"
#include <math.h>
#pragma intrinsic(sin, cos, acos)

C3DVector __fastcall operator+(const C3DVector& a, const C3DVector& b);   // 0x00C257E0
extern "C" __declspec(dllimport) int __cdecl rand();   // IAT __imp__rand 0x01440124
extern float g_scale_0129c81c;
static __declspec(noinline) float SetLungedThisFrame()         // 0x00C62350 (same TU)
{
    return (float)rand() * g_scale_0129c81c;
}

class CUnprovenPackedParameterRange {
public:
    unsigned char UnprovenPrefix[16];
    unsigned short MinimumWord, MaximumWord;
    float GetMinimum() const;                           // 0x00C1BA60
    float GetMaximum() const;                           // 0x00C1BA70
};
struct CAmbientSoundDef_00c62530 {
    unsigned char _pad[8];
    CUnprovenPackedParameterRange Range;                // +0x08
};

struct CAmbientOwner_00c62530 {
    unsigned char _pad[0xc];
    long      m_id;                                     // +0x0c
    unsigned char _pad10[4];
    C3DVector m_position;                               // +0x14
};
class CAmbientSource {
public:
    CAmbientOwner_00c62530*  m_pOwner;                  // +0x00
    CAmbientDef* m_pLayer;                  // +0x04
    float GetVolume();                                  // 0x00C46F40
};
class CHandleTable;
class CAmbientTrigger {
public:
    CAmbientSoundDef_00c62530* m_pSound;                // +0x00
    unsigned long m_time;                               // +0x04
    long          m_handle;                             // +0x08
    C3DVector     m_offset;                             // +0x0c
    CHandleTable* GetHandleTable(CAmbientSource* source);   // 0x00C62440
    void RemoveHandle(CAmbientSource* source);          // 0x00C62500
    void Play(CAmbientSource* source);
};

static __declspec(noinline) C3DVector __stdcall GetRandomPointInSphere(float radius)
{
    float phi = SetLungedThisFrame() * 6.28318548f;
    float theta = (float)acos(SetLungedThisFrame() * 2.0f - 1.0f);
    float r = SetLungedThisFrame() * radius;
    C3DVector point((float)sin(theta) * (float)cos(phi) * r, (float)cos(theta) * (float)sin(phi) * r, (float)cos(theta) * r);
    return point;
}

void CAmbientTrigger::Play(CAmbientSource* source)
{
    RemoveHandle(source);
    if (source->GetVolume() <= 0.0f)
        return;
    CPKVoiceParams params;
    m_offset = GetRandomPointInSphere(m_pSound->Range.GetMinimum());
    float distance = m_offset.GetMagnitude();
    params.Position.Position = operator+(m_offset, source->m_pOwner->m_position);
    params.Position.Relative = 0;
    params.Gain = source->GetVolume();
    params.EmitterId = source->m_pOwner->m_id;
    params.Is3D = 1;
    params.SetMinDistance(m_pSound->Range.GetMinimum() - distance);
    params.SetMaxDistance(m_pSound->Range.GetMaximum() - distance);
    params.SetScale(1.0f);
    source->m_pLayer->ApplyTo(params, true, true);
    m_handle = ((CSoundEventManager*)GetHandleTable(source))->Play((long)m_pSound, 0, &params);
}
