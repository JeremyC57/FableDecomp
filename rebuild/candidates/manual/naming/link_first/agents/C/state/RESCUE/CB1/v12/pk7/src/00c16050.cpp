// CSoundPlayer::CSoundPlayer(CSoundSystem*, const LHA::CInitialiseMusicOptions&, long) -- keeps the sound system and the two send faders and builds the instance
//   manager for the music streams from the options and the current gain
// Leaf: ??0CSoundPlayer@@QAE@PAUCSoundSystem@@ABVCInitialiseMusicOptions@LHA@@J@Z
// Flags: /O2 /Oy /W3 /EHsc
// Naming (kit C_PKTABLES_4, 2026-12-25): the self was ??0C3DMeshObject_00c16050@@QAE@PAUCMeshOwner_00c16050@@PBUCMeshDesc_00c16050@@PAX@Z; the only caller
//   0x00C08C50 is landed with the name above.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C16050, 212 bytes. Built under /EHsc. Class table 0x012B2A74, 13 slots; the table of the base LHA::CMusicSystem
//   0x012B2A40 is a dead store that VC7.1 drops. LHA::CInitialiseMusicOptions: member names of FableWin.pdb.
#define FABLE_RETAIL_CSOUNDPLAYER_CLASS
#define FABLE_RETAIL_SOUND_SYSTEM_OWNER_PASS33
#include "libpk/CSoundSystem.h"

struct SBufferedReaderSegment { unsigned long m_0, m_4, m_8; };
class PKCFileManager;
class CInstanceManager { public:                                  // 0x340 bytes
    unsigned char m_body[0x340];
    CInstanceManager(PKCFileManager* files, const SBufferedReaderSegment& segment, unsigned long frames, unsigned long frameSamples,
                     unsigned long primeFrames, float gain);      // 0x00C2D2F0
};

CSoundPlayer::CSoundPlayer(CSoundSystem* system, const LHA::CInitialiseMusicOptions& options, long flags)
    : System(system), Instances(0), GainSendFaders(options.GainSendFaders), PitchSendFaders(options.PitchSendFaders), Gain(1.0f), Pitch(1.0f)
{
    SBufferedReaderSegment segment;                // the two disk buffer counts are swapped on the way in
    segment.m_0 = options.DiskByteGranularity;
    segment.m_4 = options.DiskBackBufferCount;
    segment.m_8 = options.DiskFrontBufferCount;
    float gain = GetGain();
    Instances = new CInstanceManager(reinterpret_cast<PKCFileManager*>(System->Loader), segment, options.OutputPCMBufferCount,
                                     options.OutputPCMBufferSampleSize, options.OutputPCMPreloadBufferCount, gain);
}
