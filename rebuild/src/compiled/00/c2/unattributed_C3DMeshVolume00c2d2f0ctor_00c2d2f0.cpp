// CInstanceManager::CInstanceManager(files, segment, frames, samples, prime, scale) -- the two streams a sound player fades between. The parts of the reader first, then what CInstance::Update is given. Descriptive.
// Leaf: ??0CInstanceManager@@QAE@PAVPKCFileManager@@ABUPKCBufferedReaderParams@@KKKM@Z
// Flags: /O2 /Oy /W3 /EHsc
// Naming (kit C_PKTABLES_7, 2026-12-25): the self was ??0C3DMeshVolume_00c2d2f0@@QAE@PAXPBUC3DVector_00c2d2f0@@0000@Z.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C2D2F0, oracle length 192 bytes. Built under /EHsc.
#include "libpk/CInstanceManager.h"

CInstanceManager::CInstanceManager(PKCFileManager* files, const PKCBufferedReaderParams& segment, unsigned long frames, unsigned long frameSamples,
                                   unsigned long primeFrames, float gain)
    : m_segment(segment), m_frames(frames), m_frameSamples(frameSamples), m_primeFrames(primeFrames), m_current(0), m_pFiles(files), m_pending(), m_bPending(false)
{
    for (long i = 0; i < 2; ++i)
        m_instances[i].SetScale(gain);
}
