// Behaviour test for 0x009FC250: CResourceList::ProcessLoadingQueue(use time limit, end time) -- takes the loaded resources, and those whose loading may be given up, out of the list
// Four resources in every combination of loaded and to be given up, with giving up allowed or not and several time limits, against a plain model; the last resource without a successor; a link that does not fit.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void __fastcall Function(void* list, void* edx, bool useTimeLimit, double endTime);
#pragma comment(linker, "/alternatename:@Function@20=?ProcessLoadingQueue@CResourceList@@QAEX_NN@Z")
struct Resource { void** Table; long Unused; void* List; Resource* Before; Resource* After; long Size; long LastFrame; long Number; bool GiveUp, Loaded, Once; };
static char g_list[0x40]; static Resource g_resources[4]; static double g_time; extern "C" { bool g_abortingEnabled; } static long g_count, g_memory;
static void LogOf(const char* what, const Resource* resource) { sprintf(g_log + strlen(g_log), "%s%ld ", what, resource->Number); }
static bool __fastcall IsLoaded(Resource* resource) { LogOf("loaded?", resource); if (resource->Once && !resource->List) return false; return resource->Loaded; }
static bool __fastcall CanGiveUp(Resource* resource, void*, long frames) { LogOf("giveup?", resource); CHECK(frames == 900 - resource->LastFrame); return resource->GiveUp; }
static void Out(Resource* resource) { CHECK(!resource->List && !resource->Before && !resource->After); --g_count; g_memory -= resource->Size; CHECK(At<long>(g_list, 0x20) == g_count && At<long>(g_list, 0x24) == g_memory); }
static void __fastcall OnLoaded(Resource* resource) { LogOf("loaded", resource); Out(resource); }
static void __fastcall OnGivenUp(Resource* resource) { LogOf("givenup", resource); Out(resource); }
static void __fastcall Wrong(void*) { CHECK(false); }
extern "C" double __fastcall Time() { Log("time"); return g_time += 1.0; }
#pragma comment(linker, "/alternatename:?GFGetTime@@YINXZ=@Time@0")
#pragma comment(linker, "/alternatename:?ResourceAbortingEnabled@CResourceBank@@0_NA=_g_abortingEnabled")
static void* g_table[8]; static Resource* const g_head = (Resource*)(g_list + 4);
static void Fill(int count)
{
    memset(g_list, 0x5A, sizeof g_list); At<long>(g_list, 0x20) = g_count = 10; At<long>(g_list, 0x24) = g_memory = 5000; At<long>(g_list, 0x2C) = 900; Resource* before = g_head; g_time = 0.0;
    for (int i = 0; i < count; ++i) { Resource& r = g_resources[i]; r.Table = g_table; r.List = g_list; r.Size = 100 + i * 11; r.LastFrame = 800 + i; r.Number = i; r.Once = false; r.Before = before; before->After = &r; before = &r; }
    before->After = g_head; g_head->Before = before;
}
int main()
{
    for (int i = 0; i < 8; ++i) g_table[i] = (void*)Wrong; g_table[4] = (void*)IsLoaded; g_table[5] = (void*)OnLoaded; g_table[6] = (void*)CanGiveUp; g_table[7] = (void*)OnGivenUp;
    for (int k = 0; k < 256; ++k) for (int aborting = 0; aborting < 2; ++aborting) for (int limit = 0; limit < 6; ++limit) for (int count = 0; count < 5; count += 2) {
        Fill(count); for (int i = 0; i < count; ++i) { g_resources[i].GiveUp = (k >> i & 1) != 0; g_resources[i].Loaded = (k >> (4 + i) & 1) != 0; } g_abortingEnabled = aborting != 0;
        char expected[1000] = ""; int left[4], n = count, at = 0, time = 0; double end = limit * 1.5; for (i = 0; i < count; ++i) left[i] = i;       // the model: after each one taken out it starts again
        while (at < n) {
            if (limit) { strcat(expected, "time "); if (++time > end) break; }
            Resource& r = g_resources[left[at]]; bool out = false; if (aborting) { sprintf(expected + strlen(expected), "giveup?%ld ", r.Number); if (r.GiveUp) { sprintf(expected + strlen(expected), "givenup%ld ", r.Number); out = true; } }
            if (!out) { sprintf(expected + strlen(expected), "loaded?%ld ", r.Number); if (r.Loaded) { sprintf(expected + strlen(expected), "loaded%ld ", r.Number); out = true; } }
            if (out) { --n; for (i = at; i < n; ++i) left[i] = left[i + 1]; at = 0; } else ++at;
        }
        Function(g_list, 0, limit != 0, end); EXPECT(expected); Resource* before = g_head; for (i = 0; i < n; ++i) { Resource* r = before->After; CHECK(r == &g_resources[left[i]] && r->Before == before && r->List == g_list); before = r; } CHECK(before->After == g_head && g_head->Before == before && At<long>(g_list, 0x20) == 10 - (count - n));
    }
    g_abortingEnabled = false; Fill(1); g_resources[0].Loaded = false; g_resources[0].After = 0; Function(g_list, 0, false, 0.0); EXPECT("loaded?0 "); CHECK(g_resources[0].List == g_list && g_head->After == &g_resources[0]);     // no successor: the end
    for (int side = 0; side < 2; ++side) {                                 // a neighbour that does not point back: its links stay, the resource loses its own
        Resource other; memset(&other, 0, sizeof other); Fill(1); g_resources[0].Loaded = g_resources[0].Once = true; if (side) g_resources[0].After = &other; else g_resources[0].Before = &other;
        Function(g_list, 0, false, 0.0); EXPECT("loaded?0 loaded0 loaded?0 "); CHECK(g_head->After == &g_resources[0] && g_head->Before == &g_resources[0] && !other.After && !other.Before && !g_resources[0].After && !g_resources[0].Before);
    }
    printf(g_fails ? "009fc250_TEST FAIL\n" : "009fc250_TEST PASS\n");
    return g_fails ? 1 : 0;
}
