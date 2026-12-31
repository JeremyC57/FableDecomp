// Behaviour test for 0x00C31660 CSampleTableReader_012b4d40::OnRecord: links the row's object. The entry of the name is found through slot 17 or made, its array takes the new count and the values.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#pragma comment(linker, "/alternatename:??0CString@@QAE@PBD@Z=@MakeString@12")
#pragma comment(linker, "/alternatename:??1CString@@QAE@XZ=@StringGone@4")
#pragma comment(linker, "/alternatename:??A?$PKCAutoDeleteArray@K@@QAEAAKK@Z=@At@12")
#pragma comment(linker, "/alternatename:?CreateEntry@CAutoMapOwner_00c31710@@QAEPAUCEntry_00c31710@@PAX@Z=@CreateEntry@12")
#pragma comment(linker, "/alternatename:?Resize@?$PKCAutoDeleteArray@K@@QAEXK@Z=@Resize@12")
#pragma comment(linker, "/alternatename:@RecordRow@24=?OnRecord@CSampleTableReader_012b4d40@@UAEXPAXPBDKPBK@Z")
#define WANT(x) do { if (!(x)) { ++g_bad; printf("line %d: %s\n", __LINE__, #x); } } while (0)
static int g_bad;
struct Str { const char* text; }; struct Array { unsigned long* data; unsigned long count; }; struct Entry { void* key; Array values; };
struct Map { void** vft; }; struct Bank { char pad[0x20]; Map samples; }; struct Reader { void* vft; Bank* bank; };
extern "C" void __fastcall RecordRow(Reader* self, int, void* context, const char* name, unsigned long count, const unsigned long* values);
static Bank g_bank; static Entry g_old, g_new; static unsigned long g_store[2][8]; static int g_live, g_found, g_created, g_sized; static Str* g_key; static bool g_known; static void* g_table[20];
extern "C" {
Str* __fastcall MakeString(Str* s, int, const char* text) { s->text = text; ++g_live; g_key = s; return s; }
void __fastcall StringGone(Str* s) { WANT(s == g_key && g_live == 1); --g_live; }
Entry* __fastcall CreateEntry(Map* self, int, void* key) { WANT(self == &g_bank.samples && key == g_key && g_live == 1 && g_found == 1); ++g_created; return &g_new; }
void __fastcall Resize(Array* a, int, unsigned long count) { WANT(g_live == 0 && g_sized++ == 0); a->data = a == &g_old.values ? g_store[0] : g_store[1]; a->count = count; }
unsigned long* __fastcall At(Array* a, int, unsigned long index) { WANT(index < a->count && g_sized == 1); return a->data + index; }
}
static Entry* __fastcall Find(Map* self, int, Str* key) { WANT(self == &g_bank.samples && key == g_key && g_live == 1 && strcmp(key->text, "steps") == 0); ++g_found; return g_known ? &g_old : 0; }
static void __fastcall NotASlot(void*) { ++g_bad; exit(1); }
int main()
{
    for (int i = 0; i < 20; ++i) g_table[i] = (void*)NotASlot;
    g_table[17] = (void*)Find; g_bank.samples.vft = g_table;
    Reader reader = { 0, &g_bank }; unsigned long v[3] = { 4, 5, 6 };
    g_known = true; RecordRow(&reader, 0, 0, "steps", 3, v);
    WANT(g_found == 1 && g_created == 0 && g_old.values.count == 3 && g_store[0][0] == 4 && g_store[0][1] == 5 && g_store[0][2] == 6 && g_live == 0);
    g_known = false; g_found = g_sized = 0; RecordRow(&reader, 0, 0, "steps", 1, v + 2);
    WANT(g_found == 1 && g_created == 1 && g_new.values.count == 1 && g_store[1][0] == 6 && g_store[1][1] == 0 && g_live == 0);
    g_known = true; g_found = g_sized = 0; RecordRow(&reader, 0, 0, "steps", 0, v);
    WANT(g_old.values.count == 0 && g_sized == 1 && g_store[0][0] == 4);
    printf(g_bad ? "00c31660_TEST FAIL\n" : "00c31660_TEST PASS\n");
    return g_bad ? 1 : 0;
}
