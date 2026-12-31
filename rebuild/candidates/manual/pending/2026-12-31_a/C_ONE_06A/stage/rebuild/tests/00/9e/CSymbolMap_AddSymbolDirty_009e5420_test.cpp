// Behaviour test for 0x009E5420 CSymbolMap::AddSymbolDirty (entry, value): links the row's object; the row and its callees are bound by their linker names.
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@ABV0@@Z=@string_copy@12")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@string_delete@4")
#pragma comment(linker, "/alternatename:?insert_unique@?$_Rb_tree@VCCharString@@V1@U?$_Identity@VCCharString@@@std@@U?$less@VCCharString@@@3@V?$allocator@VCCharString@@@3@@std@@QAE?AU?$pair@U?$_Rb_tree_iterator@VCCharString@@U?$_Nonconst_traits@VCCharString@@@std@@@std@@_N@2@ABVCCharString@@@Z=@insert@16")
#pragma comment(linker, "/alternatename:?_M_insert_overflow@?$vector@U?$pair@VCCharString@@VCSymbolInfo@CSymbolMap@@@std@@V?$allocator@U?$pair@VCCharString@@VCSymbolInfo@CSymbolMap@@@std@@@2@@std@@IAEXPAU?$pair@VCCharString@@VCSymbolInfo@CSymbolMap@@@2@ABU32@ABU__false_type@2@I_N@Z=@overflow@28")
#pragma comment(linker, "/alternatename:?GNullName@@3VCCharString@@A=_null_name")
#pragma comment(linker, "/alternatename:@row@16=?AddSymbolDirty@CSymbolMap@@QAEXABVCCharString@@J@Z")
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define CHECK(x) if (!(x)) { printf("FAIL case %d line %d\n", g_case, __LINE__); return 1; }
static int g_case;
static int g_live, g_bad;
extern "C" char** __fastcall string_new(char** t) { ++g_live; *t = 0; return t; }
extern "C" char** __fastcall string_copy(char** t, void*, char* const* from) { ++g_live; *t = *from ? _strdup(*from) : 0; return t; }
extern "C" void __fastcall string_delete(char** t) { --g_live; free(*t); *t = (char*)1; }
static const char* Text(char* const& s) { return s ? s : ""; }
struct Entry { char* name; char* group; char* entry; long value; };
struct Map { long head; Entry* first; Entry* last; Entry* end; unsigned char f10; unsigned char sorted; unsigned char pad[2]; long names[3]; unsigned char check; unsigned char tail[7]; };
static Map* g_map; static char* const* g_name; static int g_inserts, g_over; static const char *g_n, *g_g; static long g_value;
extern "C" void* __fastcall insert(void* t, void*, long* result, char* const* v) { ++g_inserts; if (t != g_map->names || v != g_name || g_map->last != g_map->first + 1) ++g_bad; result[0] = result[1] = 0; return result; }
extern "C" void __fastcall overflow(Entry** t, void*, Entry* pos, const Entry* x, const void* tag, unsigned n, unsigned char at_end)
{ ++g_over; if (t != &g_map->first || pos != g_map->last || !tag || n != 1 || at_end != 1 || strcmp(Text(x->name), g_n) || strcmp(Text(x->group), g_g) || strcmp(Text(x->entry), g_n) || x->value != g_value) ++g_bad; }
extern "C" { char* null_name = (char*)"NULL"; }
extern "C" void __fastcall row(Map* t, void*, char* const* name, long value);

int main()
{
    static const char* const names[] = { "", "OBJECT_APPLE", "X" };
    for (int n = 0; n < 3; ++n) for (int check = 0; check < 2; ++check) for (int room = 0; room < 3; ++room) for (int k = -1; k < 2; ++k) {
        ++g_case;
        Entry e[4]; memset(e, 0xEE, sizeof e); Map m, was; memset(&m, 0x44, sizeof m); m.first = e; m.last = e + 1; m.end = e + 1 + room; m.sorted = 0; m.check = (unsigned char)check; was = m;
        char* name = (char*)names[n]; char* group = (char*)"SOME_GROUP"; g_map = &m; g_name = &name; g_n = names[n]; g_g = "NULL"; g_value = k * 70000; g_inserts = g_over = g_live = g_bad = 0;
        row(&m, 0, &name, g_value);
        CHECK(g_bad == 0 && g_inserts == check && g_over == (room == 0) && g_live == (room ? 3 : 0) && name == names[n]);
        if (room) { CHECK(!strcmp(Text(e[1].name), g_n) && !strcmp(Text(e[1].group), g_g) && !strcmp(Text(e[1].entry), g_n) && e[1].value == g_value); free(e[1].name); free(e[1].group); free(e[1].entry); memset(&e[1], 0xEE, sizeof e[1]); was.last = e + 2; }
        was.sorted = 1; CHECK(memcmp(&m, &was, sizeof m) == 0); for (int b = 0; b < (int)sizeof e; ++b) CHECK(((unsigned char*)e)[b] == 0xEE);
    }
    puts("009e5420_TEST PASS");
    return 0;
}
