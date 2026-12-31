#ifndef FABLE_LIBPK_CAUDIORESOURCES_H
#define FABLE_LIBPK_CAUDIORESOURCES_H
#include "rebuild_abi.h"
struct CSoundEventManager;
#ifdef FABLE_RETAIL_CAUDIORESOURCES_SETREVERBPARAMETERS
namespace LHA { class CReverbParameters; }
#endif

// CSoundEventManager constructs this 0x1c-byte object at 00C11E7A and stores
// it at +0x7BC. Timer dispatch uses the single slot at 012B3290.
struct CAudioResources {
    virtual void Tick();                                    // 00C1C110
    CSoundEventManager* PManager;                           // +04
    void* m_pStream;                                        // +08
    void* m_pVoice;                                         // +0C
    void* m_pBuffer;                                        // +10
    long m_14;
    bool Headphones;                                        // +18
    bool SourcePositionsEnabled;                            // +19

    CAudioResources(void* owner, void* stream);             // 00C1C700
    void Init();                                            // 00C1C220
    void UpdateSourcePositions();                           // 00C1C460
    void SetHeadphones(bool enabled);                       // 00C1C620
    void Update();                                          // 00C1C6A0
#ifdef FABLE_RETAIL_CAUDIORESOURCES_DTOR
    // R-NFB20-2 (b) opt-in (run ares, rows 0x00C1C230 / 0x00C135B0 / 0x00C13470): the destructor is NOT virtual. It stores the
    // vtable 0x012B3290 and releases +10 / +0C / +08; ~CSoundEventManager 0x00C13470 calls it directly before operator delete, and
    // the unreferenced ??_GCAudioResources@@QAEPAXI@Z 0x00C135B0 is the pick-any copy that delete emits. Declaration only.
    ~CAudioResources();                                     // 00C1C230
#endif
#ifdef FABLE_RETAIL_CAUDIORESOURCES_SETREVERBPARAMETERS
    void SetReverbParameters(const LHA::CReverbParameters& parameters);   // 00C1C210
#endif
#ifdef FABLE_RETAIL_CAUDIORESOURCES_LISTENER_ONE
    // Opt-in (rows 0x00C10C10, 0x00C10E50, 0x00C10F40, 0x00C1BEC0, 0x00C1C280): the capture callback and the listener step. Declarations only.
    int SetCaptureOutputCallback(LHA::CCaptureOutput* callback);                                            // 00C1BEC0
    void SetListenerPosition(const C3DVector& position, const C3DVector& front, const C3DVector& top);    // 00C1C280
#endif
#ifdef FABLE_RETAIL_CAUDIORESOURCES_SETHEADROOMBITS
    // R-NFB20-2 (b) opt-in (run ares, rows 0x00C1BED0 / 0x00C10B30; F-NFB20-1): the headroom forwarder that
    // CSoundEventManager::SetHeadroomBits 0x00C10B30 (LHA::CEngine slot 0) calls on the +0x7BC resources; `this` is dead, the bits
    // go to 0x00C336F0 under the profile lock 0x0143BAFC. Descriptive name (libpk has no PDB), after its caller. Declaration only.
    void SetHeadroomBits(unsigned int bits);                // 00C1BED0
#endif
#ifdef FABLE_RETAIL_CAUDIORESOURCES_GETSAMPLERATE_DECL
    // Retail opt-in (row 0x00C1C030): declaration of 0x00C1C030 only, under its decided name and types; off by default, no layout change.
public:
    int GetSampleRate();   // 0x00C1C030
#endif
};
FABLE_STATIC_ASSERT_AT(27, sizeof(CAudioResources) == 0x1c);
#endif
