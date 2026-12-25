#ifndef FABLE_LIBPK_CCODAPLAYBACK_H
#define FABLE_LIBPK_CCODAPLAYBACK_H
#include "engine/CodaSourceTypes.h"
class C3DVector;
struct CPanel;
#ifdef FABLE_RETAIL_LIBPK_POOL_ELEMENTS_PASS33
// Preserve the existing SetVolume and GetPlayProgress parameter identities.
// These manager offsets coincide with Gain and Member888 in CSoundEventManager.
struct CPanel {
    unsigned char Unrecovered00[0x7c0];
    float m_masterVolume;
    unsigned char Unrecovered7c4[0xc4];
    unsigned long m_endTimeout;
};
struct SPlayProgress {
    float m_fraction;
    long m_loopsLeft;
};
#ifdef FABLE_RETAIL_CSOUNDEVENT_STRUCT_TAG
struct CSoundEvent;
#else
class CSoundEvent;
#endif
#endif
struct CCodaPlayback {                          // vtable 0x012B4034 (landed rows 0x00C275E0 / 0x00C27670 / 0x00C27760 name it CCodaPlayback_<addr>)
    virtual void SetSourceProperty20(float value);                        // slot 0 (0x00C275E0, landed)
    virtual void SetVolume(CPanel* panel, float volume);                   // slot 1 (0x00C27620)
#ifdef FABLE_RETAIL_LIBPK_POOL_ELEMENTS_PASS33
    CCodaPlayback();
    ~CCodaPlayback();
    CSoundEvent* PEvent;
    void* PSample;                              // +0x08 the CODA sample that Detach releases with 0x00C36090
#else
    unsigned char _pad04[8];
#endif
    CHANDLE       m_pSource;                    // +0x0C
    long          m_loopsLeft;                  // +0x10 -1 forever, 0 last pass
    unsigned long m_loopPoint;                  // +0x14 play position that ends one pass
    long          m_bArmed;                     // +0x18 position went back below the loop point
#ifdef FABLE_RETAIL_LIBPK_LIST_KEYS
    const unsigned long& GetPriority() const { return m_priority; }        // the key of CPlaybackPriorityList (libpk/CSoundEventLists.h)
    unsigned long m_priority;                   // +0x1C of the event it plays: CSoundEventManager::GetPhysicalPlayer 0x00C10C90 takes the first one below the priority it is given
#else
    unsigned char _pad1c[4];
#endif
    unsigned long m_length;                     // +0x20 source length (landed 0x00C27760)
    bool          m_bLooping;                   // +0x24
    bool          m_b3D;                        // +0x25
    bool          m_bStarted;                   // +0x26
#ifdef FABLE_RETAIL_LIBPK_POOL_ELEMENTS_PASS33
    bool m_bEndTimerRunning;
    unsigned long m_endTimerStart;
    virtual void GetPlayProgress(CPanel*, SPlayProgress*);
    virtual void ResetLoopCount();
    virtual void ResetPlayback();
    virtual void Finish();
#else
    virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05();
#endif
    virtual void SetSourcePropertyFC(float value);                        // slot 6 (0x00C27670, landed)
    virtual void SetPosition(const C3DVector& position);                   // slot 7 (0x00C27550)
#ifdef FABLE_RETAIL_CCODAPLAYBACK_UPDATE
    void Update();                                                         // 0x00C276B0
    void Detach(struct CSoundEventManager* manager);                       // 0x00C27A60
#endif
#ifdef FABLE_RETAIL_CCODAPLAYBACK_UPDATEREVERBLEVEL
    void UpdateReverbLevel(struct CSoundEventManager* manager);            // 0x00C27540 (EVENT_UPDATE_1; descriptive, declaration only)
#endif
#ifdef FABLE_RETAIL_CCODAPLAYBACK_GETSTATUS
    class CString GetStatus();                                             // 0x00C27760, the CODA state of the source as text
#endif
};

#endif
