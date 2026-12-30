#ifndef FABLE_LIBPK_CSOUNDSYSTEMOWNER_H
#define FABLE_LIBPK_CSOUNDSYSTEMOWNER_H
// Shared layout at the two CSoundSystem lifetime sites. All names are
// descriptive for the private library. Keep the established LHA interfaces.
#define FABLE_RETAIL_LIBPK_EVENT_SCRIPT_CTOR_PASS23
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_OWNED_PARTS
#define FABLE_RETAIL_CSOUNDEVENTSET_AGGREGATE
#define FABLE_RETAIL_CFADER_CTOR_DTOR
#define FABLE_RETAIL_CAUDIORESOURCES_DTOR
#define FABLE_RETAIL_PKCTRUNKEYEDLIST
#include "libpk/PKCTRKeyedList.h"
#include "libpk/PKCTRRedblackTree.h"
#include "libpk/PKCProtectionInstance.h"
#include "libpk/CSoundEventManager.h"
#include "libpk/CAudioParamBlock.h"
#include "libpk/PKCCustomDrivers.h"
#include "libpk/CItemList.h"

// The sound system's banks (table 0x012B1C98, 0x30 bytes): a list without a key in a tree of its own. Descriptive names (no PDB or RTTI for libpk).
class CStreamSoundBank;
class CSoundSystemList : public PKCTRUnkeyedList<CStreamSoundBank> {
public:
    CSoundSystemList(PKCTRAllocator* allocator) : PKCTRUnkeyedList<CStreamSoundBank>(&m_tree), m_tree(allocator) { }      // 0x00C0A660
    virtual ~CSoundSystemList() { }                                  // 0x00C0A160
    PKCTRRedblackTree m_tree;                                        // +0x08
};

namespace LHA { class CMixer; class CEventTriggers; }
#include "engine/LHA_CSystem.h"
struct CSoundSystem;
#ifdef FABLE_RETAIL_CSOUNDSYSTEM_TIMERUPDATE
struct CInstanceManager;
#endif
#ifdef FABLE_RETAIL_CSOUNDPLAYER_CLASS   // opt-in (kit C_PKTABLES_7): the whole class with the table 0x012B2A74
#include "libpk/CSoundPlayer.h"
#else
class CSoundPlayer {
public:
    CSoundPlayer(CSoundSystem*, const LHA::CInitialiseMusicOptions&, long);
    virtual ~CSoundPlayer();
#ifdef FABLE_RETAIL_CSOUNDSYSTEM_TIMERUPDATE
    void Update();                                                   // 0x00C15C70 (descriptive, libpk has no PDB)
    long m_4;
    CInstanceManager* Instances;                                     // +0x08
    unsigned char State[0xc];
#else
    unsigned char State[0x14];
#endif
};
#endif
#ifndef FABLE_RETAIL_CSOUNDSYSTEM_ATMOS_CLASS    // opt-in (kit C_EVENT_LISTS_1): the row takes the class of the atmosphere system from libpk/CSoundAtmos.h
struct PKCDeferredBank {
    struct MapOwner { unsigned char State[0xd0]; LHA::CGameMap* GameMap; };
    PKCDeferredBank(CSoundSystem*, const LHA::CInitialiseAtmosOptions&, int);
    unsigned char Head[8];
    MapOwner* Owner;
    unsigned char State[0x98];
};
#endif
#ifdef FABLE_RETAIL_PKCBINARYDATAWRITERSTREAM   // opt-in (kit C_PKTABLES_7, row 0x00C09110): the write stream of ExtractMetaData with its class tables 0x012B1B40 and 0x012B1AA0
#include "libpk/PKCBinaryDataWriterStream.h"
#else
struct CRequest_00c09110 {
    virtual void Invoke() = 0;
    virtual ~CRequest_00c09110() {}
};
struct CVtable_012b1b40 : CRequest_00c09110 {
    CVtable_012b1b40(void*);
    virtual void Invoke();
    LHA::CBinaryDataWriter* Writer;
};
#endif

class PKCFileManager;                                                // libpk/PKCFileManager.h
struct CSoundSystemSetup {                                           // LHA::CInitialiseOptions of FableWin.pdb and Ego_r.pdb: its members, 0x30 bytes
    unsigned int    PhysicalPlayers;                                 // +0x00
    unsigned int    VirtualPlayers;                                  // +0x04
    unsigned int    HeapSize;                                        // +0x08
    int             InternalProcess;                                 // +0x0C set: the timer updates the system, else Process does
    float           GameTurnFreq;                                    // +0x10 updates per second
    PKCFileManager* FileManager;                                     // +0x14 the file manager of the game (LHA::CFileManager), or none
    float           RolloffCurve;                                    // +0x18
    float           DefaultMinDist;                                  // +0x1C
    float           DefaultMaxDist;                                  // +0x20
    void*           DSWindow;                                        // +0x24
    void*           DebugInterface;                                  // +0x28
    const char*     XBoxDSPPath;                                     // +0x2C
};
struct CSteeringWorldEntry;
struct CSoundSystem;


#include "libpk/PKCEventTriggers.h"

struct CSoundSystem : LHA::CSystem {
    virtual void Process();
    virtual bool ExtractMetaData(const unsigned short*, LHA::CBinaryDataWriter&);
    virtual void EnableAtmosSystem(const LHA::CInitialiseAtmosOptions&);
    virtual LHA::CAtmosSystem* GetAtmosSystem();
    virtual void EnableMusicSystem(const LHA::CInitialiseMusicOptions&);
    virtual LHA::CMusicSystem* GetMusicSystem();
    virtual LHA::CEngine* GetEngine();
    virtual LHA::CMixer* GetMixer();
    virtual LHA::CEventTriggers* GetEventTriggers();
    virtual LHA::CCustomDrivers* GetCustomDrivers();
    virtual LHA::CBank* LoadBank(const unsigned short*, const LHA::CLoadBankOptions&);
    virtual void SetBankParsingBufferSize(unsigned int);
    virtual LHA::CDebugSystem* GetDebugSystem();
    virtual void DeleteMe();
    virtual ~CSoundSystem();
    CSoundSystem(CSoundSystemSetup*, CSteeringWorldEntry*);
    void StopMusic();                                                // 0x00C08A80 (descriptive, libpk has no PDB)
    void WaitForMusic();                                             // 0x00C08AE0 (descriptive, libpk has no PDB)
    void DeleteBank(CStreamSoundBank* bank);                         // 0x00C08940 (descriptive, libpk has no PDB)
    void DeleteAllBanks();                                           // 0x00C08A00 (descriptive, libpk has no PDB)
    void DeleteAtmosSystem();                                        // 0x00C088D0 (descriptive, libpk has no PDB)
    void Update();
#ifdef FABLE_RETAIL_CSOUNDSYSTEM_TIMERUPDATE
    void TimerUpdate();                                              // 0x00C092D0 (descriptive, libpk has no PDB)
#endif
#ifdef FABLE_RETAIL_CSOUNDSYSTEM_PURGE_OWNERS
    void PurgeUnreferencedOwners();                                  // 0x00C091A0 (NE3, 2026-12-22; descriptive, declaration only)
#endif
    CSoundSystemList m_banks;                                        // +0x04
    CAudioParamBlock* Params;
    CSoundEventManager* EventManager;
    CItemDispatcher m_items;                                         // +0x3C the event triggers of all banks
    PKCFileManager* Loader;
    CSoundPlayer* Player;
    LHA::CAtmosSystem* Atmos;
    PKCEventTriggers* Triggers;
    PKCCustomDrivers* CustomDrivers;
#ifdef FABLE_RETAIL_CSOUNDSYSTEM_TIMERUPDATE
    float UpdateRate;                                                // +0x70 updates per second
    long TimerDriven;                                                // +0x74 set: the timer updates the system, else Process does
    unsigned long NextUpdate;                                        // +0x78 tick count of the next update
#else
    int LimitA, LimitB, P78;
#endif
    LHA::CDebugSystem* DebugSystem;
    unsigned int Capacity;
};
FABLE_STATIC_ASSERT_AT(132, sizeof(CSoundSystem)==0x84);
FABLE_STATIC_ASSERT_AT(133, offsetof(CSoundSystem,CustomDrivers)==0x6c);
FABLE_STATIC_ASSERT_AT(134, offsetof(CSoundSystem,m_items)==0x3c);
FABLE_STATIC_ASSERT_AT(135, sizeof(CSoundEventManager)==0x890);
#endif
