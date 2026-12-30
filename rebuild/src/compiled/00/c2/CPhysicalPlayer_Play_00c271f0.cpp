// CPhysicalPlayer::Play(CSoundEventManager* manager, SPlayDesc* desc, CSoundEvent* event, SSamplePlaybackPosition* start, float pitch, float gain) -- under the audio module lock, start a sound event on this physical (CODA) player: create a 3D or 2D CODA source, fade envelope, sample description from the buffer's format (loop window, block-aligned start offset), the CODA sample, then position / range, pitch, sample, play cursor, play (looping) and volume
// Leaf: ?Play@CPhysicalPlayer@@QAEXPAUCSoundEventManager@@PAUSPlayDesc@@PAUCSoundEvent@@PAUSSamplePlaybackPosition@@MM@Z
// Flags: /EHsc /MD
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C271F0, 846 bytes (`ret 18h`, EH-framed).
// Names: descriptive (libpk is in no PDB name set and has no RTTI). The only caller, CSoundEvent::PlayPhysical 0x00C20A20, passes the playback position at +4 of the
//   event: the fraction to start at and the loops that remain. The player is the object that libpk/CCodaPlayback.h describes under its other name (class table 0x012B4034).
// /MD: retail links the DLL CRT (MSVCR71) and calls ceil through its import slot (`call [0x014400F4]`, 0x00C2738B); with the
//   shared C3DVector.h pulling in <math.h>, /MD (_DLL -> _CRTIMP dllimport) is what gives that `ff 15` call -- a local dllimport
//   redeclaration of ceil now conflicts with math.h (C2375) or is overridden by it (direct `call _ceil`, 845v846).
// Shape: the event position is read through a const reference; as `desc->Position.Position.SwapYZ()` the function has 849 bytes.
#include <string.h>
#define FABLE_RETAIL_C3DVECTOR_SWAPYZ                // C3DVector::SwapYZ() const decl (0x00C1C070)
#include "libpk/PKCProtectionInstance.h"
#include "engine/C3DVector.h"
#define FABLE_RETAIL_CODA_API
#define FABLE_RETAIL_CODA_SOURCE_API
#include "engine/CodaPositionApi.h"
#define FABLE_RETAIL_CAUDIOFORMAT_LOOP
#define FABLE_RETAIL_CPHYSICALPLAYER_LAYOUT
#define FABLE_RETAIL_CPHYSICALPLAYER_UPDATEMANAGERTIME
#define FABLE_RETAIL_CSOUNDEVENT_STRUCT_TAG
#define FABLE_RETAIL_STATE_OWNER_PASS33
#define FABLE_RETAIL_EVENT_BUFFER_QUEUE_PASS33
#define FABLE_RETAIL_EVENT_PLAY_QUEUE_PASS33
#define FABLE_RETAIL_EVENT_RETRY_QUEUE_PASS33
#define FABLE_RETAIL_EVENT_RESUME_QUEUE_PASS33
#define FABLE_RETAIL_SOUND_EVENT_INITIALISE_PASS33
#define FABLE_RETAIL_EVENT_RESUME_PASS33
#define FABLE_RETAIL_CSOUNDEVENT_LAYOUT_PASS32
#define FABLE_RETAIL_CSOUNDEVENTGROUP
#define FABLE_RETAIL_C3DVECTOR_LIBPK_IMPLICIT_COPY_PASS23
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_STREAMED_PASS23
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_EVENT_PASSES
#define FABLE_RETAIL_POSITIONAL_AUDIO_RESOURCES
#define FABLE_RETAIL_LIBPK_STREAM_BUFFER_DATA_ADDRESS
#include "libpk/CAudioFormat.h"
#include "libpk/CSoundEventGroup.h"
#include "libpk/CSoundEventManager.h"
#include "libpk/CStreamBuffer.h"
#include "libpk/CAudioResources.h"

extern PKCCriticalSection g_soundLock;             // 0x0143BAFC the audio library's module lock

struct SCodaSampleDesc {                        // 28-byte sample description (frame +0x48)
    long m_type;                                // 1 PCM, 8 ADPCM
    long m_channels;
    long m_sampleRate;
    unsigned long m_length;
    unsigned long m_loopStart;
    unsigned long m_loopEnd;
    long m_data;
};
typedef float (__stdcall* CODARangeCallback)(long, long, long, long);
extern "C" {                                    // the CODA C API (__stdcall; nothrow under /EHsc)
CHANDLE __stdcall CODA_BufferCreate(const SCodaSampleDesc* desc);                // 0x00C36080 (landed self row _CODA_BufferCreate@4)
void __stdcall CODA_SetSourceRangeCallback(CHANDLE source, CODARangeCallback callback, long user);   // 0x00C33F20
void __stdcall CODA_SetSourcePropertyFCUnlessAccepted(CHANDLE source, float value);  // 0x00C35F20
void __stdcall CODA_SetSourcePitch(CHANDLE source, float pitch);                // 0x00C35B10
void __stdcall CODA_SourceSetPlayCursor(CHANDLE source, unsigned long cursor);  // 0x00C35E30
long __stdcall CODA_SourcePlay(CHANDLE source, long looping);                   // 0x00C35DD0
}

struct CPlayerList { void Add(CPhysicalPlayer* player); };   // 0x00C21E90, on the event set
float __stdcall FullRange(long, long, long, long);    // 0x00C271B0

void CPhysicalPlayer::Play(CSoundEventManager* manager, SPlayDesc* desc, CSoundEvent* event, SSamplePlaybackPosition* start, float pitch, float gain)
{
    m_pEvent = event;
    PKCProtectionInstance lock(&g_soundLock);
    m_loopsLeft = start->LoopsRemaining;
    m_priority = m_pEvent->Priority;
    m_b3D = desc->Mode != 0;
    if (desc->Mode != 0 && m_pEvent->Channel->m_format.m_channels > 1)
        m_b3D = false;
    if (m_b3D)
        m_pSource = CODA_3DSourceCreate(0x100813);
    else
        m_pSource = CODA_2DSourceCreate(0x10813);
    CStreamBuffer* buffer = m_pEvent->Channel;
    unsigned long offset = (unsigned long)(buffer->m_format.m_length * start->Fraction);
    unsigned long aligned = offset - offset % buffer->m_format.GetBlockAlign();
    if (offset != aligned)
        offset = aligned;
    _CLEVELENVELOPE envelope;                   // the fade description (frame +0x30)
    if (offset)
        envelope.fAttack = manager->FadeInTime * 0.001f;
    else
        envelope.fAttack = 0.0f;
    envelope.fRelease = manager->FadeOutTime * 0.001f;
    envelope.fDecay = 0.0f;
    envelope.fDelay = 0.0f;
    envelope.fHold = 0.0f;
    envelope.fSustain = 1.0f;
    CODA_SourceSetLevelEnvelope(m_pSource, &envelope);
    SCodaSampleDesc sample;
    switch (buffer->m_format.m_codec) {
    case 0: sample.m_type = 1; break;
    case 1: sample.m_type = 8; break;
    }
    sample.m_channels = buffer->m_format.m_channels;
    sample.m_sampleRate = buffer->m_format.m_sampleRate;
    if (m_loopsLeft != 0) {
        m_bArmed = 1;
        m_bLooping = true;
        if (buffer->m_format.HasLoop()) {
            sample.m_loopStart = buffer->m_format.GetLoopStart();
            float tail = (float)ceil(buffer->m_format.GetBytesPerSample());
            sample.m_loopEnd = buffer->m_format.GetLoopEnd() - (unsigned long)tail;
            m_loopPoint = sample.m_loopStart + (sample.m_loopEnd - sample.m_loopStart) / 2;
        } else {
            sample.m_loopStart = 0;
            sample.m_loopEnd = 0;
            m_loopPoint = buffer->m_format.m_length / 2;
        }
    } else {
        sample.m_loopStart = 0;
        sample.m_loopEnd = 0;
        m_loopPoint = buffer->m_format.m_length;
        m_bArmed = 0;
        m_bLooping = false;
    }
    sample.m_length = buffer->m_format.m_length;
    sample.m_data = buffer->GetData(manager);
    m_pSample = CODA_BufferCreate(&sample);
    m_length = buffer->m_format.m_length;
    m_bStarted = false;
    m_bEndTimerRunning = false;
    reinterpret_cast<CPlayerList*>(&manager->m_events)->Add(this);
    if (offset < m_length) {
        if (desc->Mode != 0) {
            if (m_b3D) {
                C3DVector position;
                const C3DVector& eventPosition = desc->Position.Position;
                position = eventPosition.SwapYZ();
                CVECTOR location;
                memcpy(&location,&position,sizeof(location));
                CODA_3DSourceSetPosition(m_pSource,&location);
                CODA_SetSourceRangeCallback(m_pSource, FullRange, 0);
            }
        } else {
            CODA_SetSourcePropertyFCUnlessAccepted(m_pSource, desc->Pan);
        }
        UpdateManagerTime(manager);
        CODA_SourceSetGain(m_pSource, 0.0f);
        CODA_SetSourcePitch(m_pSource, pitch);
        CODA_SourceSetBuffer(m_pSource, m_pSample);
        CODA_SourceSetPlayCursor(m_pSource, offset);
        manager->Resources->UpdateSourcePositions();
        CODA_SourcePlay(m_pSource, IsLooping());
        if (!m_b3D)
            gain *= manager->Gain;
        CODA_SourceSetGain(m_pSource, gain);
    }
}
