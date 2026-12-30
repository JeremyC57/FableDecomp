// Behaviour test for 0x00A9AD00: C3DMeshFileLoader::AddChunkType asks the chunk type for a new chunk (virtual function 9), puts it into a counted pointer, registers that
// with the parent and returns a second one, in this order. The test links the object of the row; the row's unit is the file of a constructor, so the other functions it refers to share
// one stub, which must stay uncalled.
#include <cstdio>
#include <cstring>
struct Block { long RefCount; void (__fastcall* DeleteFunc)(void*); void* Data; };
struct Pointer { void* Data; Block* Info; };
struct Event { const char* What; const void* Where; const void* Value; };
static Event g_events[32];
static int g_count = 0, g_other = 0;
static void Note(const char* what, const void* where, const void* value) { if (g_count < 32) { g_events[g_count].What = what; g_events[g_count].Where = where; g_events[g_count].Value = value; } ++g_count; }
static const void* g_table[1];
static const void* g_new[4]; static char g_parent[16], g_loader[16];   // the new chunk: its class table holds the deleting destructor
static void* g_made; static long g_change; static Block g_block;
static void* __fastcall DeletingDestructor(void* chunk, int, unsigned int flags) { Note("deleting destructor", chunk, (const void*)flags); return chunk; }
static void* __fastcall CreateNewInstance(void* type) { Note("create", type, 0); return g_made; }
static void __fastcall WrongSlot(void*) { ++g_other; }
extern "C" void __fastcall RegisterType(void* parent, int, const Pointer* chunk)
{
    Note("register", parent, chunk->Data);
    if (chunk->Info != (chunk->Data ? &g_block : 0) || (chunk->Info && chunk->Info->RefCount != 1)) ++g_other;   // the first user
    if (chunk->Info) chunk->Info->RefCount += g_change;        // +1: the parent keeps the chunk
}
#pragma comment(linker, "/alternatename:?RegisterSubChunkType@CChunkedFileSuperChunk@@QAEXABV?$CCountedPointer@VCChunkedFileChunk@@@@@Z=@RegisterType@12")
extern "C" void __cdecl Unused() { ++g_other; }
#pragma comment(linker, "/alternatename:?InitNewInstance@CChunkedFileSuperChunk@@MBEPAVCChunkedFileChunk@@PAV2@@Z=_Unused")
#pragma comment(linker, "/alternatename:?CreateNewInstance@C3DMeshFileRootChunk@@UBEPAVCChunkedFileChunk@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?WriteToFile@CChunkedFileSuperChunk@@UBEXAAVCDataOutputStream@@AAVCChunkedFileSaver@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?ReadFromFile@CChunkedFileSuperChunk@@UAEXAAVCDataInputStream@@KAAVCChunkedFileLoader@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?GetAsSuperChunk@CChunkedFileSuperChunk@@UAEPAV1@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetAsSuperChunk@CChunkedFileSuperChunk@@UBEPBV1@XZ=_Unused")
#pragma comment(linker, "/alternatename:?IsUnknownType@CChunkedFileChunk@@UBEHXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsSuperChunk@CChunkedFileSuperChunk@@UBEHXZ=_Unused")
#pragma comment(linker, "/alternatename:?GetChunkInfo@CChunkedFileChunk@@UBE?BVCCharString@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetChunkDescription@C3DMeshFileRootChunk@@UBE?BVCCharString@@XZ=_Unused")
#pragma comment(linker, "/alternatename:??_GC3DMeshFileRootChunk@@UAEPAXI@Z=_Unused")
#pragma comment(linker, "/alternatename:??0CChunkedFileSuperChunk@@IAE@PBD@Z=_Unused")
#pragma comment(linker, "/alternatename:??1CChunkedFileSuperChunk@@UAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:??1CChunkedFileChunk@@UAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:?InitNewInstance@CChunkedFileChunk@@MBEPAV1@PAV1@@Z=_Unused")
#pragma comment(linker, "/alternatename:?CreateNewInstance@CMirroredTextureHighlightsChunk@@UBEPAVCChunkedFileChunk@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?WriteToFile@CMirroredTextureHighlightsChunk@@UBEXAAVCDataOutputStream@@AAVCChunkedFileSaver@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?ReadFromFile@CMirroredTextureHighlightsChunk@@UAEXAAVCDataInputStream@@KAAVCChunkedFileLoader@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?GetAsSuperChunk@CChunkedFileChunk@@UAEPAVCChunkedFileSuperChunk@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetAsSuperChunk@CChunkedFileChunk@@UBEPBVCChunkedFileSuperChunk@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?IsSuperChunk@CChunkedFileChunk@@UBEHXZ=_Unused")
#pragma comment(linker, "/alternatename:?GetChunkInfo@CMirroredTextureHighlightsChunk@@UBE?BVCCharString@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetChunkDescription@CMirroredTextureHighlightsChunk@@UBE?BVCCharString@@XZ=_Unused")
#pragma comment(linker, "/alternatename:??_GCMirroredTextureHighlightsChunk@@UAEPAXI@Z=_Unused")
#pragma comment(linker, "/alternatename:??0CChunkedFileChunk@@IAE@PBD@Z=_Unused")
#pragma comment(linker, "/alternatename:??_GC3DMeshFileLoader@@UAEPAXI@Z=_Unused")
#pragma comment(linker, "/alternatename:??0C3DMeshFileConvexVolumeChunk@@QAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:??0C3DMeshFileDummyObjectChunk@@QAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:??0C3DMeshFileHelperPointChunk@@QAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:??0C3DMeshFileMapChunk@@QAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:??0C3DMeshFileMaterialExtChunk@@QAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:??0C3DMeshFileEngineMaterialChunk@@QAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:??0C3DMeshFileMaterialChunk@@QAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:?RegisterClothSubChunkType@C3DMeshFileLoader@@QAEXABVCChunkedFileChunk@@@Z=_Unused")
#pragma comment(linker, "/alternatename:??1C3DMeshFileGroupChunk@@UAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:??0C3DMeshFileGroupChunk@@QAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:??1C3DMeshFileUniqueVerticesChunk@@UAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:??0C3DMeshFileUniqueVerticesChunk@@QAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:??1C3DMeshFileVerticesChunk@@UAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:??0C3DMeshFileVerticesChunk@@QAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:??1C3DMeshFileSmoothingGroupsChunk@@UAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:??0C3DMeshFileSmoothingGroupsChunk@@QAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:??1C3DMeshFileTrianglesChunk@@UAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:??0C3DMeshFileTrianglesChunk@@QAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:??0C3DMeshFileClothChunk@@QAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:??0C3DMeshFilePrimitiveChunk@@QAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:??0C3DMeshFileBoneChunk@@QAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:??0C3DMeshFileTransformationChunk@@QAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:??0C3DMeshFileHelpersChunk@@QAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:??0C3DMeshFileMaterialListChunk@@QAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:??0C3DMeshFileSubMeshChunk@@QAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:??0CChunkedFileLoader@@QAE@PBD@Z=_Unused")
#pragma comment(linker, "/alternatename:??1C3DMeshFileLoader@@UAE@XZ=_Unused")
void __cdecl operator delete(void* object) { Note("operator delete", object, 0); }
void* __cdecl operator new(unsigned int size) { Note("operator new", 0, (const void*)size); return &g_block; }
extern "C" Pointer* __fastcall AddChunkType(void* loader, int, Pointer* result, const void* type, void* parent);   // __thiscall with three arguments: the same registers and stack
#pragma comment(linker, "/alternatename:@AddChunkType@20=?AddChunkType@C3DMeshFileLoader@@AAE?AV?$CCountedPointer@VCChunkedFileChunk@@@@ABVCChunkedFileChunk@@PAVCChunkedFileSuperChunk@@@Z")

static bool Is(int i, const char* what, const void* where, const void* value) { return i < g_count && std::strcmp(g_events[i].What, what) == 0 && g_events[i].Where == where && g_events[i].Value == value; }
// one call: what CreateNewInstance gives, how the parent changes the count of users, and the count that is left
static bool Run(void* made, long change, long left)
{
    const void* table[12]; for (int i = 0; i < 12; ++i) table[i] = (const void*)&WrongSlot;
    table[9] = (const void*)&CreateNewInstance;
    const void* type[4] = { table, 0, 0, 0 };
    Pointer result; std::memset(&result, 0x5a, sizeof result); std::memset(&g_block, 0x5a, sizeof g_block);
    g_table[0] = (const void*)&DeletingDestructor; g_new[0] = g_table;
    g_count = 0; g_other = 0; g_made = made; g_change = change;
    if (AddChunkType(g_loader, 0, &result, type, g_parent) != &result) return false;
    if (g_other != 0 || !Is(0, "create", type, 0)) return false;
    if (!made) return g_count == 2 && Is(1, "register", g_parent, 0) && result.Data == 0 && result.Info == 0;   // no chunk: no count block
    if (!Is(1, "operator new", 0, (const void*)12) || !Is(2, "register", g_parent, made)) return false;
    if (result.Data != made || result.Info != &g_block || g_block.RefCount != left || g_block.Data != made) return false;
    if (left == 0) return g_count == 5 && Is(3, "deleting destructor", made, (const void*)1) && Is(4, "operator delete", &g_block, 0);   // the last user frees the chunk, then the block
    return g_count == 3;
}

int main()
{
    if (!Run(g_new, 1, 2) || !Run(g_new, 0, 1) || !Run(g_new, 4, 5) || !Run(g_new, -1, 0) || !Run(0, 1, 0)) { std::printf("00a9ad00_TEST FAIL\n"); return 1; }
    std::printf("00a9ad00_TEST PASS\n");
    return 0;
}
