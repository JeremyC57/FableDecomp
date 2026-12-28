// Behaviour test for 0x00AB1660, C3DAnimationBuilder::C3DAnimationBuilder. It links the row's object, its copy of the scalar deleting destructor (0x00AB3550) included.
// The base is built first; the class's vftable and an empty list of prefixes (+0x04) follow; then "x" and "sub" are added, each through a string
// temporary that is destroyed again. The list has no room at first, so both go through _M_insert_overflow at its end; the stand-in makes room for `g_room` strings.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@Construct@8=??0C3DAnimationBuilder@@QAE@XZ")
#pragma comment(linker, "/alternatename:??0CBaseClassNonCopyable@@IAE@XZ=@BaseConstructor@4")
#pragma comment(linker, "/alternatename:??1CBaseClassNonCopyable@@MAE@XZ=@BaseDestructor@4")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@StringConstructor@16")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@ABV0@@Z=@StringCopy@12")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@StringDestructor@4")
#pragma comment(linker, "/alternatename:?_M_insert_overflow@?$vector@VCCharString@@V?$allocator@VCCharString@@@std@@@std@@IAEXPAVCCharString@@ABV3@ABU__false_type@2@I_N@Z=@InsertOverflow@28")
#pragma comment(linker, "/alternatename:??_GC3DAnimationBuilder@@UAEPAXI@Z=_Unexpected")

extern "C" void Unexpected() { std::printf("FAIL unexpected call\n"); std::exit(2); }
struct Builder { void* Table; const char** First; const char** Last; const char** End; void* Guard; };
extern "C" void* __fastcall Construct(Builder* builder, int);

static Builder g_builder;
static int g_bad, g_strings, g_overflows, g_copies, g_room, g_bases;
static const char* g_store[4];
extern "C" void* __fastcall BaseConstructor(void* base) { ++g_bases; if (base != &g_builder || g_strings) g_bad = 1; g_builder.Table = 0; return base; }
extern "C" void __fastcall BaseDestructor(void*) { g_bad = 1; }
extern "C" void* __fastcall StringConstructor(const char** string, int, const char* text, long length) { ++g_strings; if (length != -1 || g_strings != 1) g_bad = 1; *string = text; return string; }
extern "C" void* __fastcall StringCopy(const char** string, int, const char* const* from) { ++g_copies; *string = *from; return string; }
extern "C" void __fastcall StringDestructor(const char** string) { --g_strings; *string = "destroyed"; }
extern "C" void __fastcall InsertOverflow(const char*** list, int, const char** position, const char* const* text, const void*, unsigned count, bool atEnd)
{
    ++g_overflows; int size = (int)(list[1] - list[0]);
    if ((void*)list != &g_builder.First || position != list[1] || list[1] != list[2] || count != 1 || !atEnd || g_builder.Table == 0) g_bad = 1;
    list[0] = g_store; g_store[size] = *text; list[1] = g_store + size + 1; list[2] = g_store + size + g_room;
}

static bool Run(int room, int overflows, int copies)
{
    std::memset(&g_builder, 0xCD, sizeof g_builder); std::memset((void*)g_store, 0, sizeof g_store); g_room = room; g_strings = g_overflows = g_copies = g_bases = 0;
    void* result = Construct(&g_builder, 0);
    bool good = result == &g_builder && !g_bad && g_bases == 1 && g_strings == 0 && g_overflows == overflows && g_copies == copies && g_builder.Table != 0
        && g_builder.First == g_store && g_builder.Last == g_store + 2 && std::strcmp(g_store[0], "x") == 0 && std::strcmp(g_store[1], "sub") == 0 && g_builder.Guard == (void*)0xCDCDCDCD;
    if (!good) std::printf("00ab1660_TEST FAIL room for %d\n", room);
    return good;
}

int main()
{
    if (!Run(1, 2, 0) || !Run(2, 1, 1)) return 1;
    std::printf("00ab1660_TEST PASS\n");
    return 0;
}
