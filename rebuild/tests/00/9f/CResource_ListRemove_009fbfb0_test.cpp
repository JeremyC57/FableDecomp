// Behaviour test for 0x009FBFB0: CResource::ListRemove() -- takes the resource out of its list
// Each of five resources in a ring, a neighbour before or behind that no longer points back, and a resource that stands in no list; every byte of all five.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
extern "C" void __cdecl Unused() { printf("unexpected call\n"); exit(1); }                                  // what only other functions of the file use
#pragma comment(linker, "/alternatename:?GFGetTime@@YINXZ=_Unused")
#pragma comment(linker, "/alternatename:?ResourceAbortingEnabled@CResourceBank@@0_NA=_Unused")
extern "C" void __fastcall Function(void* resource);
#pragma comment(linker, "/alternatename:@Function@4=?ListRemove@CResource@@AAEXXZ")

struct Resource { long First; long Unused; void* List; Resource* Before; Resource* After; long Size; long Last; };
static Resource g_resources[5], g_want[5];
static void Fill() { memset(g_resources, 0x5A, sizeof g_resources); for (int i = 0; i < 5; ++i) { g_resources[i].Before = &g_resources[(i + 4) % 5]; g_resources[i].After = &g_resources[(i + 1) % 5]; g_resources[i].Size = 100 + i; } }
static void Expect(int i)                                                   // the model: the neighbours are joined only when both still point at the resource
{
    memcpy(g_want, g_resources, sizeof g_want); Resource& r = g_resources[i]; if (!r.After) return; int b = (int)(r.Before - g_resources), a = (int)(r.After - g_resources);
    if (r.Before->After == &r && r.After->Before == &r) { g_want[b].After = r.After; g_want[a].Before = r.Before; } g_want[i].Before = g_want[i].After = 0;
}

int main()
{
    for (int i = 0; i < 5; ++i) for (int k = 0; k < 5; ++k) {
        Fill(); Resource& r = g_resources[i]; if (k & 1) r.Before->After = &g_resources[(i + 3) % 5]; if (k & 2) r.After->Before = &g_resources[(i + 3) % 5]; if (k == 4) r.After = 0;
        Expect(i); Function(&r); CHECK(!memcmp(g_want, g_resources, sizeof g_want)); if (k == 4) CHECK(r.Before != 0);
    }
    printf(g_fails ? "009fbfb0_TEST FAIL\n" : "009fbfb0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
