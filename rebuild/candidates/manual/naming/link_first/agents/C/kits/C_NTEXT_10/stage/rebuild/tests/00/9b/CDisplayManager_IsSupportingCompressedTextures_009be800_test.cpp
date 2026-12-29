// Behaviour test for 0x009BE800 CDisplayManager::IsSupportingCompressedTextures(): asks Direct3D for DXT1 textures in the current mode, linked with the row object.
#include <cstdio>
class CDisplayManager { public: bool IsSupportingCompressedTextures(); };     // the row
static long g_ret = 0; static void* g_seen[7];
static long __stdcall CheckDeviceFormat(void* d3d, void* adapter, void* type, void* format, void* usage, void* resource, void* wanted)
{
    void* seen[7] = { d3d, adapter, type, format, usage, resource, wanted }; for (int i = 0; i < 7; ++i) g_seen[i] = seen[i];
    return g_ret;
}

int main()
{
    static void* table[16]; table[10] = (void*)&CheckDeviceFormat; void* d3d[1] = { table }; static void* words[0x80];
    words[0x54 / 4] = d3d; words[0x5c / 4] = (void*)11; words[0x60 / 4] = (void*)22; words[0x1c4 / 4] = (void*)33;
    CDisplayManager* manager = (CDisplayManager*)words;
    bool ok = manager->IsSupportingCompressedTextures();
    ok &= g_seen[0] == d3d && g_seen[1] == (void*)22 && g_seen[2] == (void*)11 && g_seen[3] == (void*)33 && g_seen[4] == 0 && g_seen[5] == (void*)3 && g_seen[6] == (void*)0x31545844;
    g_ret = 7; ok &= manager->IsSupportingCompressedTextures();
    g_ret = -1; ok &= !manager->IsSupportingCompressedTextures();
    std::printf(ok ? "CDisplayManager_009be800_TEST PASS\n" : "009be800_TEST FAIL\n");
    return ok ? 0 : 1;
}
