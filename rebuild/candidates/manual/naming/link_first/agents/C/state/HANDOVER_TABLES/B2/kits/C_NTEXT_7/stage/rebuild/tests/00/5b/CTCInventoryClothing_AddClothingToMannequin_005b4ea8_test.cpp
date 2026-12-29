// Behaviour test for 0x005B4EA8: CTCInventoryClothing::AddClothingToMannequin(long) -- hands the item and the mannequin (+0x158) to AddClothingToThing
// Also without a mannequin.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void __fastcall Function(void* self, void*, long item);
#pragma comment(linker, "/alternatename:@Function@12=?AddClothingToMannequin@CTCInventoryClothing@@QAEXJ@Z")
static unsigned char g_clothing[0x200]; static long g_item; static void* g_thing;
extern "C" void __fastcall Add(void* self, void*, long item, void* thing) { CHECK(self == g_clothing); g_item = item; g_thing = thing; Log("add"); }
#pragma comment(linker, "/alternatename:?AddClothingToThing@CTCInventoryClothing@@QAEXJPAVCThing@@@Z=@Add@16")
int main()
{
    long mannequin; At<void*>(g_clothing, 0x158) = &mannequin; Function(g_clothing, 0, 1234); EXPECT("add "); CHECK(g_item == 1234 && g_thing == &mannequin);
    At<void*>(g_clothing, 0x158) = 0; Function(g_clothing, 0, -1); EXPECT("add "); CHECK(g_item == -1 && g_thing == 0);
    printf(g_fails ? "005b4ea8_TEST FAIL\n" : "005b4ea8_TEST PASS\n");
    return g_fails ? 1 : 0;
}
