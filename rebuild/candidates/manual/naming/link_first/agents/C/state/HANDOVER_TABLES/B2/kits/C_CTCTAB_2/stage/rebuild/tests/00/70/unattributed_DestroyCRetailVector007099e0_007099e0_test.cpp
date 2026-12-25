// Behaviour test for 0x007099E0 std::vector<CEngineTextureDecal>::~vector(). It links the row's own object.
// Expected from Fable.exe: elements of 0x14 bytes; the block at +8 of each is freed when there is one, then the storage, when there is any.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <malloc.h>
#include <new>
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE           // the function under test is only declared here
#include "engine/CEngineTextureDecal.h"
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
// True while the block is allocated: the process heap knows a freed block no more.
extern "C" __declspec(dllimport) int __stdcall HeapValidate(void* heap, unsigned long flags, const void* block);
static bool Allocated(void* block) { return HeapValidate((void*)_get_heap_handle(), 0, block) != 0; }
typedef std::vector<CEngineTextureDecal> DecalVector;
struct Decal { long texture; long id; void* blends; void* blendsFinish; void* blendsEnd; };
int main()
{
    Decal* decals = (Decal*)calloc(4, sizeof(Decal)); void* block[4]; int i;
    for (i = 0; i < 4; ++i) block[i] = malloc(0x40);
    decals[0].blends = block[0]; decals[2].blends = block[2]; decals[3].blends = block[3];      // the second has none; the fourth lies behind the end
    Decal* words[3] = { decals, decals + 3, decals + 4 };
    ((DecalVector*)words)->~DecalVector();
    CHECK(sizeof(Decal) == 0x14 && !Allocated(block[0]) && Allocated(block[1]) && !Allocated(block[2]) && Allocated(block[3]) && !Allocated(decals));
    words[0] = words[1] = words[2] = 0;
    ((DecalVector*)words)->~DecalVector();
    CHECK(Allocated(block[1]) && Allocated(block[3]));
    if (g_fails) return 1;
    printf("007099e0_TEST PASS\n");
    return 0;
}
