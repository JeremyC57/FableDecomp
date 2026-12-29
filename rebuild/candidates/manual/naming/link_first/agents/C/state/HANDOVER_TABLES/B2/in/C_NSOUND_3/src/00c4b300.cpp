// PKCBufferedReader::PKCBufferedReader(void* source, const PKCBufferedReaderParams& params) -- set up libpk's buffered reader: block size and buffer counts from the parameters, the request queue and mailbox, the buffer-state bytes (all free) and the block memory, then the file size from the source
// Name: the member at +0x48 is PKCMailbox as libpk/PKCMailbox.h declares it; the clean-up code calls its destructor 0x00C4BAB0.
// Leaf: ??0PKCBufferedReader@@QAE@PAXABUPKCBufferedReaderParams@@@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C4B300, length 830 bytes, thiscall, `ret 8`, EH-framed (byte states 0..5).
// Identity: libpk PKCBufferedReader (stores vtable 0x012B8458; its four error traces name `.\PKCBufferedReader.cpp` lines
//   34 / 35 / 38 / 44); callers COggVorbisStream::COggVorbisStream 0x00C88780 (m_reader at +4) and 0x00C3AAC0 (base).
// Callees: PKCStaticQueue<unsigned long>(long) 0x00C4BE80 (+0x34), PKCMailbox(void* queue, long)
//   0x00C4BC20 (+0x48; byte twin of PKCMailbox<SFileReply> 0x00C1D9D0 apart from the EH handler), scalar operator new 0x00BFEA1A (this
//   TU declares no operator new[]), CString operator<< 0x00C0DEC0 / (long) 0x00C0DF00 / (unsigned long) 0x00C0DF10,
//   ~CString 0x00C0BA40, CDebugBreak 0x00C16750, the source's slot 0 (size query into +0x20).
// Layout: libpk/PKCBufferedReader.h; +0x04 is the per-buffer state bytes (filled with 0xFF here) and +0x1C
//   the block memory (blockSize * bufferCount). PKCBufferedReaderParams {Granularity, ExtraBuffers, BaseBuffers}: descriptive names from
//   the copies (+8, +0x10, +0x0C) and the "Granularity cannot be 0" / "Num buffers" checks.
// Shape: member-order initialisers; each trace is a nested-block CString then CDebugBreak, both homed in the dead slot of `params`.
#define FABLE_RETAIL_CSEGMENTFILE_PASS23
#define FABLE_RETAIL_PKCBUFFEREDREADER_POLL_PASS23
#define FABLE_RETAIL_PKCBUFFEREDREADER_MEMBERS
#include "libpk/PKCBufferedReader.h"
#define FABLE_RETAIL_CSTRING_BUILDERS
#define FABLE_RETAIL_CSTRING_ALLOCCOPY
#define FABLE_RETAIL_CSTRING_DEFAULT_CTOR
#include "engine/CString.h"
void* __cdecl operator new(unsigned int size);  // 0x00BFEA1A

PKCBufferedReader::PKCBufferedReader(void* source, const PKCBufferedReaderParams& params)
    : m_pBufferStates(0)
    , m_blockSize(params.Granularity)
    , m_lookAhead(params.BaseBuffers)
    , m_lookBehind(params.ExtraBuffers)
    , m_bufferCount(params.ExtraBuffers + params.BaseBuffers)
    , m_pSource((PKCReadSource*)source)
    , m_pBufferMemory(0)
    , m_size(0)
    , m_firstBlock(0)
    , m_firstBuffer(0)
    , m_blockCount(0)
    , m_position(0)
    , m_requests(m_bufferCount)
    , m_mailbox(&m_requests, m_bufferCount)
    , m_outstanding(0)
    , m_completedReadOffset(0)
{
    if (m_bufferCount == 0 || m_bufferCount >= 255) {
        {
            CString line;
            line << ".\\PKCBufferedReader.cpp" << "(" << 34L << ") : " << "Error: Num buffers must be less than " << 255UL
                 << " and non zero (" << m_bufferCount << ")" << "\n";
            if (g_pfnAssertHook)
                g_pfnAssertHook(line.m_pchData);
        }
        CDebugBreak();
    }
    if (m_blockSize == 0) {
        {
            CString line;
            line << ".\\PKCBufferedReader.cpp" << "(" << 35L << ") : " << "Error: Granularity cannot be 0" << "\n";
            if (g_pfnAssertHook)
                g_pfnAssertHook(line.m_pchData);
        }
        CDebugBreak();
    }
    m_pBufferStates = new unsigned char[m_bufferCount];
    if (m_pBufferStates == 0) {
        {
            CString line;
            line << ".\\PKCBufferedReader.cpp" << "(" << 38L << ") : " << "Error: EMEM" << "\n";
            if (g_pfnAssertHook)
                g_pfnAssertHook(line.m_pchData);
        }
        CDebugBreak();
    }
    for (unsigned long i = 0; i < m_bufferCount; ++i)
        m_pBufferStates[i] = 0xff;
    m_pBufferMemory = new unsigned char[m_blockSize * m_bufferCount];
    if (m_pBufferMemory == 0) {
        {
            CString line;
            line << ".\\PKCBufferedReader.cpp" << "(" << 44L << ") : " << "Error: EMEM" << "\n";
            if (g_pfnAssertHook)
                g_pfnAssertHook(line.m_pchData);
        }
        CDebugBreak();
    }
    if (!m_pSource->GetSize(&m_size))
        m_size = 0;
}
