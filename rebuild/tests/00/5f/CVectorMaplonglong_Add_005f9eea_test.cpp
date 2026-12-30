// Behaviour test for 0x005F9EEA: CVectorMap<long, long>::Insert(key, value) -- the pair goes behind the last one and the map is marked as not sorted
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
struct Pair { long Key, Value; };
struct Map { Pair* First; Pair* Last; Pair* End; char Compare; bool Dirty; char Rest[2]; };
extern "C" void __fastcall PushBack(Map* self, void*, const Pair* pair) { CHECK(self->Last != self->End); *self->Last++ = *pair; Log("push"); }
#pragma comment(linker, "/alternatename:?push_back@?$vector@U?$pair@JJ@std@@V?$allocator@U?$pair@JJ@std@@@2@@std@@QAEXABU?$pair@JJ@2@@Z=@PushBack@12")

extern "C" void __fastcall Function(void* self, void*, const long& key, const long& value);
#pragma comment(linker, "/alternatename:@Function@16=?Insert@?$CVectorMap@JJV?$CKeyPairCompareLess@JJ@@@@QAEXABJ0@Z")

int main()
{
    static Pair pairs[8]; Map map = { pairs, pairs, pairs + 8, 0x22, false, { 0x33, 0x44 } }; int i;
    for (i = 0; i < 6; ++i) {
        map.Dirty = false; long key = 50 - i * 9, value = 1000 + i; Function(&map, 0, key, value); EXPECT("push ");
        CHECK(map.First == pairs && map.Last == pairs + i + 1 && (char&)map.Dirty == 1 && map.Compare == 0x22 && map.Rest[0] == 0x33 && map.Rest[1] == 0x44); CHECK(key == 50 - i * 9 && value == 1000 + i);
    }
    for (i = 0; i < 6; ++i) CHECK(pairs[i].Key == 50 - i * 9 && pairs[i].Value == 1000 + i);
    printf(g_fails ? "005f9eea_TEST FAIL\n" : "005f9eea_TEST PASS\n");
    return g_fails ? 1 : 0;
}
