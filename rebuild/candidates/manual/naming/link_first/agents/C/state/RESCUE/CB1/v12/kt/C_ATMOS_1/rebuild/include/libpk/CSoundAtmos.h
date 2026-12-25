#ifndef FABLE_LIBPK_CSOUNDATMOS_H
#define FABLE_LIBPK_CSOUNDATMOS_H
// The atmospheres of the sound library: CSoundAtmos implements LHA::CAtmos, CSoundAtmosChannel implements LHA::CChannel and CFlagOverride implements LHA::CMixerConfiguration.
// The three interfaces and the names of their slots come from the type records of FableWin.pdb and Ego_r.pdb. The implementing classes have no PDB and no RTTI, so their names are
// descriptive; CSoundAtmos and CSoundAtmosChannel follow the library's pattern (CSoundSystem implements LHA::CSystem). The game's own CSoundAtmosLH and CSoundAtmosChannelLH are other
// classes: they sit in the game and only use these interfaces.
//   CSoundAtmos          table 0x012B46FC, constructor 0x00C2CBD0, destructor 0x00C2CC60, 0x44 bytes
//   CSoundAtmosChannel   table 0x012B53B0, constructor 0x00C38570, destructor 0x00C38470, 0x4C bytes (its creator 0x00C2C7E0 asks for that much)
//   CFlagOverride        table 0x012B4630, constructor 0x00C2C6B0, destructor 0x00C147D0, 12 bytes
// CMixerConfiguration's table is 0x012B2828, CChannel's 0x012B53A0.
#ifndef FABLE_RETAIL_LIBPK_EVENT_SCRIPT_CTOR_PASS23
#define FABLE_RETAIL_LIBPK_EVENT_SCRIPT_CTOR_PASS23                     // the opt-in of libpk/PKCTRRedblackTree.h
#endif
#ifndef FABLE_RETAIL_RAMPED_PARAM_SET_TARGET_PASS29
#define FABLE_RETAIL_RAMPED_PARAM_SET_TARGET_PASS29                     // the opt-ins of libpk/CFader.h for CRampedParam
#endif
#ifndef FABLE_RETAIL_CRAMPEDPARAM_DEFAULT_CTOR
#define FABLE_RETAIL_CRAMPEDPARAM_DEFAULT_CTOR
#endif
#include "rebuild_abi.h"
#include <stddef.h>
#include "engine/LHA_CAtmos.h"
#define FABLE_RETAIL_LHA_CCHANNEL_MIXER
#include "libpk/LHA_CChannel.h"
#include "libpk/CFader.h"                                               // CRampedParam
#define FABLE_RETAIL_PKCTRMULTIKEYEDLIST
#define FABLE_RETAIL_PKCTRUNKEYEDLIST
#define FABLE_RETAIL_PKCTRKEYEDLIST_DTOR_INLINE
#include "libpk/PKCTRKeyedList.h"                                     // and PKCTRList.h
#include "libpk/PKCTRRedblackTree.h"
class PKCDeferredBank;
class CSoundAtmos;
class CSoundAtmosChannel;
namespace LHA { class CInitialiseAtmosOptions; class CGameMap; }        // engine/LHA_CSystem.h
struct CDriverGroup;                                                    // libpk/CDriverGroup.h
struct CSoundSystem;                                                    // libpk/CSoundSystem.h
class CResourceRegistry;
class CInstanceRegistry;

// Which faders of the mixer take part in the gain and in the pitch: a mask of the faders that are set here and their on / off bits.
class CFlagOverride : public LHA::CMixerConfiguration {
public:
    CFlagOverride();                                                    // 0x00C2C6B0
    virtual void SetGainFaderSend(unsigned int fader, bool on);         // slot 0: 0x00C2C590
    virtual void SetPitchFaderSend(unsigned int fader, bool on);        // slot 1: 0x00C2C600
#ifdef FABLE_RETAIL_FLAG_OVERRIDE_DESTRUCTOR_DECLARED
    virtual ~CFlagOverride();                                           // opt-in (row 0x00C38570): its unwind funclet 0x01214787 calls 0x00C147D0; declared only, so that the unit adds no copy
#endif
    unsigned short m_pitchMask;                                         // +0x04
    unsigned short m_pitchValue;                                        // +0x06
    unsigned short m_gainMask;                                          // +0x08
    unsigned short m_gainValue;                                         // +0x0A
};

class CSoundAtmosChannel : public LHA::CChannel {
public:
    CSoundAtmosChannel(CSoundAtmos* atmos, CDriverGroup* group, float gain);                // 0x00C38570
    virtual void DeleteMe();                                            // slot 0: 0x00C38410
    virtual void SetGain(float gain, float time);                       // slot 1: 0x00C38600
    virtual LHA::CMixerConfiguration* GetMixerConfiguration();          // slot 2: 0x00C38400
    virtual ~CSoundAtmosChannel();                                      // 0x00C38470; slot 3: 0x00C38680
    LHA::CBank* const& GetBank() const;                                 // the key of CSoundAtmosBankChannelList: the bank of its driver group; inline in the four comparators
    CSoundAtmos* m_pAtmos;                                              // +0x04
    CDriverGroup* m_pGroup;                                             // +0x08 the drivers it plays
    CRampedParam m_gain;                                                // +0x0C
    CFlagOverride m_mixer;                                              // +0x40
};

// The two lists of the atmosphere system.
class CSoundAtmosList : public PKCTRUnkeyedList<CSoundAtmos> {          // table 0x012B29B0; its base has 0x012B2920
public:
    CSoundAtmosList(PKCTRAllocator* allocator) : PKCTRUnkeyedList<CSoundAtmos>(&m_tree), m_tree(allocator) { }                             // 0x00C15900
    virtual ~CSoundAtmosList() { }                                      // 0x00C15950
    PKCTRRedblackTree m_tree;                                           // +0x08
};
class CSoundAtmosBankChannelList : public PKCTRMultiKeyedList<CSoundAtmosChannel, LHA::CBank*, &CSoundAtmosChannel::GetBank> {   // table 0x012B28D8, its base has 0x012B2968: every channel of the system, by bank
public:
    CSoundAtmosBankChannelList(PKCTRAllocator* allocator) : PKCTRMultiKeyedList<CSoundAtmosChannel, LHA::CBank*, &CSoundAtmosChannel::GetBank>(&m_tree), m_tree(allocator) { }     // 0x00C159A0
    virtual ~CSoundAtmosBankChannelList() { }                           // 0x00C154F0
    CSoundAtmosChannel* FindBankChannel(LHA::CBank* bank) { return FindByKey(bank); }       // the bank by value: retail copies it into a new local for every call (0x00C14AD0)
    PKCTRRedblackTree m_tree;                                           // +0x08
};

// One place of a sound in a map: made by the map system, at most one for each handle.
struct CResourceEntry {
    const unsigned long& GetHandle() const { return m_handle; }        // the key of CResourceKeyIndex (comparators 0x00C2B460 to 0x00C2B4C0)
    unsigned char _pad00[8];
    unsigned long m_handle;                                             // +0x08
    unsigned char _pad0c[0x154];
    float m_gain;                                                       // +0x160
};
class CResourceKeyIndex : public PKCTRKeyedList<CResourceEntry, unsigned long, &CResourceEntry::GetHandle> {           // table 0x012B42B0
public:
    CResourceKeyIndex(PKCTRAllocator* allocator);
    virtual ~CResourceKeyIndex();
    PKCTRRedblackTree m_tree;                                           // +0x08
};
// The map system of the atmospheres (constructor 0x00C2A8C0, destructor 0x00C2A9B0, 0xD4 bytes). Three of its four lists are only kept as room here.
class CResourceRegistry {
public:
    void SetEntryValue(unsigned long handle, float gain);               // 0x00C2A300
    bool HasEntry(unsigned long handle);                                // 0x00C2A320
    void ReleaseByKey(unsigned long handle);                            // 0x00C2A6D0
    void ReleaseOwnerEntries(void* owner);                              // 0x00C2A640
    PKCDeferredBank* m_pSystem;                                         // +0x00
    bool m_bDirty;                                                      // +0x04 look at every map again
    unsigned char m_lists08[0x60];                                      // +0x08 table 0x012B4460, +0x38 table 0x012B4268
    CResourceKeyIndex m_byHandle;                                       // +0x68
    unsigned char m_list98[0x30];                                       // +0x98 table 0x012B42F8
    float m_blendTime;                                                  // +0xC8
    bool m_bMuted;                                                      // +0xCC
    bool m_bFrozen;                                                     // +0xCD
    bool m_bSFXRangeOverrides;                                          // +0xCE
    LHA::CGameMap* m_pGameMap;                                          // +0xD0
};
// What the atmospheres have started and what still plays (constructor 0x00C2BD90, destructor 0x00C2BE10, 0x64 bytes).
class CInstanceRegistry {
public:
    void DestroyOwnerInstances(void* owner);                            // 0x00C2BC10
};

// The atmosphere system: LHA::CAtmosSystem, table 0x012B29F8, 0xA4 bytes; the names of its slots come from the interface's type records.
class PKCDeferredBank : public LHA::CAtmosSystem {
public:
    PKCDeferredBank(CSoundSystem* system, const LHA::CInitialiseAtmosOptions& options, int limit);                                  // 0x00C14E40
    virtual void UpdateMaps();                                           // slot 0: 0x00C14B20
    virtual void MuteMaps(bool mute);                                    // slot 1: 0x00C14B50
    virtual void FreezeMaps(bool freeze);                                // slot 2: 0x00C14BC0
    virtual void SetMapSFXRangeOverrides(bool overrides);                // slot 3: 0x00C14930
    virtual void SetMapHandleGain(unsigned int handle, float gain);      // slot 4: 0x00C148C0
    virtual bool IsMapHandleActive(unsigned int handle);                 // slot 5: 0x00C14970
    virtual void RemoveMapHandle(unsigned int handle);                   // slot 6: 0x00C149E0
    virtual void SetMapBlendTime(float time);                            // slot 7: 0x00C14820
    virtual void SetSFXDampingDistance(float distance);                  // slot 8: 0x00C14860
    virtual void SetSFXDampingWeight(float weight);                      // slot 9: 0x00C14890
    virtual void DeleteMe();                                             // slot 10: 0x00C14C30
    virtual LHA::CMixerConfiguration* GetGeneralMixerConfiguration();    // slot 11: 0x00C147F0
    virtual LHA::CMixerConfiguration* GetAmbientMixerConfiguration();    // slot 12: 0x00C14800
    virtual LHA::CMixerConfiguration* GetSFXMixerConfiguration();        // slot 13: 0x00C14810
    virtual LHA::CAtmos* NewAtmos();                                     // slot 14: 0x00C14C40
    virtual unsigned int GetAtmosCount();                                // slot 15: 0x00C14CA0
    virtual LHA::CAtmos* GetAtmos(unsigned int index);                   // slot 16: 0x00C14D00
    virtual ~PKCDeferredBank();                                         // 0x00C14F90; slot 17: 0x00C15A10
    void DeleteAtmos(LHA::CAtmos* atmos);                               // 0x00C14A50
    void DeleteBankChannels(LHA::CBank* bank);                          // 0x00C14AD0: before a bank goes, every channel that plays one of its groups
    CSoundSystem* m_pSoundSystem;                                       // +0x04
    CResourceRegistry* m_pResources;                                    // +0x08 the map system
    CInstanceRegistry* m_pInstances;                                    // +0x0C what Play has started
    CSoundAtmosList m_atmospheres;                                      // +0x10
    CSoundAtmosBankChannelList m_channels;                              // +0x40
    long m_70, m_74;                                                    // +0x70 (constructor 0x00C2D0C0)
    CFlagOverride m_generalMixer;                                       // +0x78 GetGeneralMixerConfiguration 0x00C147F0
    CFlagOverride m_ambientMixer;                                       // +0x84 GetAmbientMixerConfiguration 0x00C14800
    CFlagOverride m_sfxMixer;                                           // +0x90 GetSFXMixerConfiguration 0x00C14810
    float m_sfxDampingDistance;                                         // +0x9C (SetSFXDampingDistance 0x00C14860)
    float m_sfxDampingWeight;                                           // +0xA0 (SetSFXDampingWeight 0x00C14890)
};

// The channels of one atmosphere, in no order but that of their addresses.
class CSoundAtmosChannelList : public PKCTRUnkeyedList<CSoundAtmosChannel> {   // table 0x012B46B8, 0x30 bytes; its base has 0x012B4670
public:
    CSoundAtmosChannelList(PKCTRAllocator* allocator) : PKCTRUnkeyedList<CSoundAtmosChannel>(&m_tree), m_tree(allocator) { }               // 0x00C2CFE0
    virtual ~CSoundAtmosChannelList() { }                               // 0x00C2D030
    PKCTRRedblackTree m_tree;                                           // +0x08
};

class CSoundAtmos : public LHA::CAtmos {
public:
    CSoundAtmos(PKCDeferredBank* system);                               // 0x00C2CBD0
    virtual void DeleteMe();                                            // slot 0: 0x00C2C750
    virtual LHA::CChannel* NewChannel(LHA::CBank& bank, unsigned int group, float gain);    // slot 1: 0x00C2C7E0
    virtual int Play(unsigned int id, float gain, const LHA::CVector& position, bool a, bool b);                                    // slot 2: 0x00C2CAD0
    virtual unsigned int GetChannelCount();                             // slot 3: 0x00C2C970
    virtual LHA::CChannel* GetChannel(unsigned int index);              // slot 4: 0x00C2C9D0
    virtual LHA::CMixerConfiguration* GetMixerConfiguration();          // slot 5: 0x00C2C730
    virtual int AddToMapSystem(unsigned int id, float a, float b, float c, float d, float e);                                       // slot 6: 0x00C2CA40
    virtual ~CSoundAtmos();                                             // 0x00C2CC60; slot 7: 0x00C2D0A0
    void DeleteChannel(LHA::CChannel* channel);                         // 0x00C2C8F0
    PKCDeferredBank* m_pSystem;                                         // +0x04
    CSoundAtmosChannelList m_channels;                                  // +0x08
    CFlagOverride m_mixer;                                              // +0x38
};
#ifdef FABLE_RETAIL_CSOUNDATMOSCHANNEL_GETBANK                          // for the comparators: the group's class
#include "libpk/CDriverGroup.h"
inline LHA::CBank* const& CSoundAtmosChannel::GetBank() const { return reinterpret_cast<LHA::CBank* const&>(m_pGroup->m_pBank); }      // the group calls the bank's class CScriptHost, which implements LHA::CBank
#endif
FABLE_STATIC_ASSERT(sizeof(CFlagOverride) == 12);
FABLE_STATIC_ASSERT(sizeof(CSoundAtmosChannelList) == 0x30);
FABLE_STATIC_ASSERT(offsetof(PKCDeferredBank, m_channels) == 0x40);
FABLE_STATIC_ASSERT(offsetof(PKCDeferredBank, m_generalMixer) == 0x78);
FABLE_STATIC_ASSERT(sizeof(PKCDeferredBank) == 0xa4);
FABLE_STATIC_ASSERT(offsetof(CResourceEntry, m_gain) == 0x160);
FABLE_STATIC_ASSERT(offsetof(CResourceRegistry, m_blendTime) == 0xc8);
FABLE_STATIC_ASSERT(sizeof(CResourceRegistry) == 0xd4);
FABLE_STATIC_ASSERT(offsetof(CSoundAtmos, m_mixer) == 0x38);
FABLE_STATIC_ASSERT(sizeof(CSoundAtmos) == 0x44);
FABLE_STATIC_ASSERT(offsetof(CSoundAtmosChannel, m_mixer) == 0x40);
FABLE_STATIC_ASSERT(sizeof(CSoundAtmosChannel) == 0x4c);
#endif
