// CEngineLandscapeRenderer::AddFrameForegroundTexturesUsed(const unsigned short* textures, long count, float priority) -- clamp the
//   priority to >= 0; for each texture index grow the per-texture priority (fill -1.0f) and flag (fill 0) vectors to cover it; the
//   first use this frame (priority < 0) appends the index to the used list and stores the priority, later uses keep the minimum.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B67EC0, 422 bytes (+int3), __fastcall `ret 0xc`; caller CEngineLandscapePatch::LoadTextures 0x00BF4130.
// Callees: memmove 0x00BFEAE6 (STLport erase/__copy_trivial, twice), vector<float>::_M_fill_insert 0x00441020,
//   vector<unsigned char>::_M_fill_insert 0x00485F3A, vector<unsigned long>::_M_insert_overflow 0x00464ACE.
// Layout: local model. engine/CEngineLandscapeRenderer.h (Ego_r.pdb) has MeshBuilder over +0x1c..+0xcf4; the TLC build keeps three
//   STLport vectors at +0x68c (used list), +0x698 (priorities), +0x6a4 (flags) -- names descriptive.
// Earlier tries (texture types, tag ctor forms, push_back by value) are in the pending differ header.
// Naming (naming wave 22, DECISIONS_W21_RESOLVED): the three vectors are STLport std::vector<unsigned long> / <float> / <unsigned char> (were one hand CVector<T>); the callees carry their STLport spellings.
// Inline-budget: noinline by switch (FABLE_RETAIL_CTHREADEDFILE_ULONG_OVERFLOW_PASS30: auto_inline(off) round the size body) -- vector<unsigned long>::_M_insert_overflow
//   is called, never expanded (home 0x00464ACE, size code); its body must stay in sight: only declared, the bytes of this row differ.
#define FABLE_RETAIL_CTHREADEDFILE_ULONG_OVERFLOW_PASS30   // 0x00464ACE
#define FABLE_RETAIL_QUICK_MENU_PAIR_ALLOCATE_PASS27        // 0x00464ACE expands allocate (180 bytes, not 188, without it)
#include "rebuild_abi.h"
#include "fable_compiler.h"
#include "stlport/fable_containers.h"

class CEngineLandscapeRenderer {
public:
    unsigned char                 _pad000[0x68c];
    std::vector<unsigned long>    FrameForegroundTexturesUsed;        // +0x68c
    std::vector<float>            FrameForegroundTexturePriorities;   // +0x698
    std::vector<unsigned char>    FrameForegroundTextureFlags;        // +0x6a4
    void AddFrameForegroundTexturesUsed(const unsigned short* textures, long count, float priority);
};

void CEngineLandscapeRenderer::AddFrameForegroundTexturesUsed(const unsigned short* textures, long count, float priority)
{
    if (priority < 0.0f)
        priority = 0.0f;
    for (long i = 0; i < count; ++i) {
        int texture = textures[i];
        if (texture >= FrameForegroundTexturePriorities.size()) {
            FrameForegroundTexturePriorities.resize(texture + 1, -1.0f);
            FrameForegroundTextureFlags.resize(texture + 1, 0);
        }
        if (FrameForegroundTexturePriorities[texture] < 0.0f) {
            FrameForegroundTexturesUsed.push_back(texture);
            FrameForegroundTexturePriorities[texture] = priority;
        } else if (FrameForegroundTexturePriorities[texture] > priority)
            FrameForegroundTexturePriorities[texture] = priority;
    }
}