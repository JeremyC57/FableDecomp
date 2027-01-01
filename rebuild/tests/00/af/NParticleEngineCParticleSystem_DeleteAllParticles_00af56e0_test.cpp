// Behaviour test for 0x00AF56E0 CParticleSystem::DeleteAllParticles: links the row's object. Every particle of the list is cleared (its primitive handles ended, its id lists freed), deleted and taken out of the list; the number goes down with each and is 0 at the end.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#pragma comment(linker, "/alternatename:??0CBaseClass@@QAE@XZ=@NewBase@4")
#pragma comment(linker, "/alternatename:??1CBaseClass@@UAE@XZ=@EndBase@4")
#pragma comment(linker, "/alternatename:??4?$vector@JV?$allocator@J@std@@@std@@QAEAAV01@ABV01@@Z=_Never")
#pragma comment(linker, "/alternatename:??_GCEnginePrimitiveHandle@@UAEPAXI@Z=_Never")
#pragma comment(linker, "/alternatename:@Row@4=?DeleteAllParticles@CParticleSystem@NParticleEngine@@QAEXXZ")
#define WANT(x) do { if (!(x)) { if (++g_bad < 20) printf("line %d: %s\n", __LINE__, #x); } } while (0)
static int g_bad;
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void __cdecl Never() { printf("a function that this row does not call\n"); exit(1); }
struct Block { char* at; size_t size; bool live; };                   // malloc and free of this program: every block is written down, a wrong free is counted
static Block g_blocks[4096]; static int g_count, g_wrong; static double g_room[32768], g_first[65536]; static size_t g_used, g_firstUsed; static bool g_on;
extern "C" void* __cdecl malloc(size_t size)
{
    if (!g_on) { char* p = (char*)g_first + g_firstUsed; g_firstUsed += (size + 15) & ~15u; return p; }   // the C library's own, before the first NewHeap
    char* at = (char*)g_room + g_used; g_used += (size + 31) & ~15u; memset(at, 0xCD, size);
    Block b = { at, size, true }; g_blocks[g_count++] = b; return at;
}
extern "C" void __cdecl free(void* p)
{
    if (!p || !g_on) return;
    for (int i = 0; i < g_count; ++i) if (g_blocks[i].at == p && g_blocks[i].live) { g_blocks[i].live = false; memset(p, 0xDD, g_blocks[i].size); return; }
    ++g_wrong;
}
static int Live() { int n = 0; for (int i = 0; i < g_count; ++i) n += g_blocks[i].live; return n; }
static void NewHeap() { if (!g_on) setvbuf(stdout, 0, _IONBF, 0); g_on = true; g_count = g_wrong = 0; g_used = 0; }
static int g_bases, g_deleted; extern "C" void* __fastcall NewBase(void* self) { ++g_bases; return self; } extern "C" void __fastcall EndBase(void*) { --g_bases; }
struct Primitive { void* const* Table; long References; }; struct Handle { const void* Table; Primitive* Item; }; struct List { long *First, *Last, *End; }; struct Node { Node *Next, *Previous; char* Item; };
static int g_ended, g_cleared, g_gone; static void __fastcall Delete(Primitive* self) { WANT(self->References == 0); ++g_gone; } static void __fastcall Released(Primitive*, int, Handle*) { }
static void* const g_primitiveTable[4] = { (void*)Never, (void*)Delete, (void*)Never, (void*)Released };
static void* __fastcall EndHandle(Handle* self, int, unsigned int flags) { WANT(flags == 0); if (self->Item && --self->Item->References == 0) Delete(self->Item); self->Item = 0; ++g_ended; return self; }
static void* const g_handleTable[1] = { (void*)EndHandle }; static char g_system[0x60]; static char* g_things[4]; static Node* g_list;
static void __fastcall ClearChild(void*, int, const Handle* parent, long id) { WANT(parent->Item != 0 && id == 40); ++g_cleared; }
static void* __fastcall End(char* self, int, unsigned int flags) { WANT(flags == 1 && self == g_list->Next->Item && At<char*>(self, 0x88) == At<char*>(self, 0x84) && At<char*>(self, 0x94) == At<char*>(self, 0x90)); ++g_deleted; free(At<void*>(self, 0x84)); free(At<void*>(self, 0x90)); free(self); return self; }
static void* const g_thingTable[1] = { (void*)End };
extern "C" void __fastcall Row(void* self);
int main()
{
    static void* table[40]; static void* engine = table; int i, k; for (i = 0; i < 40; ++i) table[i] = (void*)Never; table[30] = (void*)ClearChild;
    for (int n = 0; n < 5; ++n) for (int mask = 0; mask < 1 << 2 * n; ++mask) for (int counted = 0; counted < 2; ++counted) {            // per thing: 1 an id, 2 a primitive, 3 both; 0 no list
        NewHeap(); memset(g_system, 0x21, sizeof g_system); Node list, *last = &list; Primitive primitives[4]; int lists = 0, held = 0; list.Next = list.Previous = &list; g_list = &list; At<Node*>(g_system, 0x1C) = &list; At<long>(g_system, 0x48) = counted ? n : 9; At<void*>(g_system, 8) = &engine;
        for (i = 0; i < n; ++i) {
            int kind = mask >> 2 * i & 3; Node* node = (Node*)malloc(12); char* thing = g_things[i] = (char*)malloc(0xA0); memset(thing, 0, 0xA0); At<const void*>(thing, 0) = g_thingTable; node->Item = thing; node->Previous = last; node->Next = &list; last->Next = node; list.Previous = last = node;
            primitives[i].Table = g_primitiveTable; primitives[i].References = 1;
            if (kind) { ++lists; List* l = (List*)malloc(12); At<List*>(thing, 0x84) = l; At<List*>(thing, 0x84 + 4) = At<List*>(thing, 0x84 + 8) = l + 1; l->First = (long*)malloc(4); l->First[0] = 40; l->End = l->First + 1; l->Last = l->First + (kind & 1); }
            if (kind & 2) { ++held; Handle* h = (Handle*)malloc(8); At<Handle*>(thing, 0x90) = h; At<Handle*>(thing, 0x90 + 4) = At<Handle*>(thing, 0x90 + 8) = h + 1; h->Table = g_handleTable; h->Item = primitives + i; }
        }
        g_ended = g_cleared = g_gone = g_deleted = g_bases = 0; Row(g_system); int both = 0; for (i = 0; i < n; ++i) both += (mask >> 2 * i & 3) == 3;
        WANT(list.Next == &list && list.Previous == &list && At<long>(g_system, 0x48) == 0 && g_deleted == n && Live() == 0 && !g_wrong); WANT(g_gone == held && g_ended == held && g_cleared == both && g_bases == 0);
        for (k = 0; k < 0x60; ++k) WANT(k >= 8 && k < 12 || k >= 0x1C && k < 0x1C + 4 || k >= 0x48 && k < 0x48 + 4 || g_system[k] == 0x21);
    }
    printf(g_bad ? "00af56e0_TEST FAIL\n" : "00af56e0_TEST PASS\n");
    return g_bad ? 1 : 0;
}
