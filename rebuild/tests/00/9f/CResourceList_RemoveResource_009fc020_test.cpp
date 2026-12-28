// Behaviour test for 0x009FC020: CResourceList::RemoveResource(resource) -- takes the resource out of the list, and its size out of the sum
// Each of five resources in a ring, with neighbours that point back or not; every byte of the five and of the list.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void __cdecl Unused() { printf("unexpected call\n"); exit(1); }                                  // what only other functions of the file use
#pragma comment(linker, "/alternatename:?GFGetTime@@YINXZ=_Unused")
#pragma comment(linker, "/alternatename:?ResourceAbortingEnabled@CResourceBank@@0_NA=_Unused")
extern "C" void __fastcall Function(void* list, void* edx, void* resource);
#pragma comment(linker, "/alternatename:@Function@12=?RemoveResource@CResourceList@@QAEXAAVCResource@@@Z")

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
        char list[0x40], want[sizeof list]; memset(list, 0x5A, sizeof list); At<long>(list, 0x20) = 7 + k; At<long>(list, 0x24) = 9000; memcpy(want, list, sizeof want); At<long>(want, 0x20) = 6 + k; At<long>(want, 0x24) = 9000 - (100 + i);
        Fill(); Resource& r = g_resources[i]; if (k & 1) r.Before->After = &g_resources[(i + 3) % 5]; if (k & 2) r.After->Before = &g_resources[(i + 3) % 5]; if (k == 4) r.After = 0;
        Expect(i); g_want[i].List = 0; Function(list, 0, &r); CHECK(!memcmp(g_want, g_resources, sizeof g_want)); CHECK(!memcmp(want, list, sizeof want));
    }
    printf(g_fails ? "009fc020_TEST FAIL\n" : "009fc020_TEST PASS\n");
    return g_fails ? 1 : 0;
}
