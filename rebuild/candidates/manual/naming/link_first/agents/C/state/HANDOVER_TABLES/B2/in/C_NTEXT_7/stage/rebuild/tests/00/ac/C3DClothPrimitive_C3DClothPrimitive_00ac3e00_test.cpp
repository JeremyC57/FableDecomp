// Behaviour test for 0x00AC3E00: C3DClothPrimitive::C3DClothPrimitive(const C3DMeshFileClothChunk&) -- reads the particle program from the code of the chunk, takes its material and adds one group per VGRP sub-chunk
// Chunks with and without code and with no to five groups; every counted pointer to a group is given back, and a pointer whose last holder this is deletes its group.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void __cdecl Unused() { printf("unexpected call\n"); exit(1); }                                  // what only other functions of the file use
#pragma comment(linker, "/alternatename:??1C3DClothPrimitive@@UAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:??_GC3DClothPrimitive@@UAEPAXI@Z=_Unused")
#pragma comment(linker, "/alternatename:?DeleteData@?$CCountedPointer@VCParticleProgram@@@@SIXPAX@Z=_Unused")
extern "C" void* __fastcall Function(void* self, void*, const void* chunk);
#pragma comment(linker, "/alternatename:@Function@12=??0C3DClothPrimitive@@QAE@ABVC3DMeshFileClothChunk@@@Z")
struct Count { long References; void (__fastcall* Delete)(void*); void* Data; }; struct Program { long Mark[0x50]; }; struct Holder { long* Data; Count* Info; }; struct Group { long Bone; char* First; char* Last; char* End; };
extern "C" { long g_pool; void* g_poolPointer = &g_pool; }
static long g_self[8]; static long g_chunk[0x11]; static char g_code[8]; static long g_group[5]; static int g_groups, g_added, g_deleted, g_streams; static bool g_last; static Count g_programCount; static Program* g_program;
extern "C" void* __fastcall Base(void* self) { CHECK(self == g_self); Log("base"); return self; }
extern "C" void* __fastcall MakeProgram(Program* self) { CHECK(At<long>(g_self, 4) == 0 && At<long>(g_self, 8) == 0); self->Mark[0] = 77; self->Mark[0x4F] = 78; g_program = self; Log("program"); return self; }
static void __fastcall DeleteProgram(void*) { CHECK(!"program deleted"); }
static void* g_stream; static void* __fastcall MakeStream(void* self, void*, const void* data, unsigned long size) { if (g_chunk[14] == g_chunk[15]) CHECK(data == g_chunk + 14 && size == 0); else CHECK(data == g_code && size == 5); *(long*)self = 0x55; g_stream = self; ++g_streams; Log("stream"); return self; }
extern "C" void __fastcall DropStream(void* self) { CHECK(self == g_stream); --g_streams; Log("end"); }
extern "C" bool __fastcall Read(Program* self, void*, void*, void* pool) { CHECK(self == g_program && self->Mark[0] == 77 && pool == &g_pool); Log("read"); return true; }
extern "C" unsigned long __fastcall CountOf(const void* self, void*, const char* type) { CHECK(self == g_chunk && !strcmp(type, "VGRP")); Log("count"); return g_groups + 10; }
extern "C" void __fastcall Reserve(Program* self, void*, unsigned long n) { CHECK(self == g_program && n == (unsigned long)g_groups + 10); Log("reserve"); }
static void __fastcall DeleteGroup(void* data) { CHECK(data == &g_group[g_deleted]); ++g_deleted; }
// the end of the groups: no data, with or without a count
static bool g_counted; static int g_ends; static void __fastcall DeleteEnd(void* data) { CHECK(data == &g_pool); ++g_ends; }
static Holder* Give(Holder* out, int i) { if (i >= g_groups) { out->Data = 0; out->Info = 0; if (g_counted) { out->Info = new Count; out->Info->References = 1; out->Info->Delete = DeleteEnd; out->Info->Data = &g_pool; } return out; }
    out->Data = &g_group[i]; out->Info = new Count; out->Info->References = g_last ? 1 : 2; out->Info->Delete = DeleteGroup; out->Info->Data = &g_group[i]; return out; }
static Count* g_info[5];
extern "C" Holder* __fastcall First(const void* self, void*, Holder* out) { CHECK(self == g_chunk); Give(out, 0); if (g_groups) g_info[0] = out->Info; return out; }
extern "C" Holder* __fastcall FindNext(const void* self, void*, Holder* out, const Holder* from) { int i = (int)(from->Data - g_group); CHECK(self == g_chunk && i == g_added - 1 && from->Info == g_info[i]); Give(out, i + 1); if (i + 1 < g_groups) g_info[i + 1] = out->Info; return out; }
extern "C" void* __fastcall MakeGroup(Group* self, void*, const long* chunk) { CHECK(chunk == &g_group[g_added]); self->Bone = *chunk; self->First = (char*)malloc(16); self->Last = self->End = self->First + 16; return self; }
extern "C" void __fastcall AddGroup(Program* self, void*, const Group* group) { CHECK(self == g_program && group->Bone == g_group[g_added] && group->First); ++g_added; }
#pragma comment(linker, "/alternatename:??0CBaseClassNonCopyable@@IAE@XZ=@Base@4")
#pragma comment(linker, "/alternatename:??0CParticleProgram@@QAE@XZ=@MakeProgram@4")
extern "C" void* __fastcall StreamIn(void* self, void*, const void* data, unsigned long size) { return MakeStream(self, 0, data, size); }
#pragma comment(linker, "/alternatename:??0CMemoryDataInputStream@@QAE@PBXK@Z=@StreamIn@16")
#pragma comment(linker, "/alternatename:??1CDataStream@@UAE@XZ=@DropStream@4")
#pragma comment(linker, "/alternatename:?ReadFromFile@CParticleProgram@@QAE_NAAVCDataInputStream@@AAVCMovableResourceMemoryPool@@@Z=@Read@16")
#pragma comment(linker, "/alternatename:?CountSubChunksOfType@CChunkedFileSuperChunk@@QBEKPBD@Z=@CountOf@12")
#pragma comment(linker, "/alternatename:?ReserveGroups@CParticleProgram@@QAEXK@Z=@Reserve@12")
#pragma comment(linker, "/alternatename:?FindFirstGroup@C3DMeshFileClothChunk@@QBE?AV?$CCountedPointer@$$CBVC3DMeshFileGroupChunk@@@@XZ=@First@12")
#pragma comment(linker, "/alternatename:?FindNextGroup@C3DMeshFileClothChunk@@QBE?AV?$CCountedPointer@$$CBVC3DMeshFileGroupChunk@@@@ABV2@@Z=@FindNext@16")
#pragma comment(linker, "/alternatename:??0C3DGroup2@@QAE@ABVC3DMeshFileGroupChunk@@@Z=@MakeGroup@12")
#pragma comment(linker, "/alternatename:?AddGroup@CParticleProgram@@QAEXABVC3DGroup2@@@Z=@AddGroup@12")
#pragma comment(linker, "/alternatename:?ClothMemoryPool@N3DMeshAllocators@@3PAVCMovableResourceMemoryPool@@A=_g_poolPointer")
int main()
{
    for (int counted = 0; counted < 2; ++counted) for (int empty = 0; empty < 2; ++empty) for (int last = 0; last < 2; ++last) for (g_groups = 0; g_groups <= 5; ++g_groups) {
        int i; memset(g_self, 0x5A, sizeof g_self); memset(g_chunk, 0x11, sizeof g_chunk); g_chunk[12] = 4321; g_chunk[14] = (long)g_code; g_chunk[15] = (long)(g_code + (empty ? 0 : 5)); for (i = 0; i < 5; ++i) g_group[i] = 100 + i; g_added = g_deleted = g_ends = 0; g_counted = counted != 0; g_last = last != 0;
        CHECK(Function(g_self, 0, g_chunk) == g_self); EXPECT("base program stream read count reserve end "); CHECK(g_added == g_groups && g_deleted == (last ? g_groups : 0) && !g_streams && g_ends == counted);
        CHECK(g_self[0] != 0x5A5A5A5A && g_self[1] == (long)g_program && g_self[2] && *(long*)g_self[2] == 1 && g_self[3] == 0x5A5A5A5A && g_self[4] == 4321 && g_self[5] == 0x5A5A5A5A); if (!last) for (i = 0; i < g_groups; ++i) CHECK(g_info[i]->References == 1);
    }
    printf(g_fails ? "00ac3e00_TEST FAIL\n" : "00ac3e00_TEST PASS\n");
    return g_fails ? 1 : 0;
}
