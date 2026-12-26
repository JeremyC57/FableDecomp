#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <new>
#include "../src/compiled/00/c3/C3DAnimationUtil_C3DAnimationUtil_00c3d970.cpp"   // the row's own code

static int g_memory = 0, g_base = 0;
static void* g_block = 0;
static void* g_baseTable = 0;
CCodaSource::CCodaSource() { if (this == g_block) { ++g_base; g_baseTable = *reinterpret_cast<void**>(this); } }
CCodaObjectBase::~CCodaObjectBase() { }
CCodaObject::~CCodaObject() { }
CCodaSource::~CCodaSource() { }
CCoda3DSource::~CCoda3DSource() { }
// The file also holds CCodaContext::Create3DSource 0x00C3DB80. What that and the class table need is defined here only for the link; main never runs it.
extern "C" void* __cdecl CodaMalloc(unsigned int) { ++g_memory; return 0; }   // counted: must stay unused
extern "C" void __cdecl CodaFree(void*) { ++g_memory; }
bool CCodaSource::IsCreated() const { std::abort(); return false; }
bool CCodaSource::Is3D() const { std::abort(); return false; }
bool CCodaSource::Create(unsigned int) { std::abort(); return false; }
void CCodaSource::Release() { std::abort(); }
void CCodaSource::SetLPFilter(const _CLPFILTER*) { std::abort(); }
void CCodaSource::SetEQFilter(const _CEQFILTER*) { std::abort(); }
bool CCoda3DSource::Create(unsigned int) { std::abort(); return false; }
bool CCoda3DSource::Is3D() const { std::abort(); return false; }
float CCoda3DSource::GetEffectiveGain() const { std::abort(); return 0.0f; }
void CCoda3DSource::SetLPFilter(const _CLPFILTER*) { std::abort(); }
void CCoda3DSource::SetEQFilter(const _CEQFILTER*) { std::abort(); }
int CCoda3DSource::AllocateVoice(const CSalBuffer*, CSalVoice**) { std::abort(); return 0; }
void CCodaObjectList::Add(CCodaObject*) { std::abort(); }
CCodaObject* CCodaObjectList::GetFree() const { std::abort(); return 0; }
void CCodaObjectList::RemoveFree() { std::abort(); }
void CCodaContext::ReleaseSource(CCodaSource*) { std::abort(); }
CCodaContext CODA;
int CODA_Error;
_CCAPS g_SalCaps;

int main()
{
    unsigned char* block = static_cast<unsigned char*>(std::malloc(sizeof(CCoda3DSource))); g_block = block;
    std::memset(block, 0xCD, sizeof(CCoda3DSource));
    CCoda3DSource* source = ::new (static_cast<void*>(block)) CCoda3DSource;
    bool ok = g_base == 1 && *reinterpret_cast<void**>(source) != g_baseTable;                      // the base first, then the class's own table
    for (unsigned int i = sizeof(void*); i < sizeof(CCoda3DSource); ++i) ok = ok && block[i] == 0xCD;   // nothing else is written
    std::free(block); g_block = 0;
    ok = ok && g_memory == 0;
    if (!ok) { std::printf("00c3d970_TEST FAIL\n"); return 1; }
    std::printf("00c3d970_TEST PASS\n");
    return 0;
}
