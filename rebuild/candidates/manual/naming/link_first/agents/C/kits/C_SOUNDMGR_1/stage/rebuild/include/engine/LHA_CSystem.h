#ifndef FABLE_ENGINE_LHA_CSYSTEM_H
#define FABLE_ENGINE_LHA_CSYSTEM_H
#include "rebuild_abi.h"
// FableWin TPI 70B63, list 70B62. Slots 0..13 are pure, 14 is the destructor.
namespace LHA {
class CBinaryDataWriter {
public:
    virtual bool Write(void*, unsigned int) = 0;
};
class CAtmosSystem;
class CMusicSystem;
class CEngine;
class CMixer;
class CEventTriggers;
class CCustomDrivers;
class CBank;
// FableWin 70C5D, 70ABD. Preload2LocalCache is not forwarded in the PC request.
class CLoadBankOptions {
public:
    enum EEventTriggerScope { E_SCOPE_NONE, E_SCOPE_GLOBAL, E_SCOPE_LOCAL };
#ifdef FABLE_RETAIL_LHA_CLOADBANKOPTIONS_CTOR
    // Opt-in (row 0x00A0B630 CSoundBankLH::Open): both PDB records have the user-written default constructor. The defaults are read from its
    // expansion there (0x00A0B64B..0x00A0B663): both scopes local, every flag clear.
    CLoadBankOptions()
        : TextEventTriggerScope(E_SCOPE_LOCAL), NumericEventTriggerScope(E_SCOPE_LOCAL)
        , GenerateEventTriggersFromWavNames(false), StoreFullText(false), AllowSubEventDecoding(false), Preload2LocalCache(false)
        , ProcessGainSendFaderFlags(false), ProcessPitchSendFaderFlags(false), ProcessEnvironmentFlags(false) { }
#endif
    unsigned int TextEventTriggerScope, NumericEventTriggerScope;
    bool GenerateEventTriggersFromWavNames, StoreFullText, AllowSubEventDecoding;
    bool Preload2LocalCache;
    bool ProcessGainSendFaderFlags, ProcessPitchSendFaderFlags, ProcessEnvironmentFlags;
};
class CDebugSystem;
class CGameMap;
// TPI 70B76 and 70B7B.
class CInitialiseAtmosOptions {
public:
#ifdef FABLE_RETAIL_LHA_CINITIALISEATMOSOPTIONS_CTOR
    // Retail opt-in (MC4, 2026-12-19): FableWin TPI declares the default constructor (out of line, 0x00C087B0: GameMap = 0).
    CInitialiseAtmosOptions();
#endif
    CGameMap* GameMap;
};
class CInitialiseMusicOptions {
public:
#ifdef FABLE_RETAIL_LHA_CINITIALISEMUSICOPTIONS_CTOR
    // Opt-in (rows 0x00A3EF00, 0x00C08800, 0x00C087C0): FableWin.pdb and Ego_r.pdb declare both.
    CInitialiseMusicOptions();                                 // 0x00C08800
    void SetGainSendFader(unsigned int fader, bool enable);    // 0x00C087C0
#endif
    unsigned short GainSendFaders, PitchSendFaders;
    unsigned int OutputPCMBufferCount, OutputPCMBufferSampleSize;
    unsigned int OutputPCMPreloadBufferCount, DiskByteGranularity;
    unsigned int DiskFrontBufferCount, DiskBackBufferCount;
};
class CSystem {
public:
    virtual void Process() = 0;
    virtual bool ExtractMetaData(const unsigned short*, CBinaryDataWriter&) = 0;
    virtual void EnableAtmosSystem(const CInitialiseAtmosOptions&) = 0;
    virtual CAtmosSystem* GetAtmosSystem() = 0;
    virtual void EnableMusicSystem(const CInitialiseMusicOptions&) = 0;
    virtual CMusicSystem* GetMusicSystem() = 0;
    virtual CEngine* GetEngine() = 0;
    virtual CMixer* GetMixer() = 0;
    virtual CEventTriggers* GetEventTriggers() = 0;
    virtual CCustomDrivers* GetCustomDrivers() = 0;
    virtual CBank* LoadBank(const unsigned short*, const CLoadBankOptions&) = 0;
    virtual void SetBankParsingBufferSize(unsigned int) = 0;
    virtual CDebugSystem* GetDebugSystem() = 0;
    virtual void DeleteMe() = 0;
    virtual ~CSystem() {}
};
}
FABLE_STATIC_ASSERT_AT(59, sizeof(LHA::CLoadBankOptions)==16);
FABLE_STATIC_ASSERT_AT(60, sizeof(LHA::CSystem)==4);
FABLE_STATIC_ASSERT_AT(61, sizeof(LHA::CInitialiseMusicOptions)==28);
#endif
