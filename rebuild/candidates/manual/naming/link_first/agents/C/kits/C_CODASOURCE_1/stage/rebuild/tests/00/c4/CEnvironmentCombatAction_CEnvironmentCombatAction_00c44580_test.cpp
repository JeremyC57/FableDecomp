// CCoda2DSource::CCoda2DSource on the row's own source: the base constructor runs once, then the speaker lists point into the object.
#include <stdio.h>
#define private public
#include "../src/compiled/00/c4/CEnvironmentCombatAction_CEnvironmentCombatAction_00c44580.cpp"
#undef private
static int g_base;
CCodaObject::~CCodaObject() { }
CCodaSource::CCodaSource() { ++g_base; }
CCodaSource::~CCodaSource() { }
bool CCodaSource::Create(unsigned int) { return false; }
void CCodaSource::Release() { }
void CCodaSource::SetLPFilter(const _CLPFILTER*) { }
void CCodaSource::SetEQFilter(const _CEQFILTER*) { }
CCoda2DSource::~CCoda2DSource() { }
bool CCoda2DSource::Create(unsigned int) { return false; }
float CCoda2DSource::GetEffectiveGain() const { return 2.5f; }
void CCoda2DSource::SetLPFilter(const _CLPFILTER*) { }
void CCoda2DSource::SetEQFilter(const _CEQFILTER*) { }
int CCoda2DSource::AllocateVoice(const CSalBuffer*, CSalVoice**) { return 0; }
extern "C" void* __cdecl CodaMalloc(unsigned int) { return 0; }
extern "C" void __cdecl CodaFree(void*) { }
int main()
{
    CCoda2DSource source; CCodaSource* base = &source;
    int ok = g_base == 1 && source.m_SpeakerGains.pParams == source.m_SpeakerGain && source.m_SpeakerLevels.pParams == source.m_SpeakerLevel;
    ok &= base->GetEffectiveGain() == 2.5f;                                     // the class table of the derived class
    if (!ok) { printf("00c44580_TEST FAIL\n"); return 1; }
    printf("00c44580_TEST PASS\n"); return 0;
}
