// CInstance::Update(unsigned long frames, unsigned long samples, unsigned long prime) -- run the instance's stream state machine until it waits: (1) once the start and format ports both hold a message, take the start request (stop requested instead: detach the done port and go to 4; refused: back to 0), create the 0x74-byte CODA frame streamer for the format and the caller's frame / sample counts at the instance scale (assert "EMEM", line 202), assert that `prime` does not exceed the frame count (line 203), prime that many silenced frames, go to 2; (2) attach the ready streamer to the registry with the frame port, go to 3; (3) take the returned frame, keep streaming (2) while it is flagged and the ramp is not settled at zero, else detach and go to 4, advance the ramp by the streamer position and hand the frame back; (4) once the done port holds a message and the streamer is idle, stop, delete the streamer and reset to 0 with the three ids cleared; (5) once the final port holds a message, finish (6)
// Leaf: ?Update@CInstance@@QAEXKKK@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C38D60, 972 bytes (padded to 976), thiscall `ret 0Ch`, EH frame (state 0 around the
//   streamer's constructor, 1 / 2 around the two assert strings), 7-entry jump table 0x00C39110 (0 and 6 share the exit).
// Identity: libpk .\CInstance.cpp (assert file string 0x012B542C, lines 0xCA / 0xCB). The only caller 0x00C2D490 binds
//   ?Update@CInstance@@QAEXJJJ@Z; the counts are unsigned (`prime > frames` is `cmp ; jbe`, the prime loop counts down with
//   `dec ; jne`, frames / samples go to the ctor's unsigned slots: NAME_FIXES). The class and its channels are the shared
//   ones of libpk/CInstance.h, as in the destructor 0x00C38B20. The manifest label "CTCActivationReceptorBase_HandleStateTransition"
//   is propagated and wrong.
// Callees: the message counts of the five mailboxes, 0x00C393F0 (final, +0xC), 0x00C395B0 (format, +0x40), 0x00C39770 (frame, +0x74), 0x00C39930
//   (start, +0xAC: under a scoped lock the mailbox's queue slot 2), 0x00C39AF0 (stop, +0xD8); CInstance::Query 0x00C38A40
//   (start flag, stop flag out, optional 8-byte format out), CheckFrameStreamer 0x00C388A0, Current 0x00C38AC0, Stop 0x00C38AF0,
//   Final 0x00C38B10; the decoder's RequestRead 0x00C483A0 and RequestClose 0x00C48560; the gain ramp's IsSettledAtZero 0x00C3A8F0 (tested
//   as a bool: `test al,al`) and ApplyGainToFrame 0x00C3A7D0; operator new 0x00BFEA1A / delete 0x00BFE9BC; CCodaFrameStreamer ctor 0x00C49820
//   (the landed definer's spelling); CCodaFrame::Silence 0x00C49180; streamer slots 0 (take a frame back), 2, 3 (free frame),
//   4 (sample rate), 6 (deleting dtor); the assert stream CString 0x00C0DEC0 / 0x00C0DF00 / 0x00C0BA40, CDebugBreak 0x00C16750,
//   _afxPchNil, g_pfnAssertHook.
// Shape: a `done`-flag loop around the switch (VC7.1 then jumps back to the state load instead of rotating the dispatch to the
//   loop bottom), with explicit `done = true` cases 0 and 6 beside the default (so the table spans 0..6 with no `dec eax`);
//   the refusals return from inside the cases (their own epilogues); the assert blocks are the landed CheckFrameStreamer form.
void* __cdecl operator new(unsigned int size);              // 0x00BFEA1A
void __cdecl operator delete(void* block);                  // 0x00BFE9BC
#define FABLE_RETAIL_CSTRING_BUILDERS
#define FABLE_RETAIL_CSTRING_ALLOCCOPY
#define FABLE_RETAIL_CSTRING_DEFAULT_CTOR
#include "engine/CString.h"
#define FABLE_RETAIL_CCODAFRAMESTREAMER_PASS23
#include "libpk/CCodaFrameStreamer.h"
#include "libpk/CInstance.h"

void CInstance::Update(unsigned long frames, unsigned long samples, unsigned long prime)
{
    bool done = false;
    while (!done) {
        switch (m_state) {
        case 0:
            done = true;
            break;
        case 1: {
            if (!m_94.m_entry.GetCount())
                return;
            if (!m_2c.m_entry.GetCount())
                return;
            bool stop;
            SStreamFormat format;
            if (!Query(&stop, &format)) {
                if (stop) {
                    m_state = 4;
                    m_registry.RequestClose(reinterpret_cast<CDecoderCloseReplyMailbox*>(&m_cc.m_entry));
                } else {
                    m_state = 0;
                }
                return;
            }
            m_pFrameStreamer = new CCodaFrameStreamer(format.m_channels, format.m_rate, frames, samples, m_scale);
            if (!m_pFrameStreamer) {
                {
                    CString line;
                    line << ".\\CInstance.cpp" << "(" << 202L << ") : " << "EMEM" << "\n";
                    if (g_pfnAssertHook)
                        g_pfnAssertHook(line.m_pchData);
                }
                CDebugBreak();
            }
            if (prime > frames) {
                {
                    CString line;
                    line << ".\\CInstance.cpp" << "(" << 203L << ") : "
                         << "Cannot prime more than the streaming buffer count - it will block!" << "\n";
                    if (g_pfnAssertHook)
                        g_pfnAssertHook(line.m_pchData);
                }
                CDebugBreak();
            }
            for (unsigned long i = 0; i < prime; ++i) {
                CCodaFrame* frame = m_pFrameStreamer->GetFrame();
                frame->Silence();
                m_pFrameStreamer->SubmitFrame(frame);
            }
            m_state = 2;
            break;
        }
        case 2: {
            long ready = CheckFrameStreamer();
            if (!ready)
                return;
            m_registry.RequestRead(reinterpret_cast<CCodaFrame*>(ready), reinterpret_cast<CDecoderReadReplyMailbox*>(&m_60.m_entry));
            m_state = 3;
            break;
        }
        case 3: {
            if (!m_60.m_entry.GetCount())
                return;
            CCodaFrame* frame = Current();
            if (frame->m_samples && !m_138.IsSettledAtZero()) {
                m_state = 2;
            } else {
                m_state = 4;
                m_registry.RequestClose(reinterpret_cast<CDecoderCloseReplyMailbox*>(&m_cc.m_entry));
            }
            m_138.ApplyGainToFrame(*frame, m_pFrameStreamer->GetSampleRate());
            m_pFrameStreamer->SubmitFrame(frame);
            break;
        }
        case 4:
            if (!m_cc.m_entry.GetCount())
                return;
            if (m_pFrameStreamer && m_pFrameStreamer->GetQueuedFrameCount())
                return;
            Stop();
            if (m_pFrameStreamer) {
                delete m_pFrameStreamer;
                m_pFrameStreamer = 0;
            }
            m_state = 0;
            m_param1 = -1;
            m_param2 = -1;
            m_position = -1;
            return;
        case 5:
            if (!m_entry.GetCount())
                return;
            Final();
            m_state = 6;
            return;
        case 6:
            done = true;
            break;
        default:
            done = true;
            break;
        }
    }
}
