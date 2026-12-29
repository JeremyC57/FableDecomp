// Behaviour test for 0x00789515: vector<pair<CIntelligentPointer<CThing>, long> >::push_back
// With room left the pair is copied to the end, the end moves by 12 bytes and the storage stays; at the end of the storage the call goes to _M_insert_overflow for one element at the end.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void __cdecl Unused() { printf("unexpected call\n"); exit(1); }                                  // what only other functions of the file use
#pragma comment(linker, "/alternatename:??1CBaseIntelligentPointer@@UAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:??_G?$CIntelligentPointer@VCThing@@@@UAEPAXI@Z=_Unused")
static char g_self[0x100]; static char* const self = g_self;
static char g_storage[0x40], g_pair[12], g_item; static void* g_items;
extern "C" void* __fastcall MakePointer(void* p) { CHECK(p == g_items); At<long>(p, 0) = 7; At<long>(p, 4) = 0; Log("make"); return p; }
extern "C" void* __fastcall GetItem(const void* p) { CHECK(p == g_pair); Log("get"); return &g_item; }
extern "C" void __fastcall SetItem(void* p, void* edx, void* item) { CHECK(p == g_items && item == &g_item); Log("set"); }
extern "C" void __fastcall Overflow(void* p, void* edx, void* place, const void* x, const void* tag, unsigned long count, long at_end) { CHECK(p == g_self && place == g_storage + 24 && x == g_pair && tag != 0 && count == 1 && (at_end & 0xff) == 1); Log("grow"); }
#pragma comment(linker, "/alternatename:??0CBaseIntelligentPointer@@QAE@XZ=@MakePointer@4")
#pragma comment(linker, "/alternatename:?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ=@GetItem@4")
#pragma comment(linker, "/alternatename:?SetPItem@CBaseIntelligentPointer@@QAEXPAVCBaseObject@@@Z=@SetItem@12")
#pragma comment(linker, "/alternatename:?_M_insert_overflow@?$vector@U?$pair@V?$CIntelligentPointer@VCThing@@@@J@std@@V?$allocator@U?$pair@V?$CIntelligentPointer@VCThing@@@@J@std@@@2@@std@@IAEXPAU?$pair@V?$CIntelligentPointer@VCThing@@@@J@2@ABU32@ABU__false_type@2@I_N@Z=@Overflow@28")
extern "C" void __fastcall Function(void* self, void* edx, const void* pair);
#pragma comment(linker, "/alternatename:@Function@12=?push_back@?$vector@U?$pair@V?$CIntelligentPointer@VCThing@@@@J@std@@V?$allocator@U?$pair@V?$CIntelligentPointer@VCThing@@@@J@std@@@2@@std@@QAEXABU?$pair@V?$CIntelligentPointer@VCThing@@@@J@2@@Z")
int main()
{
    At<void*>(g_self, 0) = g_storage; At<void*>(g_self, 4) = g_items = g_storage + 12; At<void*>(g_self, 8) = g_storage + 24; At<long>(g_pair, 8) = -5;
    Function(g_self, 0, g_pair); EXPECT("make get set "); CHECK(At<long>(g_storage, 12 + 8) == -5 && At<long>(g_storage, 8) == 0 && At<long>(g_storage, 24) == 0); CHECK(At<void*>(g_self, 0) == g_storage && At<void*>(g_self, 4) == g_storage + 24 && At<void*>(g_self, 8) == g_storage + 24);
    Function(g_self, 0, g_pair); EXPECT("grow "); CHECK(At<void*>(g_self, 4) == g_storage + 24);
    printf(g_fails ? "00789515_TEST FAIL\n" : "00789515_TEST PASS\n");
    return g_fails ? 1 : 0;
}
