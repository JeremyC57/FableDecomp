#ifndef FABLE_LIBPK_CSOUNDSYSTEM_H
#define FABLE_LIBPK_CSOUNDSYSTEM_H
#ifdef FABLE_RETAIL_SOUND_SYSTEM_OWNER_PASS33
#include "libpk/CSoundSystemOwner.h"
#else
// libpk sound system interface (agentC40, rows 0x00A3E520 / 0x00A3E830): the object CSoundManagerLH keeps at +0x40 (created by the
// factory 0x00C096E0; vtable 0x012B1E24). The audio library has no PDB and no RTTI names: every class and method name here is
// DESCRIPTIVE, spelled as the landed CSoundManagerLH rows spell them (CSoundSystem, CSoundPlayer, CSoundEventManager, GetEventManager);
// slots no landed row calls keep the rows' vNN spelling. A virtual's name never reaches the bytes (calls go through the vtable).
// Slot evidence: system slot 5 0x00C0A570 `mov eax,[ecx+60h] ; ret` (the music player: slot 1 play 0x00A3E4B0, slot 2 stop
// 0x00A3E520, slot 6 state 0x00A3E480), slot 6 0x00C0A590 `mov eax,[ecx+38h] ; ret` (the event manager: slot 1 0x00A3E830).
class CSoundPlayer {
public:
    virtual void v00();
    virtual void v01();                                                  // slot 1 (+0x04) play a music file (0x00A3E4B0)
    virtual void Stop(unsigned long fadeOutMS);                          // slot 2 (+0x08)
};
#ifdef FABLE_RETAIL_LIBPK_CSOUNDEVENTMANAGER_PLAYSLOTS
// Nested opt-in (audit of hand3c2 row 0x00AABF60 CSoundEmitterLH::PlaySample): the event manager's play entries, slot 14 (+0x38) bank sample
// (0x00AAC14F `call [edx+38h]`) and slot 16 (+0x40) sample query (0x00AAC112 `call [ebx+40h]`), spelled as the landed CSoundEmitterLH rows
// spell them (descriptive). The engine bank and the sample query stay the callers' classes.
class CEngineBankLH;
class CSampleQueryLH;
namespace LHA { class CEventPlayOptions; }
#endif
class CSoundEventManager {
public:
    virtual void v00();
    virtual void SetMonitorAllowedPostStopTailDurationMS(unsigned long duration);   // slot 1 (+0x04)
#ifdef FABLE_RETAIL_LIBPK_CSOUNDEVENTMANAGER_PLAYSLOTS
    virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual long PlayBankSample(CEngineBankLH* bank, long group, long index, const LHA::CEventPlayOptions& options);   // slot 14 (+0x38)
    virtual void v15();
    virtual long PlayEvent(const CSampleQueryLH& query, const LHA::CEventPlayOptions& options);                         // slot 16 (+0x40)
#endif
};
#ifdef FABLE_RETAIL_CUSTOM_DRIVERS_PASS32
#include "libpk/PKCCustomDrivers.h"
namespace LHA { class CMixer; class CEventTriggers; }
#endif
class CSoundAtmosFactory;
class CSoundSystem {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
#ifdef FABLE_RETAIL_CSOUNDMANAGERLH_ATMOS_MAPS
    virtual CSoundAtmosFactory* GetAtmosFactory();
#else
    virtual void v03();
#endif
    virtual void v04();                                                  // slot 4 (+0x10) initialise from the voice configuration (0x00A3EF00)
    virtual CSoundPlayer* GetPlayer();                                   // slot 5 (+0x14) 0x00C0A570
    virtual CSoundEventManager* GetEventManager();                       // slot 6 (+0x18) 0x00C0A590
#ifdef FABLE_RETAIL_CUSTOM_DRIVERS_PASS32
    virtual LHA::CMixer* GetMixer();
    virtual LHA::CEventTriggers* GetEventTriggers();
    virtual LHA::CCustomDrivers* GetCustomDrivers();
    unsigned char Unrecovered04[0x68];
    PKCCustomDrivers* CustomDrivers;
#endif
};
#endif
#endif
