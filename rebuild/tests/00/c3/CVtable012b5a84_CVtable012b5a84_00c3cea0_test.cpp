#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <new>
#include "../src/compiled/00/c3/CVtable012b5a84_CVtable012b5a84_00c3cea0.cpp"   // the row's own code

static int g_memory = 0, g_base = 0, g_sawParams = 0;
static void* g_block = 0;
static void* g_baseTable = 0;
CCodaObjectBase::~CCodaObjectBase() { }
CCodaObject::CCodaObject() { if (this == g_block) { ++g_base; g_baseTable = *reinterpret_cast<void**>(this); } }
CCodaObject::~CCodaObject() { }
CCodaEnvironment::~CCodaEnvironment() { }
// The file also holds CCodaContext::CreateEnvironment 0x00C3DDE0. What that needs is defined here only for the link; main never runs it.
extern "C" void* __cdecl CodaMalloc(unsigned int) { ++g_memory; return 0; }   // counted: must stay unused
extern "C" void __cdecl CodaFree(void*) { ++g_memory; }
CCodaObjectList::CCodaObjectList() { }
CCodaObjectList::~CCodaObjectList() { }
void CCodaObjectList::Add(CCodaObject*) { std::abort(); }
CCodaObject* CCodaObjectList::GetFree() const { std::abort(); return 0; }
void CCodaObjectList::RemoveFree() { std::abort(); }
int CCodaEnvironment::Create() { std::abort(); return 0; }
void CCodaContext::ReleaseEnvironment(CCodaEnvironment*) { std::abort(); }
CCodaContext::CCodaContext() { }
CCodaContext::~CCodaContext() { }
void CCodaContext::Release() { }
CCodaContext CODA;
int CODA_Error;

int main()
{
    unsigned char* block = static_cast<unsigned char*>(std::malloc(sizeof(CCodaEnvironment))); g_block = block;
    std::memset(block, 0xCD, sizeof(CCodaEnvironment));
    CCodaEnvironment* environment = ::new (static_cast<void*>(block)) CCodaEnvironment;
    bool ok = g_base == 1 && *reinterpret_cast<void**>(environment) != g_baseTable;                 // the base first, then the class's own table
    ok = ok && environment->GetCommit() == 0xCDCDCDCDu;                                              // the parameters and the commit word are left as they are
    const unsigned char* params = reinterpret_cast<const unsigned char*>(&environment->GetParams());
    for (unsigned int i = 0; i < sizeof(CENVIRONMENT); ++i) ok = ok && params[i] == 0xCD;
    const unsigned char* last = block + sizeof(CCodaEnvironment) - sizeof(CSalReverb*);              // m_pReverb, the last member
    for (unsigned int i = 0; i < sizeof(CSalReverb*); ++i) ok = ok && last[i] == 0;
    std::free(block); g_block = 0;
    ok = ok && g_memory == 0;
    if (!ok) { std::printf("00c3cea0_TEST FAIL\n"); return 1; }
    std::printf("00c3cea0_TEST PASS\n");
    return 0;
}
