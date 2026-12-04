#ifndef FABLE_ENGINE_CSOUNDBANKLH_H
#define FABLE_ENGINE_CSOUNDBANKLH_H
#include "engine/CASoundBank.h"
class CSoundSystem;
// CSoundBankLH (vtable 0129C9DC) stores the system and the backend bank returned by slot 10.
class CSoundBankLH : public CASoundBank {
public:
    CSoundSystem* SoundSystem;
    void* BackendBank;
};
FABLE_STATIC_ASSERT(offsetof(CSoundBankLH, BackendBank)==0x10);
#endif
