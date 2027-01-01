extern "C" void* __fastcall RowConstructor(void* self);
#pragma comment(linker, "/alternatename:@RowConstructor@4=??0C3DMeshObject@@QAE@XZ")
namespace row_object {
static bool RowIsRight()
{
    for (int i = 0; i < 16; ++i) {
        unsigned char memory[0x80]; memset(memory, 0xCD, sizeof memory); void** words = (void**)memory; g_base_made = 0;
        if (RowConstructor(memory) != memory || g_base_made != 1 || words[2] || words[3] || memory[0x40]) return Wrong("the constructor", i);
        for (int k = 4; k < 0x80; ++k) if (memory[k] != 0xCD && !(k >= 8 && k < 0x10) && k != 0x40) return Wrong("the constructor wrote too much", i);
        if (!EndIsRight(memory, words + 2, i & 3, i >> 2, i)) return false;
    }
    return true;
}
}
