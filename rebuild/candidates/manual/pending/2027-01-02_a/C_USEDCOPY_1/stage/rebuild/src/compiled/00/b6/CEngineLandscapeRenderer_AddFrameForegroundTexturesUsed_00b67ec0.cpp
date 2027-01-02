// CEngineLandscapeRenderer::AddFrameForegroundTexturesUsed(const unsigned short* textures, long count, float priority) -- clamp the
//   priority to >= 0; for each texture index grow the per-texture priority (fill -1.0f) and flag (fill 0) vectors to cover it; the
//   first use this frame (priority < 0) appends the index to the used list and stores the priority, later uses keep the minimum.
// Leaf: ?AddFrameForegroundTexturesUsed@CEngineLandscapeRenderer@@QAEXPBGJM@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B67EC0, 422 bytes (+int3), __fastcall `ret 0xc`; caller CEngineLandscapePatch::LoadTextures 0x00BF4130.
// Callees: memmove 0x00BFEAE6 (STLport erase/__copy_trivial, twice), vector<float>::_M_fill_insert 0x00441020,
//   vector<unsigned char>::_M_fill_insert 0x00485F3A, vector<unsigned long>::_M_insert_overflow 0x00464ACE.
// Layout: engine/CEngineLandscapeRenderer.h. The three vectors are FastForegroundTextureLoadInfo (+0x68c, names of Ego_r.pdb): TexturesUsedThisFrame (the used list), TextureIDToMinPatchDistanceSquared
//   (+0x698, the priorities; -1 is unset) and CurrentTextureLODLevels (+0x6a4, the flags).
// Earlier tries (texture types, tag ctor forms, push_back by value) are in the pending differ header.
// Naming (naming wave 22, DECISIONS_W21_RESOLVED): the three vectors are STLport std::vector<unsigned long> / <float> / <unsigned char> (were one hand CVector<T>); the callees carry their STLport spellings.
// Inline-budget: noinline by switch (FABLE_RETAIL_CTHREADEDFILE_ULONG_OVERFLOW_PASS30: auto_inline(off) round the size body) -- vector<unsigned long>::_M_insert_overflow
//   is called, never expanded (home 0x00464ACE, size code); its body must stay in sight: only declared, the bytes of this row differ.
#define FABLE_RETAIL_CTHREADEDFILE_ULONG_OVERFLOW_PASS30   // 0x00464ACE
#define FABLE_RETAIL_QUICK_MENU_PAIR_ALLOCATE_PASS27        // 0x00464ACE expands allocate (180 bytes, not 188, without it)
#include "rebuild_abi.h"
#include "fable_compiler.h"
#define FABLE_RETAIL_CENGINELANDSCAPERENDERER
#define FABLE_RETAIL_CENGINELANDSCAPERENDERER_ADDFRAMEFOREGROUNDTEXTURESUSED
#include "engine/CEngineLandscapeRenderer.h"


void CEngineLandscapeRenderer::AddFrameForegroundTexturesUsed(const unsigned short* textures, long count, float priority)
{
    if (priority < 0.0f)
        priority = 0.0f;
    for (long i = 0; i < count; ++i) {
        int texture = textures[i];
        if (texture >= FastForegroundTextureLoadInfo.TextureIDToMinPatchDistanceSquared.size()) {
            FastForegroundTextureLoadInfo.TextureIDToMinPatchDistanceSquared.resize(texture + 1, -1.0f);
            FastForegroundTextureLoadInfo.CurrentTextureLODLevels.resize(texture + 1, 0);
        }
        if (FastForegroundTextureLoadInfo.TextureIDToMinPatchDistanceSquared[texture] < 0.0f) {
            FastForegroundTextureLoadInfo.TexturesUsedThisFrame.push_back(texture);
            FastForegroundTextureLoadInfo.TextureIDToMinPatchDistanceSquared[texture] = priority;
        } else if (FastForegroundTextureLoadInfo.TextureIDToMinPatchDistanceSquared[texture] > priority)
            FastForegroundTextureLoadInfo.TextureIDToMinPatchDistanceSquared[texture] = priority;
    }
}
