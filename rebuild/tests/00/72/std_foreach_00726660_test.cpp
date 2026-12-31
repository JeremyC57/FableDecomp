// Behaviour test for 0x00726660, run on the object of the row: _For_each(first, last, functor) -- the functor of 4 bytes is called on every creature in order and comes back by value
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
struct Functor { void* Player; Functor() { } Functor(const Functor& o) : Player(o.Player) { } }; static const void* g_at; static int g_player;
extern "C" void __fastcall Call(Functor* self, void*, void* thing) { CHECK((!g_at || g_at == self) && self->Player == &g_player); g_at = self; char b[32]; sprintf(b, "%ld", *(long*)thing); Log(b); }
#pragma comment(linker, "/alternatename:??RCApplyAdditionalPlayerImpulseToPlayerIfInsideUnpushableCreature@@QBEXPAVCThing@@@Z=@Call@12")
extern "C" Functor* __fastcall Function(Functor* result, void** first, void** last, Functor f);
#pragma comment(linker, "/alternatename:@Function@16=??$_For_each@PAPAVCThingCreatureBase@@VCApplyAdditionalPlayerImpulseToPlayerIfInsideUnpushableCreature@@@std@@YI?AVCApplyAdditionalPlayerImpulseToPlayerIfInsideUnpushableCreature@@PAPAVCThingCreatureBase@@0V1@@Z")

int main()
{
    long things[5] = { 11, 22, 33, 44, 55 }; void* list[5]; for (int i = 0; i < 5; ++i) list[i] = &things[i];
    for (int from = 0; from <= 5; ++from) for (int to = from; to <= 5; ++to) {
        Functor f; f.Player = &g_player; void* back[3] = { 0, 0, 0 }; g_at = 0;
        char want[256]; want[0] = 0; for (int i = from; i < to; ++i) sprintf(want + strlen(want), "%ld ", things[i]);
        CHECK(Function((Functor*)&back[1], list + from, list + to, f) == (Functor*)&back[1]); EXPECT(want); CHECK(back[1] == &g_player && !back[0] && !back[2]);
    }
    printf(g_fails ? "00726660_TEST FAIL\n" : "00726660_TEST PASS\n");
    return g_fails ? 1 : 0;
}
