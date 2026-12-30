// CSoundSystem::CSoundSystem(CSoundSystemSetup* record, CSteeringWorldEntry* entry) -- libpk audio owner: build the owner from its setup record: the two owned containers, the record's limits, the library globals (lock 0x0143BB14, the assert hook 0x0143BB2C set to the empty 0x00C089E0, the active flag 0x0143BAF8) and settings, then the agent store (record-sized or default), the parameter block (0x00C0B200), the sound-event manager (0x00C11D00) and two more helpers
// Flags: /EHsc
// Leaf: ??0CSoundSystem@@QAE@PAUCSoundSystemSetup@@PAUCSteeringWorldEntry@@@Z
// Vendor naming V2 (plan phase 1, header-first): PKCProtectionInstance / PKCCriticalSection come from the shared libpk/PKCProtectionInstance.h (was a local copy).
// Naming (naming wave 21, DECISIONS_W20_RESOLVED): CAudioOwner -> CSoundSystem, the one class name for vtable 0x012B1E24 (the libpk sound system CreateSoundSystem_00c096e0 0x00C096E0 returns and the landed CSoundManagerLH ctor 0x00A3EF00 drives; descriptive, libpk has no PDB).
// Naming (sweep1, 2026-10-25): was landed as CSteeringGroup::CSteeringGroup (manifest "CSteeringGroup::Initialize");
//   descriptive (no PDB covers this library). The object is chunk 431's audio owner (CSoundSystem), not a steering
//   group: it stores vtable 0x012B1E24, which only this constructor and ~CSoundSystem 0x00C09380 store (that destructor
//   deletes the +0x34 and +0x38 objects built here); +0x34 is new CAudioParamBlock(this) (0x00C0B200, 0x3c8 bytes,
//   vtable 0x012B1E84) and +0x38 the CSoundEventManager (0x00C11D00 stores vtable 0x012B2748, the vtable ~CSoundEventManager
//   0x00C13470 restores); 0x0143BB14 is the library lock every libpk CScopedLock takes and 0x0143BB2C the library
//   assert hook (the landed CString rows' g_pfnAssertHook, `__fastcall`). The libpk CSteeringGroup of chunk 436 is a
//   different class (vtable 0x012B40A4). The world-entry and setting names below are the
//   earlier landing's descriptive names and are unverified.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C094A0, 573 bytes, `ret 8`, EH frame (handler 0x01210C1E). Catalog name
//   "CSteeringGroup::Initialize" is the constructor (the landed CWorldManager::InitializeSteeringAfterSave 0x00C096E0 news
//   0x84 bytes and calls it).
// Callees: tree node ctor 0x00C194F0, container ctor 0x00C0A6D0, world setter 0x00C1BEB0 (__fastcall), scoped timer
//   0x00C0FFC0 / ~ 0x00C0FFE0 on 0x0143BB14, settings 0x00C1BE20 / 0x00C1BE00 (__fastcall) / 0x00C1BD80 / 0x00C1B9A0
//   (__stdcall), operator new 0x00BFEA1A, the helper ctors 0x00C1B950, 0x00C1AC40, 0x00C0B200, 0x00C11D00, 0x00C19E40,
//   0x00C165A0. Globals: callback 0x0143BB2C (set to the empty 0x00C089E0), flag 0x0143BAF8.
// The setup record is LHA::CInitialiseOptions of FableWin.pdb and Ego_r.pdb, 0x30 bytes; the class keeps the name CSoundSystemSetup, its members have
//   the names of the PDBs. The landed CSoundManagerLH ctor 0x00A3EF00 builds it and
//   CreateSoundSystem_00c096e0 0x00C096E0 passes it on (its +0x14 word is the LHA::CFileManager pointer there: a non-zero one builds the adapter 0x00C1B950, else the PKCDefaultFileManager
//   0x00C1AC40).
// Layout: library code with no RTTI or PDB type: descriptive model sized from the 0x84-byte allocation; vtables
//   0x012B1E24 (group) and 0x012B1C98 (the +4 container; its base stores the data pointer first, as the out-of-line
//   sibling container ctor 0x00C0A6D0 does).
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_TABLE
#define FABLE_RETAIL_SOUND_SYSTEM_OWNER_PASS33
#define FABLE_RETAIL_CSOUNDSYSTEM_TIMERUPDATE
#define FABLE_RETAIL_PKCDEFAULTFILEMANAGER_VIRTUALS
#define FABLE_RETAIL_PKCDEFAULTFILEMANAGER_CTOR
#include "libpk/CForwardingAudioFile.h"
#include "libpk/PKCDefaultFileManager.h"
#include "libpk/CSoundSystemOwner.h"

void __fastcall SetSteeringWorld(void* world);                 // 0x00C1BEB0
void __fastcall SetSteeringOption(int option, bool on);        // 0x00C1BE20
void __fastcall SetSteeringMode(int mode, int value, int on);  // 0x00C1BE00
void __stdcall SetRolloffCurve(float curve);               // 0x00C1BD80
void __stdcall SetDefaultRange(float minimum, float maximum);   // 0x00C1B9A0
void __fastcall NullAssertHook(const char* message);        // 0x00C089E0 (empty: `ret`)
extern PKCCriticalSection g_soundSystemLock;                                 // 0x0143BB14
extern void (__fastcall* g_pfnAssertHook)(const char* message);   // 0x0143BB2C
extern bool g_SoundSystemActive;                                 // 0x0143BAF8

CSoundSystem::CSoundSystem(CSoundSystemSetup* record, CSteeringWorldEntry* entry)
    : m_banks(0), Params(0), EventManager(0), Loader(0), Player(0), Atmos(0), Triggers(0), CustomDrivers(0),
      UpdateRate(record->GameTurnFreq), TimerDriven(record->InternalProcess), NextUpdate(0), DebugSystem(0), Capacity(0x1000)
{
    SetSteeringWorld(record->DebugInterface);
    PKCProtectionInstance timer(&g_soundSystemLock);
    g_pfnAssertHook = NullAssertHook;
    SetSteeringOption(0, true);
    SetSteeringOption(1, true);
    SetSteeringMode(2, 8, 1);
    g_SoundSystemActive = true;
    SetRolloffCurve(record->RolloffCurve);
    SetDefaultRange(record->DefaultMinDist, record->DefaultMaxDist);
    if (record->FileManager)
        Loader = new CForwardingFileManager(record->FileManager);
    else
        Loader = new PKCDefaultFileManager(1);
    Params = new CAudioParamBlock(this);
    EventManager = new CSoundEventManager(this, record->VirtualPlayers, record->PhysicalPlayers, record->HeapSize, 100.0f, 100.0f, entry);
    Triggers = new PKCEventTriggers(this);
    CustomDrivers = new PKCCustomDrivers(this);
}
