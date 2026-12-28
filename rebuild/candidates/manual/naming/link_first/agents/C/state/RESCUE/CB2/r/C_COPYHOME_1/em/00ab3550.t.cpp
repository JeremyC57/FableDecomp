// Behaviour test for 0x00AB3550, the scalar deleting destructor of C3DAnimationBuilder. It links the row's object.
// The prefixes (+0x04) are destroyed, each once, then their block is freed, then the base is destroyed; the builder itself is freed only when bit 0 of the flags is set.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@Delete@12=??_GC3DAnimationBuilder@@UAEPAXI@Z")
#pragma comment(linker, "/alternatename:??1CBaseClassNonCopyable@@MAE@XZ=@BaseDestructor@4")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@StringDestructor@4")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@ABV0@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?_M_insert_overflow@?$vector@VCCharString@@V?$allocator@VCCharString@@@std@@@std@@IAEXPAVCCharString@@ABV3@ABU__false_type@2@I_N@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??0CBaseClassNonCopyable@@IAE@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:??_GC3DAnimationBuilder@@UAEPAXI@Z=_Unexpected")

extern "C" void Unexpected() { std::printf("FAIL unexpected call\n"); std::exit(2); }
struct Builder { void* Table; void** First; void** Last; void** End; void* Guard; };
extern "C" void* __fastcall Delete(Builder* builder, int, unsigned flags);

static Builder g_builder;
static void* g_strings[4];
static int g_bad, g_bases, g_destroyed[4], g_frees, g_deletes;
extern "C" void __fastcall BaseDestructor(void* base) { ++g_bases; if (base != &g_builder || g_deletes) g_bad = 1; }
extern "C" void __fastcall StringDestructor(void** string) { if (string < g_strings || string >= g_strings + 4 || g_frees || g_bases) g_bad = 1; else ++g_destroyed[string - g_strings]; }
extern "C" void __cdecl free(void* p) { if (p == g_strings) { ++g_frees; if (g_bases) g_bad = 1; } }
void operator delete(void* p) { ++g_deletes; if (p != &g_builder || g_bases != 1) g_bad = 1; }

static bool Run(int count, bool block, unsigned flags, int deletes)
{
    int i; for (i = 0; i < 4; ++i) g_destroyed[i] = 0;
    g_bases = g_frees = g_deletes = 0; g_builder.Table = 0; g_builder.Guard = (void*)0xCDCDCDCD;
    g_builder.First = block ? g_strings : 0; g_builder.Last = g_builder.First + count; g_builder.End = block ? g_strings + 4 : 0;
    bool good = Delete(&g_builder, 0, flags) == &g_builder && !g_bad && g_bases == 1 && g_frees == (block ? 1 : 0) && g_deletes == deletes && g_builder.Guard == (void*)0xCDCDCDCD;
    for (i = 0; i < 4; ++i) good = good && g_destroyed[i] == (i < count ? 1 : 0);
    if (!good) std::printf("00ab3550_TEST FAIL %d prefixes, flags %u\n", count, flags);
    return good;
}

int main()
{
    if (!Run(2, true, 1, 1) || !Run(2, true, 0, 0) || !Run(0, true, 1, 1) || !Run(0, false, 0, 0) || !Run(4, true, 2, 0)) return 1;
    std::printf("00ab3550_TEST PASS\n");
    return 0;
}
