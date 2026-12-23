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
#include "libpk/LHA_CChannel.h"
#include "libpk/CFader.h"                                               // CRampedParam
#include "libpk/PKCTRList.h"
#include "libpk/PKCTRRedblackTree.h"
class PKCDeferredBank;
class CSoundAtmos;
class CSoundAtmosChannel;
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

// The two lists of the atmosphere system. Their comparators are rows of their own; only the front is declared here.
class CSoundAtmosList : public PKCTRList<CSoundAtmos> {                 // table 0x012B29B0
public:
    CSoundAtmosList();
    virtual int IsEqual(const void* a, const void* b) const;
    virtual int IsLess(const void* a, const void* b) const;
    virtual int IsKeyEqual(const void* key, const void* item) const;
    virtual int IsKeyLess(const void* key, const void* item) const;
    unsigned char m_container[0x28];                                    // +0x08 a PKCTRRedblackTree
};
class CSoundAtmosBankChannelList : public PKCTRList<CSoundAtmosChannel> {   // table 0x012B28D8: every channel of the system, keyed by the bank its group belongs to
public:
    CSoundAtmosBankChannelList();
    virtual int IsEqual(const void* a, const void* b) const;
    virtual int IsLess(const void* a, const void* b) const;
    virtual int IsKeyEqual(const void* key, const void* item) const;
    virtual int IsKeyLess(const void* key, const void* item) const;
    virtual void TransferAllFrom(PKCTRList<CSoundAtmosChannel>* source);                    // slot 16: 0x00C15540
    virtual CSoundAtmosChannel* FindByKey(LHA::CBank* const& bank);                         // slot 17: 0x00C155B0
    CSoundAtmosChannel* FindBankChannel(LHA::CBank* bank) { return FindByKey(bank); }       // the bank by value: retail copies it into a new local for every call (0x00C14AD0)
    unsigned char m_container[0x28];                                    // +0x08 a PKCTRRedblackTree
};

// The atmosphere system (LHA::CAtmosSystem, table 0x012B29F8, constructor 0x00C14E40, 0xA4 bytes), as far as its atmospheres use it.
class PKCDeferredBank : public LHA::CAtmosSystem {
public:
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
class CSoundAtmosChannelList : public PKCTRList<CSoundAtmosChannel> {   // table 0x012B46B8, 0x30 bytes
public:
    CSoundAtmosChannelList(PKCTRAllocator* allocator) : PKCTRList<CSoundAtmosChannel>(&m_tree), m_tree(allocator) { }      // 0x00C2CFE0
    virtual ~CSoundAtmosChannelList() { }                               // 0x00C2D030
    virtual int IsEqual(const void* a, const void* b) const;            // slot 0: 0x00C2CE30
    virtual int IsLess(const void* a, const void* b) const;             // slot 1: 0x00C2CE50
    virtual int IsKeyEqual(const void* key, const void* item) const;    // slot 2: 0x00C2CE60
    virtual int IsKeyLess(const void* key, const void* item) const;     // slot 3: 0x00C2CF10
    virtual void TransferAllFrom(PKCTRList<CSoundAtmosChannel>* source);                    // slot 16: 0x00C2CDC0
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

class CSoundAtmosChannel : public LHA::CChannel {
public:
    CSoundAtmosChannel(CSoundAtmos* atmos, CDriverGroup* group, float gain);                // 0x00C38570
    virtual void DeleteMe();                                            // slot 0: 0x00C38410
    virtual void SetGain(float gain, float time);                       // slot 1: 0x00C38600
#ifdef FABLE_RETAIL_LHA_CCHANNEL_MIXER
    virtual LHA::CMixerConfiguration* GetMixerConfiguration();          // slot 2: 0x00C38400
#else
    virtual void* GetMixerConfiguration();                              // slot 2, as libpk/LHA_CChannel.h has it at present
#endif
    virtual ~CSoundAtmosChannel();                                      // 0x00C38470; slot 3: 0x00C38680
    CSoundAtmos* m_pAtmos;                                              // +0x04
    CDriverGroup* m_pGroup;                                             // +0x08 the drivers it plays
    CRampedParam m_gain;                                                // +0x0C
    CFlagOverride m_mixer;                                              // +0x40
};
FABLE_STATIC_ASSERT(sizeof(CFlagOverride) == 12);
FABLE_STATIC_ASSERT(sizeof(CSoundAtmosChannelList) == 0x30);
FABLE_STATIC_ASSERT(offsetof(PKCDeferredBank, m_channels) == 0x40);
FABLE_STATIC_ASSERT(offsetof(PKCDeferredBank, m_generalMixer) == 0x78);
FABLE_STATIC_ASSERT(sizeof(PKCDeferredBank) == 0xa4);
FABLE_STATIC_ASSERT(offsetof(CSoundAtmos, m_mixer) == 0x38);
FABLE_STATIC_ASSERT(sizeof(CSoundAtmos) == 0x44);
FABLE_STATIC_ASSERT(offsetof(CSoundAtmosChannel, m_mixer) == 0x40);
FABLE_STATIC_ASSERT(sizeof(CSoundAtmosChannel) == 0x4c);
#endif
