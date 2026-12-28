// Behaviour test for 0x00A24A70: C3DMeshInfo::PeekPhysicsMesh() -- the entry of the bank at the number of the physics mesh
// The bank is at +0x04 of the mesh, its table of meshes and animations at +0x380 of the bank.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" const void* __fastcall Function(const void* mesh);
#pragma comment(linker, "/alternatename:@Function@4=?PeekPhysicsMesh@C3DMeshInfo@@QBEPBVCPhysicsMeshInfo@@XZ")
int main()
{
    char mesh[0x60], bank[0x400]; void* table[20]; for (int i = 0; i < 20; ++i) table[i] = i % 5 ? (void*)(0x1000 + i) : 0; memset(bank, 0x5A, sizeof bank); At<void*>(bank, 0x380) = table + 2;
    for (long index = -2; index < 18; ++index) { memset(mesh, 0x5A, sizeof mesh); At<void*>(mesh, 4) = bank; At<long>(mesh, 0x3C) = index; CHECK(Function(mesh) == table[index + 2]); }
    printf(g_fails ? "00a24a70_TEST FAIL\n" : "00a24a70_TEST PASS\n");
    return g_fails ? 1 : 0;
}
