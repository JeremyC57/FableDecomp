// Behaviour test for 0x00C6AFC0 the sound output's constructor -- the reverb constants (two outputs, 48 kHz), one record, one reverb engine, two zeroes; the rest is left alone; the row's own source is compiled in
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <new>
#define private public                      // the checks read the members of the shared classes
#define protected public
#include "../src/compiled/00/c6/CSoundOutput00c6afc0_CSoundOutput00c6afc0_00c6afc0.cpp"
#undef private
#undef protected
static int g_records = 0, g_engines = 0; static void* g_recordAt = 0; static void* g_engineAt = 0;
CSoundRecord00c77770::CSoundRecord00c77770() { ++g_records; g_recordAt = this; }
CReverbDspProcessor::CReverbDspProcessor() { }
CReverbDspProcessor::~CReverbDspProcessor() { }
CReverbDspEngine::CReverbDspEngine() { }
CReverbDspEngine::~CReverbDspEngine() { }
void CReverbDspEngine::Commit(void*, bool) { }
bool CReverbDspEngine::Process(void*, bool, void**, unsigned int) { return false; }
void CReverbDspEngine::Clear() { }
CFloatDiffuser::CFloatDiffuser() { }
CFloatDiffuser::~CFloatDiffuser() { }
CFloatLongReverb::CFloatLongReverb() { }
CFloatReverbDspEngine::CFloatReverbDspEngine() { ++g_engines; g_engineAt = this; }
CFloatReverbDspEngine::~CFloatReverbDspEngine() { }
CFloatAllpassSection::~CFloatAllpassSection() { }
bool CFloatReverbDspEngine::ProcessReverb(void*, bool, void**, unsigned int) { return false; }
void CFloatReverbDspEngine::Clear() { }

int main()
{
    static double raw[sizeof(CSoundOutput00c6afc0) / 8 + 2]; std::memset(raw, 0x3c, sizeof raw);
    CSoundOutput00c6afc0* o = new (raw) CSoundOutput00c6afc0;
    bool ok = o->m_constants.m_uiNumOutputs == 2 && o->m_constants.m_uiSamplesPerSecond == 48000 && o->m_constants.m_uiMaxReflectionsInputSamples == 0
        && o->m_constants.m_uiMaxShortReverbInputSamples == 0 && o->m_constants.m_uiMaxLongReverbInputSamples == 0 && o->m_constants.m_uiMaxModulationSamples == 0
        && g_records == 1 && g_engines == 1 && g_recordAt == (char*)raw + 0x260 && g_engineAt == (char*)raw + 0x28c && o->m_524 == 0 && o->m_528 == 0
        && (char*)&o->m_524 - (char*)o == 0x524 && (char*)&o->m_528 - (char*)o == 0x528 && sizeof(CSoundOutput00c6afc0) == 0x52c;
    for (int i = 0; i < 0x234; ++i) if (o->_pad000[i] != 0x3c) ok = false;
    for (int k = 0; k < 0x2c; ++k) if (o->m_record._body[k] != 0x3c) ok = false;
    std::printf(ok ? "00c6afc0_TEST PASS\n" : "00c6afc0_TEST FAIL\n");
    return ok ? 0 : 1;
}
