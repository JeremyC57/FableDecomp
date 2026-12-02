#ifndef FABLE_LIBPK_CAUDIORESOURCES_H
#define FABLE_LIBPK_CAUDIORESOURCES_H
#include "rebuild_abi.h"
struct CSoundEventManager;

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
};
FABLE_STATIC_ASSERT_AT(27, sizeof(CAudioResources) == 0x1c);
#endif
