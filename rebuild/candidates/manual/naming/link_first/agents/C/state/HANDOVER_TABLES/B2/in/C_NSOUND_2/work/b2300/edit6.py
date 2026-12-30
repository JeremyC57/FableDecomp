# edit6.py: 29 December, after 12:40: the three answers of the decoder thread stand once in libpk/CASyncDecoder.h (FABLE_RETAIL_CASYNCDECODER_REPLIES); 00c47f10 writes them, 00c38a40 and 00c38ac0 read them
s=open('SCRATCH/lanes/CD2/n2/edit3.py').read(); exec(s[:s.index('for r in (')])
SW='#define FABLE_RETAIL_CASYNCDECODER_REPLIES\n'
rep('00c47f10',('struct SSeekReply { bool m_ok; long m_position; long m_userData; };\nstruct SReadReply { class CCodaFrame* m_frame; long m_position; long m_userData; };\nstruct SOpenReply { bool m_ok; long m_channels; long m_rate; long m_length; };\n',''),
 ('#include "libpk/CASyncDecoder.h"               // the message, its arguments and the class\n',SW+'#include "libpk/CASyncDecoder.h"               // the message, its arguments, the answers and the class\n'),
 ('answer {ok, position, user data} (not ok','answer {ok, position, loop count} (not ok'),('answer {frame, position, user data}; (1)','answer {frame, position, loop count}; (1)'),('answer {ok, channels, rate, unit size}','answer {ok, channels, rate, length}'),
 ('reply.m_userData = stream->GetUserData();\n                    goto','reply.m_loopCount = stream->GetUserData();\n                    goto'),('reply.m_userData = stream->GetUserData();\n            args','reply.m_loopCount = stream->GetUserData();\n            args'))
cut('00c38a40','struct CStreamMessage_00c38a40 {','bool CInstance::Query(','')
rep('00c38a40',('#include "libpk/CInstance.h"\n',SW+'#include "libpk/CInstance.h"\n'),
 ('    CStreamMessage_00c38a40 stream;\n    m_94.m_entry.Receive(&stream);\n    CFormatMessage_00c38a40 format;\n    m_2c.m_entry.Receive(&format);\n    *pReceived = stream.m_received;\n    if (!stream.m_received || !format.m_valid)\n',
  '    SOpenReply open;\n    m_94.m_entry.Receive(&open);\n    SSeekReply seek;\n    m_2c.m_entry.Receive(&seek);\n    *pReceived = open.m_ok;\n    if (!open.m_ok || !seek.m_ok)\n'),
 ('read one message from each of the two PKCMailbox members (+0xac: received flag, format, length; +0x40: valid flag, position, loop count); report the first\'s flag through pReceived; when both carried data,','take the answer to the open request (+0xac: ok flag, channels, rate, length) and the answer to the seek request (+0x40: ok flag, position, loop count); report the first\'s flag through pReceived; when both are ok,'),
 ('format.m_position','seek.m_position'),('format.m_loopCount','seek.m_loopCount'),('stream.m_length','open.m_length'),
 ('    if (pFormat)\n        *pFormat = stream.m_format;\n','    if (pFormat) {\n        pFormat->m_channels = open.m_channels;\n        pFormat->m_rate = open.m_rate;\n    }\n'))
cut('00c38ac0','struct SMailMessage {','CCodaFrame* CInstance::Current(','')
rep('00c38ac0',('#include "libpk/CInstance.h"\n',SW+'#include "libpk/CInstance.h"\n'),('// Callees: CInstanceFrameMailbox::DispatchMessage(void*)','// Callees: CInstanceFrameMailbox::Receive(void*)'),('-- dispatch the next 12-byte message of the mailbox queue at +0x74 into a frame record, keep','-- take the next answer to a read request (SReadReply, 12 bytes) out of the mailbox at +0x74, keep'),('    SMailMessage message;\n    m_60.m_entry.Receive(&message);\n','    SReadReply reply;\n    m_60.m_entry.Receive(&reply);\n'),('message.m_position','reply.m_position'),('message.m_loopCount','reply.m_loopCount'),('message.m_pFrame','reply.m_frame'))
print('ok 6')
