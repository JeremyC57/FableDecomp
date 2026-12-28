// Behaviour test for 0x00414EF0, the destructor of CArray<CCharString>. It links the object of the row's parent file.
// Every string between first and last is destroyed once, in order; then the block is freed once, and only when there is one.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@DestroyArray@4=??1?$CArray@VCCharString@@@@QAE@XZ")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@StringDestructor@4")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@ABV0@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?_M_insert_overflow@?$vector@VCCharString@@V?$allocator@VCCharString@@@std@@@std@@IAEXPAVCCharString@@ABV3@ABU__false_type@2@I_N@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??_GC3DAnimationBuilder@@UAEPAXI@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??0CBaseClassNonCopyable@@IAE@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:??1CBaseClassNonCopyable@@MAE@XZ=_Unexpected")

extern "C" void Unexpected() { std::printf("FAIL unexpected call\n"); std::exit(2); }
struct Array { void** First; void** Last; void** End; void* Guard; };
extern "C" void __fastcall DestroyArray(Array* array);

static void* g_strings[4];
static int g_bad, g_next, g_frees;
extern "C" void __fastcall StringDestructor(void** string) { if (string != g_strings + g_next || g_frees) g_bad = 1; ++g_next; }
extern "C" void __cdecl free(void* p) { if (p == g_strings) ++g_frees; }

static bool Run(int count, bool block)
{
    Array array; array.First = block ? g_strings : 0; array.Last = array.First + count; array.End = block ? g_strings + 4 : 0; array.Guard = (void*)0xCDCDCDCD;
    g_next = g_frees = 0;
    DestroyArray(&array);
    bool good = !g_bad && g_next == count && g_frees == (block ? 1 : 0) && array.Guard == (void*)0xCDCDCDCD;
    if (!good) std::printf("00414ef0_TEST FAIL %d strings, %d destroyed, %d frees\n", count, g_next, g_frees);
    return good;
}

int main()
{
    if (!Run(3, true) || !Run(0, true) || !Run(1, true) || !Run(0, false) || !Run(4, true)) return 1;
    std::printf("00414ef0_TEST PASS\n");
    return 0;
}
