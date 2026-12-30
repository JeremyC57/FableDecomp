// CSampleHeader::GetFormat(CAudioFormat* format, unsigned long length) const -- describes the sample behind this header: the length, no loop, the codec from the byte at +0x0E (0, 1 or 2; anything else fails with -1), the channels from +4 and the sample rate from +6; returns 0
// Leaf: ?GetFormat@CSampleHeader@@QBEJPAUCAudioFormat@@K@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C356F0, 123 bytes, thiscall, `ret 8`.
// Name: descriptive (libpk is in no PDB name set and has no RTTI). The only caller, CStreamLoadHandler::Process 0x00C267E0 (at 0x00C268DF), passes a
//   CAudioFormat and the size of the sample; the second argument goes into the first word of the format, its length (0x00C356F4, 0x00C356F8).
// Shape: the three codecs map one-to-one through a switch (`sub edx,0 ; je ; dec ; je ; dec ; je`); VC7.1 repeats the shared tail in each case.
#include "libpk/CAudioFormat.h"

class CSampleHeader { public:                   // the 0x24-byte header at the front of a pooled sample block
    unsigned char  _pad00[4];
    unsigned short m_channels;                  // +0x04
    unsigned short m_sampleRate;                // +0x06
    unsigned char  _pad08[6];
    unsigned char  m_codec;                     // +0x0E
    unsigned char  _pad0f[0x24 - 0x0F];
    long GetFormat(CAudioFormat* format, unsigned long length) const;
};

long CSampleHeader::GetFormat(CAudioFormat* format, unsigned long length) const
{
    format->m_length = length;
    format->m_loopStart = 0;
    format->m_loopEnd = 0;
    switch (m_codec) {
    case 0: format->m_codec = 0; break;
    case 1: format->m_codec = 1; break;
    case 2: format->m_codec = 2; break;
    default: return -1;
    }
    format->m_channels = m_channels;
    format->m_sampleRate = m_sampleRate;
    return 0;
}
