// CASyncDecoder::RequestSeek: message 3 for the decoder thread (CASyncDecoderWorker::Run 0x00C47F10 answers it). Built under /EHsc.
// Leaf: ?RequestSeek@CASyncDecoder@@QAEXJMJPAUCDecoderSeekReplyMailbox@@@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C48300, oracle length 147 bytes. Built under /EHsc.
#include "libpk/CASyncDecoder.h"

void CASyncDecoder::RequestSeek(long mode, float amount, long userData, CDecoderSeekReplyMailbox* reply)
{
    SDecoderMessage message(3);
    SSeekArgs& args = message.SeekArgs();
    args.m_mode = mode;
    args.m_amount = amount;
    args.m_userData = userData;
    args.m_reply = reply;
    PostRequest(&message);
}
