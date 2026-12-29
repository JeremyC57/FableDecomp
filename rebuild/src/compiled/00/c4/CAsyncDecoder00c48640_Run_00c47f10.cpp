// CASyncDecoder::Run() -- the asynchronous decoder thread's request loop: take each 0x40-byte request from the +0x18 mailbox and serve it by type -- (2) close: delete the decoded stream and acknowledge; (3) seek: seek the stream, answer {ok, position, user data} (not ok without a stream or on a negative position); (4) read: read the frame's samples into it through a 16-bit sample cursor, store the count read (0 on error) and answer {frame, position, user data}; (1) open: create the decompressed stream from the request's opener, name and segment, answer {ok, channels, rate, length in frames} (deleting the stream when any is invalid); (5) exit: note the reply queue -- until an exit arrives, then acknowledge it
// Leaf: ?Run@CASyncDecoder@@UAEXXZ
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C47F10, 784 bytes, thiscall, plain `ret`, ebp frame with `and esp,-8`, EH frame
//   (state 0 = the request, 1 = the sample cursor, 2 = the open request copy, 3 = the `new` temporary); 5-entry jump table
//   0x00C4820C over type - 1.
// Identity: libpk .\CASyncDecoder.cpp: slot 0 of the class table 0x012B8034 (the landed ctor 0x00C48640 names the class
//   CASyncDecoder); its requests are the 0x40-byte records the landed client methods 0x00C48300 / 0x00C483A0 /
//   0x00C48430 / 0x00C484B0 / 0x00C48560 build (types 3 / 4 / 5 / 1 / 2) and post through 0x00C47F00 to this +0x18 mailbox.
//   The manifest label "CTCHeroStats_ProcessStateTransition" is propagated and wrong. Descriptive names (no PDB / RTTI).
// Callees: CDecoderRequestMailbox::Take 0x00C48860 (by-value result; landed with a one-word result type); the views of the request
//   0x00C47EB0 (+4) / 0x00C47EC0 (+0x20) / 0x00C47ED0 (+0x24) / 0x00C47EE0 (+0x34) / 0x00C47EF0 (+0x3C); the reply queues' posts 0x00C48A00 / 0x00C48AA0 / 0x00C48B40 /
//   0x00C48BE0 / 0x00C48C80 (landed spellings); CPKDecompressedStream ctor 0x00C62920, dtor 0x00C62750, Seek 0x00C626A0,
//   Read 0x00C62790 and the accessors 0x00C62780 (position, -1 without a decoder), 0x00C628C0 (user data), 0x00C628A0 /
//   0x00C628D0 / 0x00C628F0 (decoder slots 1 / 4 / 5); C16BitSamplePtr 0x00C62A50 / ~ 0x00C62A20; CCodaFrame::GetData
//   0x00C491D0; the name's copy constructor 0x00C16900, operator unsigned short* 0x00C168A0 and destructor 0x00C167C0; new 0x00BFEA1A / delete
//   0x00BFE9BC.
// Shape: cases in retail block order (2, 3, 4, 1, 5: VC7.1 lays the jump-table blocks out in source order); the close and
//   exit acknowledgements are 4-byte records, the exit one in its own block after the loop (its slot is shared with the
//   `new` temporary); the seek reply is posted from one statement reached by a `goto` from the success branch (VC7.1
//   duplicates it into both paths with one register choice); the open request is copied out of the request.
// agentNF57 (q10485): the stream's constructor is spelled as its self row now is,
//   ??0CPKDecompressedStream@@QAE@PAVPKCFileManager@@PBGABUPKCBufferedReaderParams@@@Z: the opener is libpk/PKCFileManager.h's
//   PKCFileManager (its slot 0 Open(const unsigned short*) receives the request's name), the segment libpk's PKCBufferedReaderParams
//   (libpk/IAudioStream.h, the CreateDecoderStream argument the ctor forwards). So the request's name is a wide string (0x00C168A0). Was IStreamOpener_00c62920 / const char* / SStreamSegment.
#include "libpk/CASyncDecoder.h"               // the request record, its arguments and the class; its SBufferedReaderSegment is the record of PKCBufferedReaderParams
#include "libpk/CPKDecompressedStream.h"       // and libpk/IAudioStream.h
#define FABLE_RETAIL_BANK_LOAD_WRAPPER_PASS23
#include "libpk/PKCFileManager.h"

void* __cdecl operator new(unsigned int size);              // 0x00BFEA1A
void __cdecl operator delete(void* block);                  // 0x00BFE9BC

class CCodaFrame { public:                                  // libpk/CCodaFrameStreamer.h has it, but does not compile beside libpk/IAudioStream.h: each wants another form of PKCMailbox
    unsigned long m_channels, m_capacity, m_samples;        // +0x00
    short* GetData();                                       // 0x00C491D0
};
struct CDecoderCloseReplyMailbox { long ProcessMessage(void* message); };   // 0x00C48A00
struct CDecoderSeekReplyMailbox { long ProcessMessage(void* message); };   // 0x00C48AA0
struct CDecoderReadReplyMailbox { long ProcessMessage(void* message); };   // 0x00C48B40
struct CDecoderOpenReplyMailbox { long ProcessMessage(void* message); };   // 0x00C48BE0
struct CDecoderExitReplyMailbox { long ProcessMessage(void* message); };                          // 0x00C48C80

struct SCloseReply { long m_result; };
struct SSeekReply { bool m_ok; long m_position; long m_userData; };
struct SReadReply { CCodaFrame* m_frame; long m_position; long m_userData; };
struct SOpenReply { bool m_ok; long m_channels; long m_rate; long m_length; };
struct SExitReply { long m_result; };

void CASyncDecoder::Run()
{
    CDecoderExitReplyMailbox* exitReply = 0;
    CPKDecompressedStream* stream = 0;
    do {
        SDecoderMessage request = m_requests.Take();
        switch (request.m_type) {
        case 2: {
            CDecoderCloseReplyMailbox*& reply = request.CloseReply();
            delete stream;
            stream = 0;
            SCloseReply ack;
            reply->ProcessMessage(&ack);
            break;
        }
        case 3: {
            SSeekArgs& args = request.SeekArgs();
            SSeekReply reply;
            if (stream) {
                stream->Seek(args.m_mode, args.m_amount, args.m_userData);
                long position = stream->GetPosition();
                if (position >= 0) {
                    reply.m_ok = true;
                    reply.m_position = position;
                    reply.m_userData = stream->GetUserData();
                    goto send;
                }
            }
            reply.m_ok = false;
        send:
            args.m_reply->ProcessMessage(&reply);
            break;
        }
        case 4: {
            SReadArgs& args = request.ReadArgs();
            long position = stream->GetPosition();
            long read = -1;
            if (position >= 0) {
                C16BitSamplePtr dst(args.m_frame->GetData(), args.m_frame->m_channels);
                read = stream->Read(&dst, args.m_frame->m_capacity);
                if (read >= 0)
                    position = stream->GetPosition();
            }
            args.m_frame->m_samples = read < 0 ? 0 : read;
            SReadReply reply;
            reply.m_position = position < 0 ? 0 : position;
            reply.m_frame = args.m_frame;
            reply.m_userData = stream->GetUserData();
            args.m_reply->ProcessMessage(&reply);
            break;
        }
        case 1: {
            SOpenArgs args = request.OpenArgs();
            stream = new CPKDecompressedStream(args.m_opener, args.m_name, reinterpret_cast<const PKCBufferedReaderParams&>(args.m_segment));
            long channels = stream->GetChannels();
            long rate = stream->GetRate();
            long length = stream->GetLength();
            SOpenReply reply;
            if (channels >= 1 && rate >= 1 && length >= 0) {
                reply.m_ok = true;
                reply.m_channels = channels;
                reply.m_rate = rate;
                reply.m_length = length;
            } else {
                reply.m_ok = false;
                delete stream;
                stream = 0;
            }
            args.m_reply->ProcessMessage(&reply);
            break;
        }
        case 5:
            exitReply = request.ExitReply();
            break;
        }
    } while (!exitReply);
    {
        SExitReply ack;
        exitReply->ProcessMessage(&ack);
    }
}