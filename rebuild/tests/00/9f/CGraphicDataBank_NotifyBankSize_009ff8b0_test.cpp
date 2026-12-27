// Behaviour test for 0x009FF8B0: CGraphicDataBank::NotifyBankSize(unsigned long count, const CArray<CBankFileDataTypeCount>&) -- makes room for count graphics
// It links the row's own object. The functions that the row calls are stand-ins that note who was called and for which offset of the object;
// the expected values were read from the code of Fable.exe.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <new>
#define private private: friend struct Access; private
#define protected protected: friend struct Access; protected
#define FABLE_RETAIL_CTEXTURE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCELIST_CTOR
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CBANKFILE_ENTRYQUERY
#define FABLE_RETAIL_CPIXELFORMAT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CGRAPHICDATABANK_ORIGINAL_METHODS_PASS22
#define FABLE_RETAIL_CGRAPHICDATABANK_DELAYS_PASS23
#define FABLE_RETAIL_CGRAPHICDATABANK_STATEBLOCK
#define FABLE_RETAIL_CGRAPHICBANKSTATEBLOCK
#define FABLE_RETAIL_CGRAPHICBANKSTATEBLOCK_IMPLICIT_DTOR
#define FABLE_RETAIL_CBANKSTATEBLOCK_INLINE_DTOR
#define FABLE_RETAIL_CGRAPHICINFO_DTOR
#define FABLE_RETAIL_CGRAPHICINFO_CONSTRUCT
#define FABLE_RETAIL_CGRAPHICINFO_DEFAULT_CTOR
#define FABLE_RETAIL_CTEXTURE
#define FABLE_RETAIL_CTEXTUREMANAGER_CLASS
#define FABLE_RETAIL_CCOUNTEDPOINTER_RESET_DECL_ONLY
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_ASSIGN
#define FABLE_RETAIL_CBANKFILE_CTOR_DECL
#define FABLE_RETAIL_WORLD_LEVEL_WAD_PASS33
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL
#include "fable_compiler.h"
#include "fable_string.h"
#include "engine/CGraphicDataBank.h"
#include "engine/CGraphicInfo.h"
#include "engine/CTextureManager.h"
#include "engine/CDateAndTime.h"
#undef private
#undef protected

static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static unsigned char g_blob[0x400];
static char* g_obj; static char g_log[4096]; static const char* g_last; static bool g_quiet; static const void* g_whole;
static void Log(const char* what, const void* where)            // who ran, and for which offset of the object
{
    g_last = what; if (g_quiet) return;
    unsigned offset = (unsigned)((const char*)where - g_obj);
    if (offset < 0x400) sprintf(g_log + strlen(g_log), "%s%x ", what, offset); else sprintf(g_log + strlen(g_log), "%s- ", what);
}
// The stand-in of a constructor whose base classes noted themselves for the same place: their notes are taken out again.
static void Instead(const char* what, const void* where)
{
    static const char* const base[] = { "CBankFile::CBankFile", "CBaseClassNonCopyable::CBaseClassNonCopyable" }; char s[128];
    for (int i = 0; i < 2; ++i) { sprintf(s, "%s%x ", base[i], (unsigned)((const char*)where - g_obj)); size_t n = strlen(s), m = strlen(g_log); if (m >= n && strcmp(g_log + m - n, s) == 0) g_log[m - n] = 0; }
    Log(what, where);
}
static void Whole(const char* what, const void* where) { Log(what, where); if (!g_quiet) { g_quiet = true; g_whole = where; } }   // a destructor with base classes: they stay quiet up to the last one
template<class T> static T& At(void* p, int offset) { return *(T*)((char*)p + offset); }
void __cdecl operator delete(void* p) { if (!g_quiet) strcat(g_log, "delete "); if (p != g_obj) free(p); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
static char* Memory(int fill) { static double block[0x400 / 8]; memset(block, fill, sizeof block); g_obj = (char*)block; g_log[0] = 0; g_quiet = false; return g_obj; }
class Any { };
static void __fastcall Release(void* data) { CHECK(data == g_blob); strcat(g_log, "Release "); }
static void* Info(long references) { void** p = (void**)malloc(12); p[0] = (void*)references; p[1] = (void*)Release; p[2] = g_blob; return p; }   // the count block of a counted pointer
static char g_big[0x30C]; static char* Big(int fill) { memset(g_big, fill, sizeof g_big); g_obj = g_big; g_log[0] = 0; g_quiet = false; return g_big; }
// Stand-ins.

struct Access { static void Notify(char* bank, unsigned long count) { ((CGraphicDataBank*)bank)->CGraphicDataBank::NotifyBankSize(count, *(const CArray<CBankFileDataTypeCount>*)g_blob); } };
static void Test()
{
    static const unsigned long counts[] = { 0, 3, 1, 5, 40, 0 }; char* memory = Big(0); unsigned long kept = 0;
    for (int run = 0; run < 6; ++run) {
        Access::Notify(memory, counts[run]); EXPECT(""); char* first = At<char*>(memory, 0x1E0); CHECK(At<char*>(memory, 0x1E4) - first == (long)counts[run] * 0x2C && At<int>(memory, 0x1EC) == 0);
        for (unsigned long i = 0; i < counts[run]; ++i) {
            char* graphic = first + 0x2C * i;                                     // an old one keeps its values, a new one is empty: one frame, no pixel format, no bank, index -1
            if (i < kept) CHECK(At<unsigned long>(graphic, 0x24) == i + 100 && At<int>(graphic, 0x14) == 7);
            else CHECK(At<int>(graphic, 0) == 0 && At<int>(graphic, 4) == 0 && At<short>(graphic, 8) == 0 && At<short>(graphic, 0xA) == 1 && At<int>(graphic, 0xC) == -1 && At<short>(graphic, 0x10) == 0 && (At<char>(graphic, 0x12) & 1) == 0 && At<int>(graphic, 0x14) == 0 && At<int>(graphic, 0x18) == 0 && At<int>(graphic, 0x20) == 0 && At<int>(graphic, 0x24) == -1 && At<int>(graphic, 0x28) == 0);
            At<unsigned long>(graphic, 0x24) = i + 100; At<int>(graphic, 0x14) = 7;
        }
        kept = run < 5 && counts[run + 1] < counts[run] ? counts[run + 1] : counts[run];
    }
}

int main()
{
    Test();
    printf(g_fails ? "009ff8b0_TEST FAIL\n" : "RB_9ff8b0_OK\n");
    return g_fails ? 1 : 0;
}
