#ifndef FABLE_ENGINE_CSOUNDBANKLH_H
#define FABLE_ENGINE_CSOUNDBANKLH_H
#ifdef FABLE_RETAIL_CSOUNDBANKLH_CLASS
// Opt-in (the rows of the CSoundBankLH unit): the whole class. RTTI .?AVCSoundBankLH@@ : CASoundBank; table 0x0129C9DC, 0x20 bytes (operator new in
// 0x00A3E430). The class is in no PDB: the overrides take the names of the CASoundBank record; the constructor's argument type, slot 11 and the
// members are descriptive. The library side (LHA::CSystem, CBank, CEventTriggers, CDriver) is the public interface in FableWin.pdb / Ego_r.pdb.
#define FABLE_RETAIL_CASOUNDBANK_SYMBOLMAP
#define FABLE_RETAIL_CSOUNDMANAGERLH_LHA_SYSTEM
#define FABLE_RETAIL_LHA_CLOADBANKOPTIONS_CTOR
#endif
#include "engine/CASoundBank.h"
#ifdef FABLE_RETAIL_CSOUNDBANKLH_CLASS
#include "engine/LHA_CBank.h"
#include "engine/CSoundManagerLH.h"
class CSoundBankResource_00a0b9a0;                                           // target of the counted pointer at +0x14 (descriptive)
class CSoundBankLH : public CASoundBank {
public:
    CSoundBankLH(CSoundManagerLH* manager);                                  // 0x00A0BAC0
    virtual ~CSoundBankLH();                                                 // 0x00A0B9A0
    virtual void Open(const CWideString& fileName);                          // slot 1  0x00A0B630
    virtual void Close();                                                    // slot 2  0x00A0B6C0
    virtual void SetBinaryLocation(const CWideString& location);             // slot 3  0x00A0B6E0
    virtual CCountedPointer<const CASoundBankSoundData> GetSoundData(long sound, bool wait) const;   // slot 4  0x00A0BA20
    virtual bool IsSoundDataLoaded(long sound, bool wait) const;             // slot 5  0x00A0B8D0
    virtual float GetSoundDuration(long sound) const;                        // slot 6  0x00A0B900
    virtual void SetAtmosVolume(float volume);                               // slot 7  0x00A0B980
    virtual void SetAsAtmosBank();                                           // slot 8  0x00A0B990
    virtual bool IsCriteriaRegistered(const CCharString& criteria) const;    // slot 9  0x00A0BA40
    virtual bool IsAtmosBank() const;                                        // slot 10 0x00A0BDE0
    virtual unsigned int GetAudioDriverCount() const;                        // slot 11 0x00A0B8E0 (descriptive: returns LHA::CBank::GetAudioDriverCount)
private:
    CSoundManagerLH* Manager;                                                // +0x0c
    LHA::CBank* BackendBank;                                                 // +0x10
    CCountedPointer<CSoundBankResource_00a0b9a0> Resource;                   // +0x14
    bool Atmos;                                                              // +0x1c
};
FABLE_STATIC_ASSERT_AT(20, sizeof(CSoundBankLH) == 0x20);
#else
class CSoundSystem;
// CSoundBankLH (vtable 0129C9DC) stores the system and the backend bank returned by slot 10.
class CSoundBankLH : public CASoundBank {
public:
    CSoundSystem* SoundSystem;
    void* BackendBank;
};
FABLE_STATIC_ASSERT_AT(11, offsetof(CSoundBankLH, BackendBank)==0x10);
#endif
#endif
