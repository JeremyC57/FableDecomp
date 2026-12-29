// Behaviour test for 0x00C1E300 CDriver::SyncLoad16BitData: the failed read, plain PCM, a compressed chunk, the ADPCM decoding and its failures; the lock is held for the call. It runs the row's own code.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include "../src/compiled/00/c1/CVtable012b33f0_Read_00c1e300.cpp"
static int g_depth = 0, g_locks = 0; static int g_wrongLock = 0;
PKCCriticalSection::PKCCriticalSection() { }  PKCCriticalSection::~PKCCriticalSection() { }
PKCCriticalSection g_soundSystemLock;
PKCProtectionInstance::PKCProtectionInstance(PKCCriticalSection* section) { if (section != &g_soundSystemLock) g_wrongLock = 1; ++g_locks; ++g_depth; }
PKCProtectionInstance::~PKCProtectionInstance() { --g_depth; }
static long g_copy, g_compressed, g_header, g_prefix, g_padding;
CSample::~CSample() { }  void CSample::UnknownSlot1() { }  void CSample::UnknownSlot3() { }  long CSample::GetStreamPosition() { return 0; }
long CSample::CopyData(void* buffer) { std::memcpy(buffer, "HDRxABCDEFGHIJKL", 16); return g_copy; }
long CSample::IsCompressed() { return g_compressed; }  long CSample::GetHeaderSize() { return g_header; }
CDriver::CDriver(CSample* sample, const CSoundPlayParameters& parameters) : m_pSample(sample), Params(parameters) { }
CDriver::~CDriver() { }
CSoundPlayParameters::CSoundPlayParameters() { }
int CDriver::CalculateNumBytesToHold16BitData() { return 0; }
int CDriver::GetNumChannels() { return 0; }
int CDriver::GetSampleRate() { return 0; }
float CDriver::GetApproxDurationInSecs() { return 0; }
long CSample::GetStreamBlockPrefix() { return g_prefix; }  long CSample::GetStreamBlockPadding() { return g_padding; }
unsigned long CAudioFormat::GetPCMBufferSize() { return m_length * 4; }
void* __cdecl operator new[](unsigned int size) { return std::malloc(size); }
static long g_chunkResult, g_chunkStart, g_chunkEnd; static void* g_chunkSrc; static unsigned long g_chunkSize;
long __fastcall ReadChunkExtent_00c347b0(void* first, void* second, long* outStart, long* outEnd)
{ g_chunkSrc = first; g_chunkSize = (unsigned long)second; *outStart = g_chunkStart; *outEnd = g_chunkEnd; return g_chunkResult; }
static long g_decodeResult; static char g_decodeSeen[16]; static void* g_decodeTo; static unsigned long g_decodeDstSize, g_decodeFmtSize;
long __fastcall DecodeAdpcmToPcm(CAudioFormat* format, const void* source, void* destination, unsigned long destinationSize)
{ std::memcpy(g_decodeSeen, source, format->m_length); g_decodeFmtSize = format->m_length; g_decodeTo = destination; g_decodeDstSize = destinationSize; return g_decodeResult; }
int main()
{
    CSample s; CSoundPlayParameters parameters; std::memset(&parameters, 0, sizeof parameters); CDriver concrete(&s, parameters);
    LHA::CDriver* driver = &concrete;                 // called through the table, as the user of the interface does
    bool ok;
    char buf[64]; unsigned int off = 77, size = 78;
    g_copy = -1;
    ok = driver->SyncLoad16BitData(buf, off, size) == -1 && off == 77 && size == 78 && g_depth == 0;
    g_copy = 0; g_header = 4; g_prefix = 0; s.m_format.m_length = 12; s.m_format.m_codec = 0;
    ok = ok && driver->SyncLoad16BitData(buf, off, size) == 0 && off == 4 && size == 8;
    g_compressed = 1; g_chunkStart = 2; g_chunkEnd = 5; g_chunkResult = 0;
    ok = ok && driver->SyncLoad16BitData(buf, off, size) == 0 && off == 6 && size == 5 && g_chunkSrc == buf + 4 && g_chunkSize == 8;
    s.m_format.m_codec = 1; g_decodeResult = 1;
    ok = ok && driver->SyncLoad16BitData(buf, off, size) == 0 && off == 0 && size == 5 && std::memcmp(g_decodeSeen, "CDEFG", 5) == 0
        && g_decodeTo == buf && g_decodeDstSize == 20 && g_decodeFmtSize == 5;
    g_chunkResult = -1; off = 99;
    ok = ok && driver->SyncLoad16BitData(buf, off, size) == -1 && off == 4;
    g_chunkResult = 0; g_decodeResult = -3;
    ok = ok && driver->SyncLoad16BitData(buf, off, size) == -1 && off == 0 && s.m_format.m_length == 12;
    g_prefix = 3; s.m_format.m_codec = 0; g_compressed = 0;                       // the bytes before the data in the disc block
    ok = ok && driver->SyncLoad16BitData(buf, off, size) == 0 && off == 7 && size == 8;
    ok = ok && g_locks == 7 && g_depth == 0 && !g_wrongLock;
    std::printf(ok ? "00c1e300_TEST PASS\n" : "00c1e300_TEST FAIL\n");
    return ok ? 0 : 1;
}
