// CInstanceManager::CInstanceManager: the two streams a sound player fades between. The parts of the reader first, then what CInstance::Update is given. Descriptive.
// Leaf: ??0CInstanceManager@@QAE@PAVPKCFileManager@@ABUSBufferedReaderSegment@@KKKM@Z
// Naming (R1, 2026-12-24): the self was ??0C3DMeshVolume_00c2d2f0@@QAE@PAXPBUC3DVector_00c2d2f0@@0000@Z.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C2D2F0, oracle length 192 bytes. Built under /EHsc.
struct SBufferedReaderSegment { unsigned long m_0, m_4, m_8; };
class PKCFileManager;
class CInstance { public:
    unsigned char m_body[0x180];
    CInstance();                                     // 0x00C39130
    ~CInstance();                                    // 0x00C38B20
    void SetScale(float scale);                      // 0x00C38850
};
struct SThemeRequest {
    unsigned char m_body[0x1C];
    SThemeRequest();                              // 0x00C2D1A0
    ~SThemeRequest();
};
class CInstanceManager { public:
    SBufferedReaderSegment m_segment;                // +0x000
    unsigned long m_frames;                          // +0x00C
    unsigned long m_frameSamples;                    // +0x010
    unsigned long m_primeFrames;                     // +0x014
    CInstance m_instances[2];                        // +0x018
    long m_318;
    PKCFileManager* m_pFiles;                        // +0x31C
    SThemeRequest m_request;                      // +0x320
    bool m_33c;
    CInstanceManager(PKCFileManager* files, const SBufferedReaderSegment& segment, unsigned long frames, unsigned long frameSamples,
                     unsigned long primeFrames, float gain);
};

CInstanceManager::CInstanceManager(PKCFileManager* files, const SBufferedReaderSegment& segment, unsigned long frames, unsigned long frameSamples,
                                   unsigned long primeFrames, float gain)
    : m_segment(segment), m_frames(frames), m_frameSamples(frameSamples), m_primeFrames(primeFrames), m_318(0), m_pFiles(files), m_request(), m_33c(false)
{
    for (long i = 0; i < 2; ++i)
        m_instances[i].SetScale(gain);
}
