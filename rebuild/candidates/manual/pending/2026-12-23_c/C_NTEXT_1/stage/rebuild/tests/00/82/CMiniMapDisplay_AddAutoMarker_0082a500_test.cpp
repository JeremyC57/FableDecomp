// Behaviour test for 0x0082A500: CMiniMapDisplay::AddAutoMarker(thing, graphic_index) -- puts a marker for the thing at the end of the list
// A graphic index of 0 or less adds nothing; the marker names the thing, keeps the index and is an automatic one; the temporary is destroyed after the insertion.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <malloc.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
static void Dirty() { static unsigned int seed; unsigned char waste[4096]; seed = seed * 69069 + 1; memset(waste, seed >> 16 & 1 ? 0 : 0xA5, sizeof waste); }      // what lies on the stack before the call: 0xA5 or 0
static void Litter(unsigned int size) { void* block[16]; int i; for (i = 0; i < 16; ++i) memset(block[i] = malloc(size), 0xA5, size); for (i = 0; i < 16; ++i) free(block[i]); }      // so that a new block is not all zero by chance
static char* Here() { char here; return &here; }                                                                                     // the height of the stack
extern "C" void __fastcall Function(void* self, void*, void* thing, long graphic_index);
#pragma comment(linker, "/alternatename:@Function@16=?AddAutoMarker@CMiniMapDisplay@@IAEXABVCThing@@J@Z")
struct Node { Node* next; Node* prev; char marker[16]; };
static char g_display[0xC0], g_thing[8]; static Node g_end; static int g_alive;
extern "C" void* __fastcall Construct(void* self) { At<void*>(self, 4) = 0; ++g_alive; Log("construct"); return self; }
extern "C" void* __fastcall GetItem(void* self) { Log("get"); return At<void*>(self, 4); }
extern "C" void __fastcall SetItem(void* self, void*, void* item) { At<void*>(self, 4) = item; Log("set"); }
extern "C" void __fastcall Destroy(void* self) { CHECK(At<void*>(self, 4) == g_thing); At<void*>(self, 4) = 0; --g_alive; Log("destroy"); }
#pragma comment(linker, "/alternatename:??0CBaseIntelligentPointer@@QAE@XZ=@Construct@4")
#pragma comment(linker, "/alternatename:?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ=@GetItem@4")
#pragma comment(linker, "/alternatename:?SetPItem@CBaseIntelligentPointer@@QAEXPAVCBaseObject@@@Z=@SetItem@12")
#pragma comment(linker, "/alternatename:??1CBaseIntelligentPointer@@UAE@XZ=@Destroy@4")
int main()
{
    char* const level = Here();
    static const long index[] = { 1, 7, 0, -1, 0x7FFFFFFF, (long)0x80000000, 300 };
    for (int round = 0; round < 4; ++round) {
        memset(g_display, 0x5A, sizeof g_display); At<Node*>(g_display, 0x20) = &g_end; g_end.next = g_end.prev = &g_end; Node* last = &g_end; g_alive = 0;
        for (int i = 0; i < 7; ++i) {
            Dirty(); Litter(0x18); Function(g_display, 0, g_thing, index[i]);
            if (index[i] <= 0) { EXPECT(""); CHECK(g_end.prev == last && last->next == &g_end); continue; }
            EXPECT("construct set construct get set destroy "); Node* made = g_end.prev;
            CHECK(made != last && last->next == made && made->prev == last && made->next == &g_end && _msize(made) == 0x18);
            CHECK(At<void*>(made->marker, 4) == g_thing && At<long>(made->marker, 8) == index[i] && At<unsigned char>(made->marker, 12) == 1); last = made;
        }
        CHECK(g_alive == 4 && At<Node*>(g_display, 0x20) == &g_end); for (int b = 0; b < 0xC0; ++b) if (b < 0x20 || b > 0x23) CHECK(g_display[b] == 0x5A);
        while (g_end.next != &g_end) { Node* gone = g_end.next; g_end.next = gone->next; free(gone); }
    }
    CHECK(Here() == level);
    printf(g_fails ? "0082a500_TEST FAIL\n" : "0082a500_TEST PASS\n");
    return g_fails ? 1 : 0;
}
