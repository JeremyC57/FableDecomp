#ifndef FABLE_ENGINE_LHA_CENGINE_H
#define FABLE_ENGINE_LHA_CENGINE_H
namespace LHA {
#ifdef FABLE_RETAIL_LHA_CENGINE_INTERFACE
class CEventParamsCallback; class CCaptureOutput; class CVector; class CET; class CDriver; class CBank; class CEventPlayOptions;
// FableWin TPI (class LHA::CReverbParameters, size 84): one member, the 21 reverb floats.
class CReverbParameters {
public:
    float Parameters[21];
};
#endif
// Public sound-engine interface. This declaration provides its output enum.
// Ego_r LF_ENUM 0x62C8B and FableWin LF_ENUM 0x70BB7.
class CEngine {
public:
    enum EOutputConfigs {
        E_OUTPUT_CONFIG_HEADPHONES = 0,
        E_OUTPUT_CONFIG_SPEAKERS = 1
    };
#ifdef FABLE_RETAIL_LHA_CENGINE_INTERFACE
    // Retail opt-in (MC4, 2026-12-19): the 37 pure slots of LHA::CEngine in FableWin TPI order (names, offsets and parameter
    // lists; the same as the CSoundEventManager LHA_ENGINE branch, table 0x012B2748). VC7.1 lays the overloads of one name out in
    // reverse declaration order, so each overload group is declared last slot first. Reached through LHA::CSystem::GetEngine.
    virtual void SetHeadroomBits(unsigned int bits) = 0;                                          // +0
    virtual void SetCodaMonitorAllowedPostStopTailDurationMS(unsigned int duration) = 0;          // +4
    virtual void EnableHRTFHemisphereMirroring(bool enable) = 0;                                  // +8
    virtual void SetEventParamsCallback(CEventParamsCallback* callback) = 0;                      // +12
    virtual int GetSampleRate() = 0;                                                              // +16
    virtual int SetCaptureOutputCallback(CCaptureOutput* callback) = 0;                           // +20
    virtual void SetInterruptBehaviourIncorporatesPriority(bool on) = 0;                          // +24
    virtual void SetPlatform2DGain(float gain) = 0;                                               // +28
    virtual float GetPlatform2DGain() = 0;                                                        // +32
    virtual int SetOutputConfig(EOutputConfigs config) = 0;                                       // +36
    virtual EOutputConfigs GetOutputConfig() = 0;                                                 // +40
    virtual int SetRolloffCurve(float rolloff) = 0;                                               // +44
    virtual void SetListenerSpatialData(const CVector& position, const CVector& front, const CVector& top) = 0; // +48
    virtual void SetListenerPos(const CVector& position) = 0;                                     // +52
    virtual int PlayEvent(const CET& event, const CEventPlayOptions& options) = 0;                // +64
    virtual int PlayEvent(CDriver* driver, float gain, const CEventPlayOptions& options) = 0;     // +60
    virtual int PlayEvent(CBank& bank, unsigned int group, unsigned int index, const CEventPlayOptions& options) = 0; // +56
    virtual int FindEvent(unsigned int id, CDriver* driver) = 0;                                  // +72
    virtual int FindEvent(unsigned int id, const CET& event) = 0;                                 // +68
    virtual void StopAllEvents() = 0;                                                             // +76
    virtual void StopEmitterEvents(unsigned int emitter) = 0;                                     // +80
    virtual void StopEventsWithUserData(unsigned int userData) = 0;                               // +84
    virtual void EventStop(unsigned int event) = 0;                                               // +88
    virtual void EventRelease(unsigned int event) = 0;                                            // +92
    virtual void EventSetPan(unsigned int event, float pan) = 0;                                  // +96
    virtual void EventSetGain(unsigned int event, float gain) = 0;                                // +100
    virtual void EventSetPitch(unsigned int event, float pitch) = 0;                              // +104
    virtual void EventSet3DPos(unsigned int event, const CVector& position) = 0;                  // +108
    virtual float EventGetPosition(unsigned int event, int& state) = 0;                           // +112
    virtual int EventGetState(unsigned int event) = 0;                                            // +116
    virtual unsigned int GetWaitingEventCount() = 0;                                              // +120
    virtual unsigned int GetPlayingEventCount() = 0;                                              // +124
    virtual void SetReverbTailWaitTimeMS(float time) = 0;                                         // +128
    virtual void SetReverbFadeUpTimeMS(float time) = 0;                                           // +132
    virtual void SetReverbFadeDownTimeMS(float time) = 0;                                         // +136
    virtual bool SetReverbParameters(const CReverbParameters& parameters) = 0;                    // +140
    virtual void SetReverbLevel(float level, float time) = 0;                                     // +144
#endif
};
}
#endif
