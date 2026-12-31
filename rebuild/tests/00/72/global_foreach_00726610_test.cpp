// Behaviour test for 0x00726610, run on the object of the row: for_each(first, last, functor) -- the functor of 20 bytes is called on every creature in order and comes back by value
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
struct Functor { float X, Y, Z, Radius; void* Owner; Functor() { } Functor(const Functor& o) : X(o.X), Y(o.Y), Z(o.Z), Radius(o.Radius), Owner(o.Owner) { } }; static const void* g_at;
extern "C" void __fastcall Call(Functor* self, void*, void* thing) { CHECK(!g_at || g_at == self); g_at = self; char b[32]; sprintf(b, "%ld/%g", *(long*)thing, self->Radius); Log(b); self->Radius += 1; }   // one functor object for the whole range
#pragma comment(linker, "/alternatename:??RCApplyAdditionalPlayerImpulseIfTooClose@@QBEXPAVCThing@@@Z=@Call@12")
extern "C" Functor* __fastcall Function(Functor* result, void** first, void** last, Functor f);
#pragma comment(linker, "/alternatename:@Function@32=??$for_each@PAPAVCThingCreatureBase@@VCApplyAdditionalPlayerImpulseIfTooClose@@@std@@YI?AVCApplyAdditionalPlayerImpulseIfTooClose@@PAPAVCThingCreatureBase@@0V1@@Z")

int main()
{
    long things[5] = { 11, 22, 33, 44, 55 }; void* list[5]; for (int i = 0; i < 5; ++i) list[i] = &things[i];
    for (int from = 0; from <= 5; ++from) for (int to = from; to <= 5; ++to) {
        Functor f, back; f.X = 1.5f; f.Y = -2; f.Z = 3.25f; f.Radius = 7; f.Owner = list; memset(&back, 0x5A, sizeof back); g_at = 0;
        char want[256]; want[0] = 0; for (int i = from; i < to; ++i) sprintf(want + strlen(want), "%ld/%d ", things[i], 7 + i - from);
        CHECK(Function(&back, list + from, list + to, f) == &back); EXPECT(want);
        CHECK(back.X == 1.5f && back.Y == -2 && back.Z == 3.25f && back.Radius == 7 + to - from && back.Owner == list && f.Radius == 7);
    }
    printf(g_fails ? "00726610_TEST FAIL\n" : "00726610_TEST PASS\n");
    return g_fails ? 1 : 0;
}
