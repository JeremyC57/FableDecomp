// Behaviour test for 0x00C1E570 CDriver::GetSampleRate: the sample rate of the format comes back; the lock is held for the call. It runs the row's own code.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include "../src/compiled/00/c1/CAtmosOwner00c1e570_GetAtmosOwnerId_00c1e570.cpp"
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
int CDriver::SyncLoad16BitData(void*, unsigned int&, unsigned int&) { return 0; }
int CDriver::GetNumChannels() { return 0; }
float CDriver::GetApproxDurationInSecs() { return 0; }
int main()
{
    CSample s; CSoundPlayParameters parameters; std::memset(&parameters, 0, sizeof parameters); CDriver concrete(&s, parameters);
    LHA::CDriver* driver = &concrete;                 // called through the table, as the user of the interface does
    bool ok;
    s.m_format.m_sampleRate = 31; s.m_format.m_channels = 2;
    ok = driver->GetSampleRate() == 31 && g_locks == 1 && g_depth == 0 && !g_wrongLock;
    std::printf(ok ? "00c1e570_TEST PASS\n" : "00c1e570_TEST FAIL\n");
    return ok ? 0 : 1;
}
