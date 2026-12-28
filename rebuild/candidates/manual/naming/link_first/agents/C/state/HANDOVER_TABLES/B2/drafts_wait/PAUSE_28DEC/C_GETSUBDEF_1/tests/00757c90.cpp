// Behaviour test for 0x00757C90: CTCWound::OnSerialise(context, transfer) -- writes the number, the durations and the kinds of the wounds, or reads them and makes the wounds anew, 15 at the most
// Modes 0 to 4, 0 to 17 wounds, kinds that the definition does not know; names, values and defaults of every number are compared.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void __cdecl Unused() { printf("unexpected call\n"); exit(1); }                                  // what only other functions of the file use
#pragma comment(linker, "/alternatename:??$Transfer@J@CPersistContext@@QAEXPBDAAJABJ@Z=_Unused")
#pragma comment(linker, "/alternatename:??$Transfer@K@CPersistContext@@QAEXPBDAAKABK@Z=_Unused")
static void* g_baseTable[32]; static void* g_defTable[8]; static void* g_manager[2]; static long g_info[2][2] = { { 0x1234, -1 }, { 0x1235, -1 } };
static char g_base[2][0x40], g_def[2][0x120]; static bool g_has[2]; static int g_strings, g_looked;
struct Text { const char* Chars; unsigned long Length; };
extern "C" void* __fastcall MakeString(Text** self, void*, const char* text, long length) { CHECK(length == -1); Text* t = new Text; t->Chars = text; t->Length = strlen(text); *self = t; ++g_strings; return self; }
extern "C" void __fastcall FreeString(Text** self) { CHECK(*self != 0); delete *self; *self = 0; --g_strings; }
static void* __fastcall GetInfo(void* base, void*, Text** name) { int k = base == g_base[1]; CHECK(base == g_base[k] && !strcmp((*name)->Chars, "CCreatureDef")); ++g_looked; return g_has[k] ? g_info[k] : 0; }
extern "C" void** __fastcall GetDefinition(void* manager, void*, void** result, long index) { int k = index - 0x1234; CHECK(manager == g_manager && (k == 0 || k == 1)); *result = g_def[k]; ++At<long>(g_def[k], 4); return result; }
static void __fastcall DeleteDefinition(void* d) { Log(d == g_def[0] ? "def-gone" : d == g_def[1] ? "def2-gone" : "base-gone"); }
static void __fastcall Wrong(void*) { ++g_fails; printf("unexpected virtual call\n"); exit(1); }
static void SetLookup(bool has, long count)            // count: what others hold of the creature's definition; 0 = the row's own handle is the last
{
    int i; for (i = 0; i < 32; ++i) g_baseTable[i] = (void*)Wrong; for (i = 0; i < 8; ++i) g_defTable[i] = (void*)Wrong;
    g_baseTable[1] = g_defTable[1] = (void*)DeleteDefinition; g_baseTable[14] = (void*)GetInfo; memset(g_base, 0, sizeof g_base); memset(g_def, 0, sizeof g_def); g_looked = 0;
    for (i = 0; i < 2; ++i) { At<void*>(g_base[i], 0) = g_baseTable; At<long>(g_base[i], 4) = 3; At<void*>(g_base[i], 0x1C) = g_manager; At<void*>(g_def[i], 0) = g_defTable; At<long>(g_def[i], 4) = count; g_has[i] = has; }
}
#define LOOKED(times, count) CHECK(g_looked == (times) && g_strings == 0 && At<long>(g_def[0], 4) == (count) && At<long>(g_base[0], 4) == 3 && At<long>(g_base[1], 4) == 3)
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@MakeString@16")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@FreeString@4")
#pragma comment(linker, "/alternatename:?GetPDefFromGlobalIndex@CDefinitionManager@@IAE?AV?$CDefPointer@VCDefClassBase@@@@J@Z=@GetDefinition@16")

extern "C" void __fastcall Function(void* self, void* edx, void* context, bool transfer);
#pragma comment(linker, "/alternatename:@Function@16=?OnSerialise@CTCWound@@UAEXAAVCPersistContext@@_N@Z")
struct Entry { long Words[10]; }; struct Wound { Entry Desc; unsigned long Duration; long Decals[4]; long MorphIndex; bool Dead, HadUpdate; }; struct Node { Node* Next; Node* Prev; Wound Value; };
static char g_self[0x20], g_thing[0x80], g_morphs[4]; static Node g_head; static Entry g_entries[20];
static void Clear() { while (g_head.Next != &g_head) { Node* n = g_head.Next; g_head.Next = n->Next; free(n); } g_head.Prev = &g_head; }
static Node* Append(const Entry& e, unsigned long duration, long index) { Node* n = (Node*)malloc(sizeof(Node)); memset(n, 0x33, sizeof *n); n->Value.Desc = e; n->Value.Duration = duration; n->Value.MorphIndex = index; n->Next = &g_head; n->Prev = g_head.Prev; g_head.Prev->Next = n; g_head.Prev = n; return n; }
static int Count() { int n = 0; for (Node* p = g_head.Next; p != &g_head; p = p->Next) { ++n; CHECK(p->Next->Prev == p && p->Prev->Next == p); } return n; }
static void Start(int count) { SetLookup(true, count); At<void*>(g_def[0], 0x28) = g_morphs; At<void*>(g_self, 4) = g_thing; At<void*>(g_thing, 0x70) = g_base[0]; At<void*>(g_self, 0x10) = &g_head; if (!g_head.Next) g_head.Next = g_head.Prev = &g_head; for (int i = 0; i < 20; ++i) for (int k = 0; k < 10; ++k) g_entries[i].Words[k] = 10 + (k == i % 10 ? i + 1 : 0); }
static bool Fresh(const Wound& w, const Entry& e, unsigned long duration, long index) { return !memcmp(&w.Desc, &e, sizeof e) && w.Duration == duration && w.MorphIndex == index && !w.Decals[0] && !w.Decals[1] && !w.Decals[2] && !w.Decals[3] && !w.Dead && !w.HadUpdate; }

static char g_context[0x20]; static long g_read; static int g_unknown;
extern "C" void* __fastcall NumberText(Text** result, long value) { static char buffers[8][12]; static int next; char* b = buffers[next++ & 7]; sprintf(b, "%ld", value); MakeString(result, 0, b, -1); return result; }
extern "C" void* __fastcall Join(Text** result, const char* left, Text** right) { static char buffers[8][40]; static int next; char* b = buffers[next++ & 7]; sprintf(b, "%s%s", left, (*right)->Chars); MakeString(result, 0, b, -1); return result; }
extern "C" const char* __fastcall Chars(Text** text) { return (*text)->Chars; }
static void Move(const char* name, long& value, long standard) { CHECK(standard == 0); bool saves = At<long>(g_context, 0x18) == 1 || At<long>(g_context, 0x18) == 3; char b[80]; if (saves) sprintf(b, "%s=%ld", name, value); else { sprintf(b, "%s:%ld", name, value); value = !strcmp(name, "NumberOfWounds") ? g_read : !strncmp(name, "WoundDuration", 13) ? 200 + atol(name + 13) : atol(name + 15); } if (strlen(g_log) < 1900) Log(b); }
extern "C" void __fastcall MoveLong(void* context, void*, const char* name, long* value, const long* standard) { CHECK(context == g_context && strncmp(name, "WoundDuration", 13)); Move(name, *value, *standard); }
extern "C" void __fastcall MoveUnsigned(void* context, void*, const char* name, unsigned long* value, const unsigned long* standard) { CHECK(context == g_context && !strncmp(name, "WoundDuration", 13)); Move(name, *(long*)value, *standard); }
extern "C" const Entry* __fastcall GetWound(const void* morphs, void*, long index) { CHECK(morphs == g_morphs); return index == g_unknown ? 0 : &g_entries[index]; }
#pragma comment(linker, "/alternatename:?GFIntToCharString@@YI?AVCCharString@@J@Z=@NumberText@8")
#pragma comment(linker, "/alternatename:??H@YI?AVCCharString@@PBDABV0@@Z=@Join@12")
#pragma comment(linker, "/alternatename:??BCCharString@@QBEPBDXZ=@Chars@4")
class CPersistContext { public: template<class T> void Transfer(const char* name, T& value, const T& standard); };
template<> void CPersistContext::Transfer<long>(const char* name, long& value, const long& standard) { MoveLong(this, 0, name, &value, &standard); }
template<> void CPersistContext::Transfer<unsigned long>(const char* name, unsigned long& value, const unsigned long& standard) { MoveUnsigned(this, 0, name, &value, &standard); }
#pragma comment(linker, "/alternatename:?GetPWoundWithIndex@CWoundMorphs@@QBEPBVCEntry@1@J@Z=@GetWound@12")
int main()
{
    int i; for (long mode = 0; mode < 5; ++mode) for (int n = 0; n < 18; ++n) for (g_unknown = -1; g_unknown < 3; g_unknown += 2) {
        bool saves = mode == 1 || mode == 3; At<long>(g_context, 0x18) = mode; char want[2048];
        if (saves) {
            Start(1); Clear(); for (i = 0; i < n; ++i) Append(g_entries[i], 300 + i, 50 + i); sprintf(want, "NumberOfWounds=%d ", n); for (i = 0; i < n; ++i) sprintf(want + strlen(want), "WoundDuration%d=%d WoundMorphIndex%d=%d ", i, 300 + i, i, 50 + i);
            Function(g_self, 0, g_context, true); EXPECT(want); LOOKED(0, 1); CHECK(Count() == n); i = 0; for (Node* p = g_head.Next; p != &g_head; p = p->Next, ++i) CHECK(p->Value.Duration == 300u + i && p->Value.MorphIndex == 50 + i);
        } else {
            Start(1); Clear(); g_read = n; strcpy(want, "NumberOfWounds:0 "); for (i = 0; i < n; ++i) sprintf(want + strlen(want), "WoundDuration%d:0 WoundMorphIndex%d:-1 ", i, i);
            Function(g_self, 0, g_context, false); EXPECT(want); LOOKED(n, 1); int known = n - (g_unknown >= 0 && g_unknown < n ? 1 : 0), now = Count(); CHECK(now == (known > 15 ? 15 : known)); i = 0; for (Node* p = g_head.Next; p != &g_head; p = p->Next, ++i) { if (i == g_unknown) ++i; CHECK(Fresh(p->Value, g_entries[i], 200 + i, i)); }
        }
    }
    Start(0); Clear(); At<long>(g_context, 0x18) = 2; g_read = 1; g_unknown = -1; Function(g_self, 0, g_context, false); EXPECT("NumberOfWounds:0 WoundDuration0:0 WoundMorphIndex0:-1 def-gone "); LOOKED(1, 0);
    Clear();
    printf(g_fails ? "00757c90_TEST FAIL\n" : "00757c90_TEST PASS\n");
    return g_fails ? 1 : 0;
}
