// Leaf: ?RequestRead@CASyncDecoder@@QAEXPAVCCodaFrame@@PAUCDecoderReadReplyMailbox@@@Z
// Flags: /EHsc
// CASyncDecoder::RequestRead: message 4 for the decoder thread (CASyncDecoderWorker::Run 0x00C47F10 answers it). Built under /EHsc.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C483A0, length 133 bytes. Built under /EHsc.
#include "libpk/CASyncDecoder.h"

void CASyncDecoder::RequestRead(CCodaFrame* frame, CDecoderReadReplyMailbox* reply)
{
    SDecoderMessage message(4);
    SReadArgs& args = message.ReadArgs();
    args.m_frame = frame;
    args.m_reply = reply;
    PostRequest(&message);
}
