// LHA::CInitialiseMusicOptions::CInitialiseMusicOptions() -- the options of the library's music system: no send fader, 4 buffers of 0x1000 samples, 2 preload buffers,
//   2 KB disk granularity, 3 front buffers and 1 back buffer
// Leaf: ??0CInitialiseMusicOptions@LHA@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C08800, 44 bytes (thiscall, returns `this`).
// Naming (kit C_SOUNDMGR_1, 2026-12-25): the self was ??0CSoundSystemConfig@@QAE@XZ. FableWin.pdb and Ego_r.pdb hold the class record (28 bytes, eight members, this
//   constructor and the two SetXxxSendFader functions); the only caller 0x00A3EF00 hands the object to slot 4 of LHA::CSystem, EnableMusicSystem(const CInitialiseMusicOptions&).
#define FABLE_RETAIL_LHA_CINITIALISEMUSICOPTIONS_CTOR
#include "engine/LHA_CSystem.h"
LHA::CInitialiseMusicOptions::CInitialiseMusicOptions()
{
    GainSendFaders = 0; PitchSendFaders = 0; OutputPCMBufferCount = 4; OutputPCMBufferSampleSize = 0x1000; OutputPCMPreloadBufferCount = 2;
    DiskByteGranularity = 0x800; DiskFrontBufferCount = 3; DiskBackBufferCount = 1;
}
