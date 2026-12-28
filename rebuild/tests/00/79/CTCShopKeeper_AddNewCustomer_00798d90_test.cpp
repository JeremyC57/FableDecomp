// Behaviour test for 0x00798D90: CTCShopKeeper::AddNewCustomer(customer) -- writes the customer into the next of the three places
// The pointer comes by value: its thing goes into the place, the index goes on and starts again behind the third, and the pointer is destroyed last.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void __fastcall Function(void* keeper, void* edx, void* table, void* data);
#pragma comment(linker, "/alternatename:@Function@16=?AddNewCustomer@CTCShopKeeper@@QAEXV?$CIntelligentPointer@VCThingCreatureBase@@@@@Z")
static char g_keeper[0x40], g_places[0x60], g_item[4]; static void* g_table[1]; static int g_place; static void* g_data;
static void Same(void* const* pointer) { CHECK(pointer[0] == g_table && pointer[1] == g_data); }
extern "C" void* __fastcall GetPItem(void* const* pointer) { Log("get"); Same(pointer); return g_data ? g_item : 0; }
extern "C" void __fastcall SetPItem(void* place, void*, void* item) { Log("set"); CHECK(place == g_places + g_place * 8 && item == (g_data ? g_item : 0)); }
extern "C" void __fastcall Destroy(void* const* pointer) { Log("destroy"); Same(pointer); }
#pragma comment(linker, "/alternatename:?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ=@GetPItem@4")
#pragma comment(linker, "/alternatename:?SetPItem@CBaseIntelligentPointer@@QAEXPAVCBaseObject@@@Z=@SetPItem@12")
#pragma comment(linker, "/alternatename:??1CBaseIntelligentPointer@@UAE@XZ=@Destroy@4")
int main()
{
    for (g_place = 0; g_place < 9; ++g_place) for (int k = 0; k < 2; ++k) {
        char want[sizeof g_keeper]; memset(g_keeper, 0x5A, sizeof g_keeper); At<void*>(g_keeper, 0x1C) = g_places; At<long>(g_keeper, 0x28) = g_place; memcpy(want, g_keeper, sizeof want); g_data = k ? &g_data : 0;
        Function(g_keeper, 0, g_table, g_data); EXPECT("get set destroy "); At<long>(want, 0x28) = g_place == 2 ? 0 : g_place + 1; CHECK(!memcmp(want, g_keeper, sizeof want));
    }
    printf(g_fails ? "00798d90_TEST FAIL\n" : "00798d90_TEST PASS\n");
    return g_fails ? 1 : 0;
}
