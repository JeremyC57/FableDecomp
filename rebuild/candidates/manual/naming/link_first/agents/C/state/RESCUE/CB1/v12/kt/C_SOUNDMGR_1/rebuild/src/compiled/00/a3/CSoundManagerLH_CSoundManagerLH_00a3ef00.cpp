// CSoundManagerLH::CSoundManagerLH(const CSoundManagerInit& init, bool exclusive) -- the sound manager over the Lionhead audio library: install the game's allocators,
//   open the library with a file manager of the game, switch the music system on, build the 2-D emitter and the receiver
// Leaf: ??0CSoundManagerLH@@QAE@ABUCSoundManagerInit@@_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A3EF00, 561 bytes, thiscall `ret 8`, returns this; no frame.
// Identity: the class table stored at +0 is 0x0129D2C4 (RTTI .?AVCSoundManagerLH@@); the base constructor 0x00991910 gets this row's parameters; the only
//   caller is CSystemManager::Initialise 0x009A6610. The class is in no PDB of the game; the library's names are the type records of FableWin.pdb and Ego_r.pdb.
// Callees: CASoundManager 0x00991910, operator new 0x00BFEA1A, the three allocator setters 0x00C08CF0 0x00C08D00 0x00C08D10, the factory CreateSoundSystem_00c096e0,
//   LHA::CInitialiseMusicOptions 0x00C08800 and SetGainSendFader 0x00C087C0, CSoundEmitterLH 0x00AAC530, CSoundReceiverLH 0x00AAD020; by table: CSystem slots 11, 6,
//   4 and 5, CEngine slots 6 and 9, CMusicSystem slot 0.
// Shape: members in declaration order; the setup members are assigned in the order of the stores; the loop index is unsigned (retail `jb`); the helper that finds the
//   lowest bit is inline (its 128 steps are unrolled into the loop).
// Naming (kit C_SOUNDMGR_1, 2026-12-25): the classes come from the shared headers with their whole class tables.
#define FABLE_RETAIL_CSOUNDMANAGERLH_CLASS
#define FABLE_RETAIL_CVECTORMAP_CTOR
#define FABLE_RETAIL_CSOUNDEMITTERLH_CLASS
#define FABLE_RETAIL_LHA_CINITIALISEMUSICOPTIONS_CTOR
#define FABLE_RETAIL_LHA_CENGINE_INTERFACE
#include "engine/CSoundManagerLH.h"
#include "engine/CSoundEmitterLH.h"
#include "engine/CSoundReceiverLH.h"
#include "engine/CLHFileManager.h"
#include "engine/CBBBSoundAllocator.h"
#include "engine/LHA_CEngine.h"
#include "engine/LHA_CMusicSystem.h"
void* __cdecl operator new(unsigned int size);                                    // 0x00BFEA1A
void __stdcall SetSoundAllocator_00c08cf0(LHA::CAllocator* allocator);            // 0x00C08CF0 (global 0x0139C960, default 0x0143BB34)
void __stdcall SetSoundTempAllocator_00c08d00(LHA::CAllocator* allocator);        // 0x00C08D00 (global 0x0139C968)
void __stdcall SetSoundPhysicalAllocator_00c08d10(LHA::CAllocator* allocator);    // 0x00C08D10 (global 0x0139C964)
struct CSoundSystemSetup {                      // the record 0x00C096E0 builds the library's system from: LHA::CInitialiseOptions of both PDBs (48 bytes, its member names)
    unsigned int PhysicalPlayers, VirtualPlayers, HeapSize;    // +0x00
    int InternalProcess;                                       // +0x0C
    float GameTurnFreq;                                        // +0x10
    LHA::CFileManager* FileManager;                            // +0x14
    float RolloffCurve, DefaultMinDist, DefaultMaxDist;        // +0x18
    void* DSWindow;                                            // +0x24
    void* DebugInterface;                                      // +0x28
    const char* XBoxDSPPath;                                   // +0x2C
    CSoundSystemSetup() : FileManager(0), RolloffCurve(0.0f), DefaultMinDist(1.0f), DefaultMaxDist(30.0f), DSWindow(0), DebugInterface(0), XBoxDSPPath(0) { }
};
struct CSoundSystem : LHA::CSystem { };         // the library's implementation of the interface
CSoundSystem* __stdcall CreateSoundSystem_00c096e0(CSoundSystemSetup* setup);     // 0x00C096E0
inline long LowestSetBit(unsigned long mask)
{
    for (unsigned long i = 0; i < 128; ++i)
        if (mask & (1 << i))
            return i;
    return -1;
}

CSoundManagerLH::CSoundManagerLH(const CSoundManagerInit& init, bool exclusive)
    : CASoundManager(init, exclusive), NextSampleID(0), HeadPosition(0.0f, 0.5f, 0.0f)
{
    CBBBSoundAllocator* allocator = new CBBBSoundAllocator;
    CBBBSoundPhysicalAllocator* physical = new CBBBSoundPhysicalAllocator;
    SetSoundAllocator_00c08cf0(allocator);
    SetSoundTempAllocator_00c08d00(allocator);
    SetSoundPhysicalAllocator_00c08d10(physical);

    CSoundSystemSetup setup;
    setup.PhysicalPlayers = 64;
    setup.VirtualPlayers = 512;
    setup.GameTurnFreq = 15.0f;
    setup.InternalProcess = 1;
    setup.HeapSize = 0xA00000;
    setup.FileManager = new CLHFileManager;
    SoundSystem = CreateSoundSystem_00c096e0(&setup);
    if (SoundSystem) {
        SoundSystem->SetBankParsingBufferSize(0x8000);
        SoundSystem->GetEngine()->SetInterruptBehaviourIncorporatesPriority(true);

        LHA::CInitialiseMusicOptions music;
        music.OutputPCMBufferCount = 4;
        music.OutputPCMPreloadBufferCount = 4;
        music.DiskBackBufferCount = 0;
        music.DiskFrontBufferCount = 2;
        music.DiskByteGranularity = 0x6000;
        music.OutputPCMBufferSampleSize = 0x800;
        unsigned long mask = init.ChannelMask;
        while (mask != 0) {
            long bit = LowestSetBit(mask);
            music.SetGainSendFader(bit, true);
            mask ^= 1 << bit;
        }
        SoundSystem->EnableMusicSystem(music);
    }
    Emitter2D = new CSoundEmitterLH(this);
    Receiver = new CSoundReceiverLH(this);
    if (SoundSystem)
        SoundSystem->GetEngine()->SetOutputConfig(LHA::CEngine::E_OUTPUT_CONFIG_SPEAKERS);
    if (SoundSystem)
        SoundSystem->GetEngine()->SetHeadroomBits(0);
}
