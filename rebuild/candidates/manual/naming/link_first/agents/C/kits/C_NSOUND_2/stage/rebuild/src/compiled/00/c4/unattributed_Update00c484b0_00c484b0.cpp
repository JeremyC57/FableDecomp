// CASyncDecoder::RequestOpen: message 1 for the decoder thread (CASyncDecoderWorker::Run 0x00C47F10 answers it). Built under /EHsc.
// Leaf: ?RequestOpen@CASyncDecoder@@QAEXPAVPKCFileManager@@PBGABUPKCBufferedReaderParams@@PAUCDecoderOpenReplyMailbox@@@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C484B0, length 171 bytes. Built under /EHsc.
#include "libpk/CASyncDecoder.h"

void CASyncDecoder::RequestOpen(PKCFileManager* opener, const unsigned short* name, const PKCBufferedReaderParams& segment,
                                CDecoderOpenReplyMailbox* reply)
{
    SDecoderMessage message(1);
    SOpenArgs& args = message.OpenArgs();
    args.m_opener = opener;
    args.m_name = name;
    args.m_segment = segment;
    args.m_reply = reply;
    PostRequest(&message);
}
