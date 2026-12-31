// Behaviour test for 0x00495890 CFrontendGameComponent::GetWorldNames: links the row's object; the row and its callees are bound by their linker names.
#pragma comment(linker, "/alternatename:?erase@?$vector@VCWideString@@V?$allocator@VCWideString@@@std@@@std@@QAEPAVCWideString@@PAV3@0@Z=@erase@16")
#pragma comment(linker, "/alternatename:??0CWideString@@QAE@ABV0@@Z=@wide_copy@12")
#pragma comment(linker, "/alternatename:?_M_insert_overflow@?$vector@VCWideString@@V?$allocator@VCWideString@@@std@@@std@@IAEXPAVCWideString@@ABV3@ABU__false_type@2@I_N@Z=@overflow@28")
#pragma comment(linker, "/alternatename:?ScanNextFile@CAFile@@SI_NABVCWideString@@AAVCFileScanInfo@1@PAG@Z=@next_file@12")
#pragma comment(linker, "/alternatename:?SplitPath@CAFile@@SIXABVCWideString@@PAV2@111@Z=@split@20")
#pragma comment(linker, "/alternatename:??0CWideString@@QAE@XZ=@wide_new@4")
#pragma comment(linker, "/alternatename:??0CWideString@@QAE@PBG@Z=@wide_text@12")
#pragma comment(linker, "/alternatename:?StartFileScan@CAFile@@SI_NABVCWideString@@AAVCFileScanInfo@1@PAG@Z=@first_file@12")
#pragma comment(linker, "/alternatename:??1CWideString@@QAE@XZ=@wide_delete@4")
#pragma comment(linker, "/alternatename:??H@YI?AVCWideString@@ABV0@PBG@Z=@plus@12")
#pragma comment(linker, "/alternatename:?GetLevelDir@NResourceDirectoryNames@@YI?AVCWideString@@XZ=@level_dir@4")
#pragma comment(linker, "/alternatename:??4CWideString@@QAEABV0@PBG@Z=@assign@12")
#pragma comment(linker, "/alternatename:@row@4=?GetWorldNames@CFrontendGameComponent@@AAEXXZ")
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define CHECK(x) if (!(x)) { printf("FAIL case %d line %d\n", g_case, __LINE__); return 1; }
static int g_case;
typedef unsigned short W; enum { DIR = 1000, PATTERN = 2000 };   // a string is a number here
static long g_object[0x1E60 / 4]; static long** const g_names = (long**)((char*)g_object + 0x1E30); static long* const g_world = (long*)((char*)g_object + 0x1E40);
static int g_live, g_bad, g_files, g_scans, g_splits, g_sorts, g_erases, g_over, g_assigns; static void* g_info; static long g_store[2][16];
static bool Same(const W* a, const wchar_t* b) { while (*a && *a == *b) { ++a; ++b; } return *a == *b; }
extern "C" long* __fastcall wide_new(long* t) { ++g_live; *t = 0; return t; }
extern "C" long* __fastcall wide_text(long* t, void*, const W* s) { ++g_live; if (g_info == 0) ++g_bad; *t = s[0]; return t; }
extern "C" long* __fastcall wide_copy(long* t, void*, const long* from) { ++g_live; *t = *from; return t; }
extern "C" void __fastcall wide_delete(long*) { --g_live; }
extern "C" long* __fastcall assign(long* t, void*, const W* s) { ++g_assigns; if (t != g_world || *s) ++g_bad; *t = 0; return t; }
extern "C" long* __fastcall level_dir(long* result) { ++g_live; *result = DIR; return result; }
extern "C" long* __fastcall plus(long* result, const long* a, const W* b) { ++g_live; if (*a != DIR || !Same(b, L"*.wld")) ++g_bad; *result = PATTERN; return result; }
extern "C" long* __fastcall erase(long** t, void*, long* first, long* last) { ++g_erases; if (t != g_names || first != t[0] || last != t[1] || g_scans) ++g_bad; t[1] = first; return first; }
extern "C" int __fastcall first_file(const long* pattern, void* info, W* name) { if (g_scans++ || *pattern != PATTERN || g_erases != 1) ++g_bad; g_info = info; name[0] = 1; name[1] = 0; return g_files > 0; }
extern "C" int __fastcall next_file(const long* pattern, void* info, W* name) { if (*pattern != PATTERN || info != g_info || g_splits != g_scans) ++g_bad; name[0] = (W)++g_scans; return g_scans <= g_files; }
extern "C" void __fastcall split(const long* path, long* drive, long* dir, long* name, long* extension) { ++g_splits; if (*path != g_scans || drive || dir || extension || !name || *name) ++g_bad; else *name = 300 + *path; }
extern "C" void __fastcall overflow(long** t, void*, long* pos, const long* x, const void* tag, unsigned n, unsigned char at_end)
{ if (t != g_names || pos != t[1] || t[1] != t[2] || !tag || n != 1 || at_end != 1 || g_over++) ++g_bad; int k = (int)(t[1] - t[0]); memcpy(g_store[1], t[0], k * 4); g_store[1][k] = *x; ++g_live; t[0] = g_store[1]; t[1] = t[0] + k + 1; t[2] = t[0] + 16; }
static void Sort(long* first, long* last) { ++g_sorts; if (first != g_names[0] || last != g_names[1] || last - first != g_files || g_scans != (g_files ? g_files + 1 : 1)) ++g_bad; }
class CWideString { public: long text; };
namespace NGameComponentHelpers { class CCaseInsensitiveStringCompare { }; }
namespace std {   // the sort template, by its linker name
template <class I, class C> void __fastcall sort(I first, I last, C) { Sort(&first->text, &last->text); }
template void __fastcall sort<CWideString*, NGameComponentHelpers::CCaseInsensitiveStringCompare>(CWideString*, CWideString*, NGameComponentHelpers::CCaseInsensitiveStringCompare);
}
extern "C" void __fastcall row(void* t);

int main()
{
    for (int files = 0; files <= 6; ++files) for (int room = 0; room <= 6; ++room) {
        ++g_case;
        for (int i = 0; i < (int)(sizeof g_object / 4); ++i) g_object[i] = 5; g_names[0] = g_store[0]; g_names[1] = g_store[0] + room / 2; g_names[2] = g_store[0] + room; memset(g_store, 0xEE, sizeof g_store);
        g_files = files; g_live = g_bad = g_scans = g_splits = g_sorts = g_erases = g_over = g_assigns = 0; g_info = 0;
        row(g_object);
        CHECK(g_bad == 0 && g_live == files && g_splits == files && g_sorts == 1 && g_erases == 1 && g_assigns == 1 && g_over == (files > room));
        CHECK(g_names[1] - g_names[0] == files); for (int k = 0; k < files; ++k) CHECK(g_names[0][k] == 301 + k);
        for (int j = 0; j < (int)(sizeof g_object / 4); ++j) if (j < 0x1E30 / 4 || j > 0x1E40 / 4) CHECK(g_object[j] == 5);
        CHECK(g_object[0x1E3C / 4] == 0 && *g_world == 0);
    }
    puts("00495890_TEST PASS");
    return 0;
}
