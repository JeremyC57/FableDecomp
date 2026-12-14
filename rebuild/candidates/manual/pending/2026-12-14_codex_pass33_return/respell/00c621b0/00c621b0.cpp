// Leaf: ?Update@CAmbientChannel@@QAEXPAVCAmbientSource@@@Z
// Flags: /O2 /Oy /W3
// Descriptive: audio fields follow the existing libpk names and native widths.
#define FABLE_RETAIL_PLAY_PARAMETER_OVERRIDE_PASS32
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

class CHandleTable { public:
    virtual void v000(); virtual void v001(); virtual void v002(); virtual void v003(); virtual void v004(); virtual void v005(); virtual void v006(); virtual void v007(); virtual void v008(); virtual void v009();
    virtual void v010(); virtual void v011(); virtual void v012(); virtual void v013(); virtual void v014(); virtual void v015(); virtual void v016(); virtual void v017(); virtual void v018(); virtual void v019();
    virtual void v020(); virtual void v021();
    virtual void Release(long handle);                  // slot 22 (+0x58)
    virtual void v023(); virtual void v024();
    virtual void SetVolume(long handle, float volume);  // slot 25 (+0x64)
    virtual void v026();
    virtual void SetPosition(long handle, const C3DVector* position);   // slot 27 (+0x6C)
};
struct SContext_00c62500;
struct CHandleOwner_00c62180 {
    unsigned char _pad[0x4];
    long          m_handle;                             // +0x4
    void ReleaseHandle(SContext_00c62500* context);     // 0x00C62180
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
class CAmbientChannel {
public:
    unsigned long m_soundId;                            // +0x00
    long          m_handle;                             // +0x04 (-1: not playing)
    CHandleTable* GetHandleTable(CAmbientSource* source);   // 0x00C62150
    void Update(CAmbientSource* source);
};

void CAmbientChannel::Update(CAmbientSource* source)
{
    float volume = source->GetVolume();
    if (volume <= 0.0f) {
        ((CHandleOwner_00c62180*)this)->ReleaseHandle((SContext_00c62500*)source);
        return;
    }
    long handle = m_handle;
    if (handle < 0) {
        CPKVoiceParams params;
        params.Gain = volume;
        params.EmitterId = source->m_pOwner->m_id;
        params.Is3D = 1;
        params.SetScale(1.0f);
        params.Overrides.SetLoopCount(-1);
        source->m_pLayer->ApplyTo(params, false, true);
        params.Position.Position = source->m_pOwner->m_position;
        params.Position.Relative = 0;
        m_handle = ((CSoundEventManager*)GetHandleTable(source))->Play(m_soundId, 0, &params);
    } else {
        C3DVector position(0.0f, 0.0f, 0.0f);
        position.X = source->m_pOwner->m_position.X;
        position.Y = source->m_pOwner->m_position.Y;
        position.Z = source->m_pOwner->m_position.Z;
        GetHandleTable(source)->SetPosition(handle, &position);
        GetHandleTable(source)->SetVolume(m_handle, volume);
    }
}
