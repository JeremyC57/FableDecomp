// Behaviour test of 0x00C449A0 on the row's own source: `delete` goes through slot 0 with flag 1, an explicit destructor call with flag 0.
#include <cstdio>
#include <cstring>
#include "../src/compiled/00/c4/CLandscapeBackgroundPatch_vectordeletingdestructor_00c449a0.cpp"
static int g_destroyed = 0, g_freed = 0; static void* g_last = 0; static void* g_block = 0;
CCodaObjectBase::~CCodaObjectBase() { }
CCodaObject::~CCodaObject() { }
CCodaSource::~CCodaSource() { }
CCoda2DSource::~CCoda2DSource() { ++g_destroyed; g_last = this; }
bool CCodaSource::Create(unsigned int) { return false; }
void CCodaSource::Release() { }
void CCodaSource::SetLPFilter(const _CLPFILTER*) { }
void CCodaSource::SetEQFilter(const _CEQFILTER*) { }
bool CCoda2DSource::Create(unsigned int) { return false; }
float CCoda2DSource::GetEffectiveGain() const { return 0.0f; }
void CCoda2DSource::SetLPFilter(const _CLPFILTER*) { }
void CCoda2DSource::SetEQFilter(const _CEQFILTER*) { }
int CCoda2DSource::AllocateVoice(CSalBuffer*, CSalVoice**) { return 0; }
extern "C" void __cdecl CodaFree(void* block) { ++g_freed; g_block = block; }
int main()
{
    static double from[80], first[80], second[80];
    CCoda2DSource* other = (CCoda2DSource*)from;
    CopySource(*other, first); CopySource(*other, second);
    CCoda2DSource* source = (CCoda2DSource*)first;
    source->~CCoda2DSource();
    if (g_destroyed != 1 || g_last != first || g_freed != 0) { std::printf("FAIL no-free path\n"); return 1; }
    source = (CCoda2DSource*)second;
    delete source;
    if (g_destroyed != 2 || g_last != second || g_freed != 1 || g_block != second) { std::printf("FAIL free path\n"); return 1; }
    std::printf("CLandscapeBackgroundPatch_00c449a0_TEST PASS\n");
    return 0;
}
