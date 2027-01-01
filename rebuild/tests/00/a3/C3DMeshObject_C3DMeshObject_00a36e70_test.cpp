// ---- the row's own object: the deleting destructor of C3DMeshObject ---------------------------------------------------------------------
// The test lets the row's constructor make the object and then ends it through slot 0 of the table that the constructor wrote, as `delete` does.
// What stands outside the object (the base class, the destructors, operator delete) is played by the functions below; they count their calls.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
namespace row_object {
static int g_base_made, g_base_ended, g_freed; static void* g_last_freed;
static bool Wrong(const char* what, int number) { printf("row object: %s (case %d)\n", what, number); return false; }
typedef void* (__fastcall* SlotZero)(void* self, int, unsigned int flags);
static void* EndBySlotZero(void* object, unsigned int flags) { return (**(SlotZero**)object)(object, 0, flags); }
}
void __cdecl operator delete(void* p) { if (p) { ++row_object::g_freed; row_object::g_last_freed = p; } }   // the memory stays, so that it can be looked at
extern "C" void* __fastcall RowBaseMade(void* self) { ++row_object::g_base_made; return self; }              // CBaseClass::CBaseClass 0x0099A2D0
extern "C" void __fastcall RowBaseEnded(void*) { ++row_object::g_base_ended; }                                // CBaseClass::~CBaseClass 0x0099A2E0
#pragma comment(linker, "/alternatename:??0CBaseClass@@QAE@XZ=@RowBaseMade@4")
#pragma comment(linker, "/alternatename:??1CBaseClass@@UAE@XZ=@RowBaseEnded@4")
namespace row_object {
struct Block { unsigned long RefCount; void (__fastcall* DeleteFunc)(void*); void* Data; };
static int g_data_deleted; static void* g_last_data;
static void __fastcall DeleteData(void* data) { ++g_data_deleted; g_last_data = data; }
static void GiveBack(void** pointer)                                 // ~CCountedPointer: pointer[0] the data, pointer[1] the count block
{
    Block* block = (Block*)pointer[1];
    if (block && --block->RefCount == 0) { block->DeleteFunc(block->Data); operator delete(block); }
    pointer[0] = pointer[1] = 0;
}
// `object` is ready and holds the counted pointer at `pointer`. flags: 0 and 2 leave the memory alone, 1 and 3 give it back.
static bool EndIsRight(void* object, void** pointer, unsigned int flags, unsigned long references, int number)
{
    Block block = { references, DeleteData, &number };
    pointer[0] = references ? &number : 0; pointer[1] = references ? &block : 0;
    g_base_ended = g_freed = g_data_deleted = 0; g_last_freed = g_last_data = 0;
    if (EndBySlotZero(object, flags) != object) return Wrong("slot 0 does not return the object", number);
    if (references && block.RefCount != references - 1) return Wrong("the counted pointer was not given back", number);
    if (g_data_deleted != (references == 1) || (references == 1 && g_last_data != &number)) return Wrong("the data was not deleted once at the last reference", number);
    if (g_base_ended != 1) return Wrong("the base class was not ended once", number);
    if (g_freed != (int)(references == 1) + (int)(flags & 1) || ((flags & 1) && g_last_freed != object)) return Wrong("the wrong memory was given back", number);
    return true;
}
}
extern "C" void __fastcall RowMeshEnded(void** self) { row_object::GiveBack(self + 2); RowBaseEnded(self); }   // C3DMeshObject::~C3DMeshObject 0x004C3200
#pragma comment(linker, "/alternatename:??1C3DMeshObject@@UAE@XZ=@RowMeshEnded@4")
extern "C" void* __fastcall RowConstructor(void* self, int, const void* info, const float* position, const float* axes, float scale);
#pragma comment(linker, "/alternatename:@RowConstructor@24=??0C3DMeshObject@@QAE@PBVC3DMeshInfo@@ABVC3DVector@@ABVCRightHandedSet@@M@Z")
namespace row_object { static int g_steps; static const void* g_step[8]; static float g_step_scale; }
extern "C" void __fastcall RowSetMesh(void* self, int, const void* info)                                          // 0x00A36010
{
    if (row_object::g_steps < 7) { row_object::g_step[row_object::g_steps++] = self; row_object::g_step[row_object::g_steps++] = info; }
}
extern "C" void __fastcall RowSetMatrix(void* self, int, const float* position, const float* axes, float scale)    // 0x00A357B0
{
    if (row_object::g_steps < 6) { row_object::g_step[row_object::g_steps++] = self; row_object::g_step[row_object::g_steps++] = position; row_object::g_step[row_object::g_steps++] = axes; }
    row_object::g_step_scale = scale;
}
#pragma comment(linker, "/alternatename:?SetMesh@C3DMeshObject@@QAEXPBVC3DMeshInfo@@@Z=@RowSetMesh@12")
#pragma comment(linker, "/alternatename:?SetPositionMatrix@C3DMeshObject@@QAEXABVC3DVector@@ABVCRightHandedSet@@M@Z=@RowSetMatrix@20")
namespace row_object {
static bool RowIsRight()
{
    for (int i = 0; i < 16; ++i) {
        unsigned char memory[0x80]; memset(memory, 0xCD, sizeof memory); void** words = (void**)memory; float position[3] = { 1, 2, 3 }, axes[6] = { 0, 0, 1, 0, 1, 0 };
        g_base_made = g_steps = 0;
        if (RowConstructor(memory, 0, &i, position, axes, 1.5f) != memory || g_base_made != 1 || words[2] || words[3] || memory[0x40] || *(float*)(memory + 0x74) != 1.5f) return Wrong("the constructor", i);
        if (g_steps != 5 || g_step[0] != memory || g_step[1] != &i || g_step[2] != memory || g_step[3] != position || g_step[4] != axes || g_step_scale != 1.5f) return Wrong("the steps of the constructor", i);
        for (int k = 4; k < 0x80; ++k) if (memory[k] != 0xCD && !(k >= 8 && k < 0x10) && k != 0x40 && !(k >= 0x74 && k < 0x78)) return Wrong("the constructor wrote too much", i);
        if (!EndIsRight(memory, words + 2, i & 3, i >> 2, i)) return false;
    }
    return true;
}
}
// ---- the model of the function, as before ---------------------------------------------------------------------------------------------------
#include <cstdio>
struct V { float X, Y, Z; };
struct R { V a, b; };
static int g_order[2]; static int g_n = 0;
struct CP { void* a; void* b; CP() : a(0), b(0) {} };
struct Base { virtual void v00() {} Base() {} };
struct M : Base {
    virtual void v00() {}
    void* info; CP mesh; float pm[12]; bool inv; float ipm[12]; float scale;
    M(void* i, const V& p, const R& r, float s) : Base(), mesh(), inv(false), scale(s) { SetMesh(i); SetPos(p, r, s); }
    void SetMesh(void* i) { info = i; g_order[g_n++] = 1; }
    void SetPos(const V& p, const R&, float s) { pm[0] = p.X * s; g_order[g_n++] = 2; }
};
int main()
{
    if (!row_object::RowIsRight()) { std::printf("00a36e70_TEST FAIL\n"); return 1; }
    V p = { 2.0f, 0, 0 }; R r = { { 0, 0, 1 }, { 0, 1, 0 } }; int tag = 7;
    M m(&tag, p, r, 3.0f);
    if (m.info != &tag || m.mesh.a || m.mesh.b || m.inv || m.scale != 3.0f || m.pm[0] != 6.0f || g_order[0] != 1 || g_order[1] != 2) {
        std::printf("00a36e70_TEST FAIL\n"); return 1;
    }
    std::printf("00a36e70_TEST PASS\n");
    return 0;
}