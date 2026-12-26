#ifndef FABLE_LIBPK_CSOUNDSYSTEMOWNER_H
#define FABLE_LIBPK_CSOUNDSYSTEMOWNER_H
// Shared layout at the two CSoundSystem lifetime sites. All names are
// descriptive for the private library. Keep the established LHA interfaces.
#define FABLE_RETAIL_LIBPK_EVENT_SCRIPT_CTOR_PASS23
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_OWNED_PARTS
#define FABLE_RETAIL_CSOUNDEVENTSET_AGGREGATE
#define FABLE_RETAIL_CFADER_CTOR_DTOR
#define FABLE_RETAIL_CAUDIORESOURCES_DTOR
#include "libpk/PKCTRRedblackTree.h"
#include "libpk/PKCProtectionInstance.h"
#include "libpk/CSoundEventManager.h"
#include "libpk/CAudioParamBlock.h"
#include "libpk/PKCCustomDrivers.h"

class CUnprovenListItem_012b1c00;
typedef PKCTRList<CUnprovenListItem_012b1c00> CSoundList;
struct CVtable_012b1c98 : CSoundList {
    CVtable_012b1c98() : CSoundList(&Tree), Tree(0) {}
    virtual ~CVtable_012b1c98() {}
    virtual int IsEqual(const void*, const void*) const;
    virtual int IsLess(const void*, const void*) const;
    virtual int IsKeyEqual(const void*, const void*) const;
    virtual int IsKeyLess(const void*, const void*) const;
    virtual void TransferAllFrom(CSoundList*);
    PKCTRRedblackTree Tree;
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

class CLockPair_00c10100 {
public:
    CLockPair_00c10100();
    ~CLockPair_00c10100();
    void Lock();
    void Unlock();
    unsigned char m_body[0x20];
};
struct CProcessor_00c09110 {
    virtual void* Open(const unsigned short*);
    virtual ~CProcessor_00c09110();
};
struct CSoundSystemSetup {
    float  A0;              // +0x00
    float  A4;              // +0x04
    float  A8;              // +0x08
    int    LimitB;          // +0x0c
    int    LimitA;          // +0x10
    int    AgentCount;      // +0x14
    float  TimeStep;        // +0x18
    int    RangeMin;        // +0x1c
    int    RangeMax;        // +0x20
    void*  WorldKey;        // +0x24
    void*  World;           // +0x28
};
struct CSteeringWorldEntry;
struct CSoundSystem;


struct CSBAgents : CProcessor_00c09110 {
    CSBAgents(int count);
    unsigned char Data[4];
};
struct CSBDefaultAgents : CProcessor_00c09110 {
    CSBDefaultAgents(int n);
    unsigned char Data[0x84];
};
struct CVtable_012b2f98 {
    CVtable_012b2f98(void*);
    unsigned char Data[8];
};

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
    void FrameUpdate();
    void WaitForSprite();
    void ProcessAll();
    void DeleteAtmosSystem();                                        // 0x00C088D0 (descriptive, libpk has no PDB)
    void Update();
#ifdef FABLE_RETAIL_CSOUNDSYSTEM_TIMERUPDATE
    void TimerUpdate();                                              // 0x00C092D0 (descriptive, libpk has no PDB)
#endif
#ifdef FABLE_RETAIL_CSOUNDSYSTEM_PURGE_OWNERS
    void PurgeUnreferencedOwners();                                  // 0x00C091A0 (NE3, 2026-12-22; descriptive, declaration only)
#endif
    CVtable_012b1c98 Tree;
    CAudioParamBlock* Params;
    CSoundEventManager* EventManager;
    CLockPair_00c10100 Locks;
    CProcessor_00c09110* Loader;
    CSoundPlayer* Player;
    LHA::CAtmosSystem* Atmos;
    CVtable_012b2f98* Triggers;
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
FABLE_STATIC_ASSERT_AT(134, offsetof(CSoundSystem,Locks)==0x3c);
FABLE_STATIC_ASSERT_AT(135, sizeof(CSoundEventManager)==0x890);
#endif
