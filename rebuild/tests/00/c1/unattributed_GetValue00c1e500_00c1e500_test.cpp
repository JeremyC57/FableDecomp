// Behaviour test for 0x00C1E500 CDriver::GetApproxDurationInSecs: the length in seconds is asked of the sample's own format; the lock is held for the call. It runs the row's own code.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include "../src/compiled/00/c1/unattributed_GetValue00c1e500_00c1e500.cpp"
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
int CDriver::GetSampleRate() { return 0; }
static CAudioFormat* g_asked; float CAudioFormat::GetApproxDurationInSecs() { g_asked = this; return 2.5f; }
int main()
{
    CSample s; CSoundPlayParameters parameters; std::memset(&parameters, 0, sizeof parameters); CDriver concrete(&s, parameters);
    LHA::CDriver* driver = &concrete;                 // called through the table, as the user of the interface does
    bool ok;
    ok = driver->GetApproxDurationInSecs() == 2.5f && g_asked == &s.m_format && g_locks == 1 && g_depth == 0 && !g_wrongLock;
    std::printf(ok ? "00c1e500_TEST PASS\n" : "00c1e500_TEST FAIL\n");
    return ok ? 0 : 1;
}
