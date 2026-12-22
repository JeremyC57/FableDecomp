// CCodaFrameStreamer::CCodaFrameStreamer(channels, rate, frames, frame samples, volume) -- build the queue and the mailbox of free frames and the ring of frames in flight, make the frames and post them as free, then create the CODA source with the frame-done callback and start it.
// Leaf: ??0CCodaFrameStreamer@@QAE@KJKKM@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C49820, 581 bytes, thiscall `ret 14h`, /EHsc.
// Class: CCodaFrameStreamer of libpk/CCodaFrameStreamer.h, table 0x012B8138; its trace strings name .\CCodaFrameStreamer.cpp. Member names are descriptive.
// Callees: PKCStaticQueue 0x00C49E00, PKCMailbox 0x00C49B30 and Send 0x00C49B90, CLockedRingBuffer 0x00C49C90, CCodaFrame 0x00C491E0, OnFrameDone 0x00C497E0,
//   the CODA calls 0x00C35EC0 / 0x00C35AF0 / 0x00C359E0 / 0x00C35DD0 (extern "C": the lock carries no EH state).
#define FABLE_RETAIL_CCODAFRAMESTREAMER_PASS23
#define FABLE_RETAIL_CCODAFRAMESTREAMER_ONFRAMEDONE
#define FABLE_RETAIL_CCODAFRAMESTREAMER_CONSTRUCTOR
#include "libpk/CCodaFrameStreamer.h"
#include "libpk/PKCProtectionInstance.h"
#define FABLE_RETAIL_CSTRING_BUILDERS
#define FABLE_RETAIL_CSTRING_ALLOCCOPY
#define FABLE_RETAIL_CSTRING_DEFAULT_CTOR
#include "engine/CString.h"

void* __cdecl operator new(unsigned int size);     // 0x00BFEA1A
void __cdecl operator delete(void* block);         // 0x00BFE9BC
extern PKCCriticalSection g_soundLock;             // 0x0143BAFC
typedef void (__stdcall* FrameDoneCallback)(void* handle, void* buffer, CCodaFrameStreamer* streamer);
extern "C" void* __stdcall CreateSource_00c35ec0(unsigned long flags);         // 0x00C35EC0
extern "C" void __stdcall CODA_SetSourceVolume(void* source, float volume);   // 0x00C35AF0
extern "C" int __stdcall AudioObject_Play(void* source, unsigned long frames, FrameDoneCallback callback, CCodaFrameStreamer* context);   // 0x00C359E0
extern "C" long __stdcall CODA_SourcePlay(void* source, long looping);         // 0x00C35DD0

CCodaFrameStreamer::CCodaFrameStreamer(unsigned long channels, long rate, unsigned long frames, unsigned long samples, float volume)
    : m_pSource(0),
      m_freeQueue(frames),
      m_freeFrames(&m_freeQueue, frames),
      m_frames(frames),
      m_rate(rate),
      m_channels(channels),
      m_inFlight(frames),
      m_framesOut(0)
{
    if (m_frames == 0) {
        {
            CString line;
            line << ".\\CCodaFrameStreamer.cpp" << "(" << 105L << ") : " << "Expecting at least one frame.. sniff sniff" << "\n";
            if (g_pfnAssertHook)
                g_pfnAssertHook(line.m_pchData);
        }
        CDebugBreak();
    }
    for (unsigned long i = 0; i < m_frames; ++i) {
        CCodaFrame* frame = new CCodaFrame(m_channels, samples);
        if (!frame) {
            {
                CString line;
                line << ".\\CCodaFrameStreamer.cpp" << "(" << 111L << ") : " << "Null frame" << "\n";
                if (g_pfnAssertHook)
                    g_pfnAssertHook(line.m_pchData);
            }
            CDebugBreak();
        }
        m_freeFrames.Send(&frame);
    }
    PKCProtectionInstance lock(&g_soundLock);
    m_pSource = CreateSource_00c35ec0(0x10003);
    CODA_SetSourceVolume(m_pSource, volume);
    AudioObject_Play(m_pSource, m_frames, OnFrameDone, this);
    CODA_SourcePlay(m_pSource, 1);
}
