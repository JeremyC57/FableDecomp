// Behaviour test for 0x00F344C0 CFeatDef::CFeatDef: runs the constructor of the row's object: one call of the base constructor, the six definition strings at -1, everything else left alone; then the class table and the destructor.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <new>
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE_CTOR_DECL
#define FABLE_RETAIL_CFEATDEF_IMPLICIT_DTOR
#include "fable_string.h"
#include "engine/CFeatDef.h"
static int g_failed = 0;
#define CHECK(c) do { if (!(c)) { ++g_failed; std::printf("check failed at line %d\n", __LINE__); } } while (0)
static void Unexpected(int line) { std::printf("unexpected call, line %d\n", line); std::exit(1); }
#define STUB { Unexpected(__LINE__); }
#define STUBR(x) { Unexpected(__LINE__); return x; }
static unsigned long g_memory[0x40]; static int g_bases, g_ends, g_freed, g_copies, g_sizes, g_transfers;
CResource::CResource() { }
CResource::~CResource() { ++g_ends; CHECK((void*)this == g_memory); }
void CIVCountedPointeeBase::Delete() const STUB
bool CResource::UnloadResource() STUBR(false)
unsigned long CResource::GetUnloadableMemory() const STUBR(0)
bool CResource::IsResourceLoaded() const STUBR(false)
void CResource::OnResourceLoaded() STUB
bool CResource::CanAbortResourceLoad(long) const STUBR(false)
void CResource::OnResourceLoadAborted() STUB
unsigned long CResource::GetDebugMemoryInUse() const STUBR(0)
void CResource::ResetDebugMemoryInUse() STUB
CDefClassBase::CDefClassBase() { ++g_bases; CHECK((void*)this == g_memory); std::memset(g_memory, 0x55, 0x25); }      // the base writes its 0x25 bytes
bool CDefClassBase::UnloadResource() STUBR(false)
CDefString CDefClassBase::GetInstantiationName() const { Unexpected(__LINE__); return GetInstantiationName(); }
void CDefClassBase::SetInstantiationName(CDefString) STUB
void CDefClassBase::AddSubDef(const CCharString&, long, long) STUB
void CDefClassBase::RemoveSubDef(const CCharString&) STUB
CDefClassBase::CSubDefInfo* CDefClassBase::GetPSubDefInfo(const CCharString&) STUBR(0)
const CDefClassBase::CSubDefInfo* CDefClassBase::GetPSubDefInfo(const CCharString&) const STUBR(0)
bool CDefClassBase::IsParentDef() const STUBR(false)
void CDefClassBase::PostTransfer() STUB
void CDefClassBase::InternalSaveBinary(CDataOutputStream&) STUB
void CDefClassBase::InternalLoadBinary(CDataInputStream&) STUB
void CDefClassBase::Validate(const CValidateDefinitionInitBase&, const CCharString&) const STUB
CVectorMap<unsigned long, CDefClassBase::CSubDefInfo, CKeyPairCompareLess<unsigned long, CDefClassBase::CSubDefInfo> >* CDefClassBase::GetPSubDefInfoMap() STUBR(0)
void CFeatDef::Copy(const CDefClassBase* other) { ++g_copies; CHECK((const void*)other == g_memory + 1); }
unsigned long CFeatDef::GetSizeofClass() { ++g_sizes; return 100; }
void CFeatDef::Transfer(CPersistContext& context) { ++g_transfers; CHECK((void*)&context == g_memory + 2); }
void operator delete(void* p) { if (p == g_memory) ++g_freed; else std::free(p); }
int main()
{
    std::memset(g_memory, 0xcc, sizeof(g_memory));
    CFeatDef* made = new ((void*)g_memory) CFeatDef;
    CHECK((void*)made == g_memory && g_bases == 1 && g_memory[1] == 0x55555555 && g_memory[8] == 0x55555555 && g_memory[9] == 0xcccccc55);
    for (int w = 0x28 / 4; w < 0x40; ++w) {
        bool name = w == 0x28 / 4 || w == 0x2c / 4 || w == 0x40 / 4 || w == 0x54 / 4 || w == 0x58 / 4 || w == 0x60 / 4;    // FeatName, Verb, ItemReward, GF_FromRegion, GF_ToRegion, CO_ItemName
        CHECK(g_memory[w] == (name ? 0xffffffff : 0xcccccccc));
    }
    void** table = *(void***)g_memory;                                       // the table in the row's object
    ((void (__fastcall*)(void*, int, void*))table[18])(g_memory, 0, g_memory + 2); ((void (__fastcall*)(void*, int, void*))table[19])(g_memory, 0, g_memory + 1);
    CHECK(((unsigned long (__fastcall*)(void*, int))table[20])(g_memory, 0) == 100 && g_transfers == 1 && g_copies == 1 && g_sizes == 1);
    CHECK(((void* (__fastcall*)(void*, int, int))table[0])(g_memory, 0, 0) == g_memory && g_ends == 1 && g_freed == 0);
    made = new ((void*)g_memory) CFeatDef; CHECK(((void* (__fastcall*)(void*, int, int))(*(void***)g_memory)[0])(g_memory, 0, 1) == g_memory && g_ends == 2 && g_freed == 1);
    std::printf(g_failed ? "00f344c0_TEST FAIL\n" : "00f344c0_TEST PASS\n");
    return g_failed;
}
