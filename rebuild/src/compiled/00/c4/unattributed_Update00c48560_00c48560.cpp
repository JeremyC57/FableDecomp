// Leaf: ?RequestClose@CASyncDecoder@@QAEXPAUCDecoderCloseReplyMailbox@@@Z
// Flags: /EHsc
// CASyncDecoder::RequestClose: message 2 for the decoder thread (CASyncDecoderWorker::Run 0x00C47F10 answers it). Built under /EHsc.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C48560, oracle length 126 bytes. Built under /EHsc.
#include "libpk/CASyncDecoder.h"

void CASyncDecoder::RequestClose(CDecoderCloseReplyMailbox* reply)
{
    SDecoderMessage message(2);
    message.CloseReply() = reply;
    PostRequest(&message);
}
