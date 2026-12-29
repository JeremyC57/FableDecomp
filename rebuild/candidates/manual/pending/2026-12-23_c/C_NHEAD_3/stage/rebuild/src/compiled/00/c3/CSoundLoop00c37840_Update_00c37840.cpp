// CSoundResource::Update() -- per-frame upkeep of a looping sound: drop a finished voice, stop the voice when the volume is zero, start it (with default play parameters and the current volume) when silent, else push the new volume to the playing voice
// Leaf: ?Update@CSoundResource@@QAEXXZ
// Naming (naming wave 21, DECISIONS_W20_RESOLVED): the play-parameter record is CPKVoiceParams (ctor 0x00C10A30; setters SetMinDistance 0x00C20480 / SetMaxDistance 0x00C204A0 / SetScale 0x00C20420, descriptive) and the table Play 0x00C13140 is called on is the landed CSoundEventManager (CSoundSystem+0x38, vtable 0x012B2748).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C37840, length 232 bytes, plain `ret`.
// Identity: library code in the 0x00C3xxxx module; the catalog label "CPlayer::CPlayer::OnModeActivityUpdate" is
// propagated (`this` is the registry's CSoundResource, libpk/CAmbientSoundList.h). Single caller 0x00C2A464. Class and member names
// are descriptive; the volume is the peak that the visitors collect (+0xc).
// Callees: DropFinishedVoice 0x00C377F0 and GetEventManager 0x00C377E0 (`[this]->[0]->[4]->[38h]`)
// of the same record; the event manager's virtual slots 22 (+0x58, EventStop) and 25 (+0x64, EventSetGain) and its
// Play 0x00C13140 (number, 0, &params); in the constructor of the parameters, expanded here, the constructors of
// CSoundPlayParameterOverride 0x00C203A0 and CSoundPosition 0x00C20390; CSoundPlayParameterOverride::SetLoopCount 0x00C20440. Float 0.0f @ 0x0122DEDC.
// Shape: the voice handle is read into edi before the volume compare (`fld [0.0f] ; fld [esi+0Ch] ; fucompp ; test
// ah,44h ; jp`); the 0x50-byte play parameters are a local whose inline constructor runs the two member constructors
// with the scalar initialisers in declaration order around them; the caller's own assignments follow.
#define FABLE_RETAIL_PACKED_RESOURCE_OPTIONS_PASS31
#define FABLE_RETAIL_CPKVOICEPARAMS_FIELDS_P50
#define FABLE_RETAIL_CPKVOICEPARAMS_LOAD_P50
#include "libpk/CPKVoiceParams.h"

// Local: the branch of libpk/CSoundEventManager.h with the whole class table does not declare Play yet. The two named slots are those of LHA::CEngine.
struct CSoundEventManager {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21();
    virtual void EventStop(unsigned int event);         // slot 22 (+0x58)
    virtual void v23(); virtual void v24();
    virtual void EventSetGain(unsigned int event, float gain);      // slot 25 (+0x64)
    long Play(long soundID, long flags, const CPKVoiceParams* params);   // 0x00C13140
};

#define FABLE_RETAIL_CSOUNDRESOURCE_MEMBERS
#include "libpk/CAmbientSoundList.h"                // CSoundResource

void CSoundResource::Update()
{
    DropFinishedVoice();
    long voice = m_voice;
    if (Peak == 0.0f) {
        if (voice != -1) {
            GetEventManager()->EventStop(voice);
            m_voice = -1;
        }
        return;
    }
    if (voice == -1) {
        CPKVoiceParams params;
        params.EmitterId = -1;
        params.Is3D = 0;
        params.Overrides.SetLoopCount(-1);
        params.Gain = Peak;
        m_voice = GetEventManager()->Play(m_number, 0, &params);
    } else {
        GetEventManager()->EventSetGain(voice, Peak);
    }
}
