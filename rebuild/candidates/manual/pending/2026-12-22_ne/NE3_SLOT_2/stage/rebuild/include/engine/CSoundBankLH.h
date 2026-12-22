#ifndef FABLE_ENGINE_CSOUNDBANKLH_H
#define FABLE_ENGINE_CSOUNDBANKLH_H
#include "engine/CASoundBank.h"
class CSoundSystem;
// CSoundBankLH (vtable 0129C9DC) stores the system and the backend bank returned by slot 10.
class CSoundBankLH : public CASoundBank {
public:
#ifdef FABLE_RETAIL_CASOUNDBANK_ATMOS_QUERIES
    // Opt-in (row 0x00A0BDE0): the slot-10 override (vtable 0x0129C9DC), which returns the flag slot 8 sets. Descriptive names.
    virtual unsigned char IsAtmos();                                         // 10 0x00A0BDE0
#endif
    CSoundSystem* SoundSystem;
    void* BackendBank;
#ifdef FABLE_RETAIL_CASOUNDBANK_ATMOS_QUERIES
    unsigned char _unmodelled_14[8];                                         // +0x14
    unsigned char Atmos;                                                     // +0x1c, set by SetAtmos (slot 8)
#endif
};
FABLE_STATIC_ASSERT_AT(11, offsetof(CSoundBankLH, BackendBank)==0x10);
#endif
