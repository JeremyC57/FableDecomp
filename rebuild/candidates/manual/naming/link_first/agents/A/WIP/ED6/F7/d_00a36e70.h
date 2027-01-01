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
