// Behaviour test for 0x00D1FC30 NScript::CQ_BreakSiegeScript::CDisplacedTrader::Alloc(CQ_BreakSiegeScript& parent, CScriptDataBase* data, const CScriptThing& me). It runs the row's own object.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#pragma comment(linker, "/alternatename:@target@16=?Alloc@CDisplacedTrader@CQ_BreakSiegeScript@NScript@@SI?AV?$CCountedPointer@VCEntityScriptBase@@@@AAV23@PAVCScriptDataBase@@ABVCScriptThing@@@Z")
#pragma comment(linker, "/alternatename:??0CTimer@@QAE@XZ=@make_member@4")
#pragma comment(linker, "/alternatename:??0CScriptThing@@QAE@ABV0@@Z=@copy_thing@12")
#pragma comment(linker, "/alternatename:_own_table=??_7CDisplacedTrader@CQ_BreakSiegeScript@NScript@@6B@")
#pragma comment(linker, "/alternatename:_base_table=??_7CEntityScriptBase@@6B@")
#pragma comment(linker, "/alternatename:@delete_data@4=?DeleteData@?$CCountedPointer@VCEntityScriptBase@@@@SIXPAX@Z")
// Every other function the object names must not be called.
extern "C" void not_called() { std::printf("unexpected call\n"); std::exit(9); }
#pragma comment(linker, "/alternatename:??1CEntityScriptBase@@UAE@XZ=_not_called")
#pragma comment(linker, "/alternatename:??1CTimer@@QAE@XZ=_not_called")
#pragma comment(linker, "/alternatename:??_ECDisplacedTrader@CQ_BreakSiegeScript@NScript@@UAEPAXI@Z=_not_called")
#pragma comment(linker, "/alternatename:??_ECEntityScriptBase@@UAEPAXI@Z=_not_called")
#pragma comment(linker, "/alternatename:?GetParentScript@CDisplacedTrader@CQ_BreakSiegeScript@NScript@@UBEPAVCScriptBase@@XZ=_not_called")
#pragma comment(linker, "/alternatename:?Init@CDisplacedTrader@CQ_BreakSiegeScript@NScript@@EAEXXZ=_not_called")
#pragma comment(linker, "/alternatename:?Init@CEntityScriptBase@@UAEXXZ=_not_called")
#pragma comment(linker, "/alternatename:?Main@CDisplacedTrader@CQ_BreakSiegeScript@NScript@@EAEXXZ=_not_called")
#pragma comment(linker, "/alternatename:?OnInterrupted@CEntityScriptBase@@UAEXXZ=_not_called")
#pragma comment(linker, "/alternatename:?OnPersist@CEntityScriptBase@@UAEXAAVCPersistContext@@@Z=_not_called")
#pragma comment(linker, "/alternatename:?OnPredicateFail@CEntityScriptBase@@UAEXXZ=_not_called")
class CPersistContext { public: template <class T> void Transfer(const char* name, T& value, const T& standard); };
template <> void CPersistContext::Transfer<long>(const char*, long&, const long&) { not_called(); }
static char gLog[16]; static int gN; static unsigned int gSize[4]; static int gNews, gNull;
static unsigned int gMem[4][32]; static void* gCopyThis; static const void* gCopyFrom; static void* gVptrAtCopy; static void* gGameAtCopy;
void* operator new(unsigned int size)
{
    if (gN < 15) gLog[gN++] = 'n';
    int i = gNews++; if (i > 3) std::exit(8);
    gSize[i] = size; std::memset(gMem[i], 0xCD, sizeof gMem[i]);
    return i == gNull ? 0 : gMem[i];
}
void operator delete(void*) { if (gN < 15) gLog[gN++] = 'f'; }
extern "C" void* __fastcall copy_thing(void* self, int, const void* from)
{
    if (gN < 15) gLog[gN++] = 'c';
    gCopyThis = self; gCopyFrom = from; gVptrAtCopy = (void*)gMem[0][0]; gGameAtCopy = (void*)gMem[0][1];
    std::memset(self, 0x77, 12);                                    // CScriptThing is 12 bytes
    return self;
}
static void* gMemberThis; static void* gParentAtMember;
extern "C" void* __fastcall make_member(void* self)                       // the CTimer at +32
{
    if (gN < 15) gLog[gN++] = 'm';
    gMemberThis = self; gParentAtMember = (void*)gMem[0][5]; std::memset(self, 0x66, 4); return self;
}
extern "C" void* own_table[]; extern "C" void* base_table[];        // the class tables in the row's object
extern "C" void** __fastcall target(void** result, void* parent, void* data, const void* me);
extern "C" void __fastcall delete_data(void* p);
static int gDeletes; static void* gDeleteThis; static unsigned int gDeleteFlags;
static void* __fastcall fake_dtor(void* self, int, unsigned int flags) { ++gDeletes; gDeleteThis = self; gDeleteFlags = flags; return self; }
static int run(int null_at)
{
    static unsigned int parent[0x48 / 4], data[2], me[3]; void* out[4]; int ok = 1;
    for (int i = 0; i < 0x48 / 4; ++i) parent[i] = 0xA0000000u + i;
    out[0] = out[1] = (void*)0x11111111; out[2] = out[3] = (void*)0x22222222;
    std::memset(gLog, 0, sizeof gLog); gN = gNews = 0; gNull = null_at; gCopyThis = 0; gCopyFrom = 0; gMemberThis = 0;
    ok &= target(out, parent, data, me) == out && out[2] == (void*)0x22222222 && out[3] == (void*)0x22222222 && gSize[0] == 36;
    if (null_at == 0) return ok && std::strcmp(gLog, "n") == 0 && out[0] == 0 && out[1] == 0;   // no object: both halves are zero
    const unsigned int* o = gMem[0]; const unsigned int* c = gMem[1];
    ok &= std::strcmp(gLog, "ncmn") == 0 && gSize[1] == 12 && out[0] == (void*)o;
    ok &= gCopyThis == (void*)(o + 2) && gCopyFrom == me && gVptrAtCopy == base_table && gGameAtCopy == (void*)0xA0000010u;
    ok &= o[0] == (unsigned int)own_table && o[1] == 0xA0000010u && o[2] == 0x77777777u && o[3] == 0x77777777u && o[4] == 0x77777777u;
    ok &= o[5] == (unsigned int)parent && o[6] == (unsigned int)data;
    ok &= gMemberThis == (void*)(o + 32 / 4) && gParentAtMember == parent;
    for (int k = 7; k < 32; ++k) ok &= o[k] == (k >= 32 / 4 && k < (32 + 4) / 4 ? 0x66666666u : 0xCDCDCDCDu);         // the constructor leaves every other member alone
    if (null_at == 1) return ok && out[1] == 0;                     // no count block: the object is handed over without one
    ok &= out[1] == (void*)c && c[0] == 1 && c[1] == (unsigned int)delete_data && c[2] == (unsigned int)o && c[3] == 0xCDCDCDCDu;
    void* table[1] = { (void*)fake_dtor }; void* thing[1] = { table };
    gDeletes = 0; ((void (__fastcall*)(void*))c[1])(0); ok &= gDeletes == 0;
    ((void (__fastcall*)(void*))c[1])(thing); return ok && gDeletes == 1 && gDeleteThis == thing && gDeleteFlags == 1;
}
int main()
{
    int ok = own_table != base_table;
    ok &= run(-1); ok &= run(1); ok &= run(0);
    std::printf(ok ? "00d1fc30_TEST PASS\n" : "00d1fc30_TEST FAIL\n");
    return ok ? 0 : 1;
}
