// Leaf: ?RequestExit@CASyncDecoder@@QAEXPAUCDecoderExitReplyMailbox@@@Z
// Flags: /EHsc
// CASyncDecoder::RequestExit: message 5 for the decoder thread (CASyncDecoderWorker::Run 0x00C47F10 answers it). Built under /EHsc.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C48430, oracle length 126 bytes. Built under /EHsc.
#include "libpk/CASyncDecoder.h"

void CASyncDecoder::RequestExit(CDecoderExitReplyMailbox* reply)
{
    SDecoderMessage message(5);
    message.ExitReply() = reply;
    PostRequest(&message);
}
