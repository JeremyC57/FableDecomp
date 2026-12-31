// Behaviour test for 0x0047A8E0 CHeroLogBook::AddObjectiveToQuest: links the row's object; the row and its callees are bound by their linker names.
#pragma comment(linker, "/alternatename:??8?$CBasicString@D@@QBE_NPBD@Z=@text_eq@12")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@XZ=@string_new@4")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@string_delete@4")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@ABV0@@Z=@string_copy@12")
#pragma comment(linker, "/alternatename:?_M_insert_overflow@?$vector@VCQuestObjectiveDesc@CHeroLogBook@@V?$allocator@VCQuestObjectiveDesc@CHeroLogBook@@@std@@@std@@IAEXPAVCQuestObjectiveDesc@CHeroLogBook@@ABV34@ABU__false_type@2@I_N@Z=@overflow@28")
#pragma comment(linker, "/alternatename:??4CCharString@@QAEABV0@PBD@Z=@assign@12")
#pragma comment(linker, "/alternatename:??YCCharString@@QAEABV0@ABV0@@Z=@append@12")
#pragma comment(linker, "/alternatename:?Sprintf@CCharString@@QAAXPBDZZ=_format")
#pragma comment(linker, "/alternatename:@row@20=?AddObjectiveToQuest@CHeroLogBook@@QAE_NKKABVCCharString@@@Z")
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
struct Objective { unsigned long id; char* text; unsigned char done; unsigned char pad[3]; };
struct Quest { unsigned long id; long a; long b; Objective* first; Objective* last; Objective* end; };
struct Book { Quest* first; Quest* last; Quest* end; };
static Quest* g_quest; static int g_over; static char g_text[200];
extern "C" int __fastcall text_eq(const char* t, void*, const char* other) { return strcmp(t, other) == 0; }
extern "C" char** __fastcall assign(char** t, void*, const char* s) { free(*t); *t = _strdup(s); return t; }
extern "C" char** __fastcall append(char** t, void*, char* const* s) { char* n = (char*)malloc(strlen(Text(*t)) + strlen(Text(*s)) + 1); strcpy(n, Text(*t)); strcat(n, Text(*s)); free(*t); *t = n; return t; }
extern "C" void __cdecl format(char** t, const char* f, unsigned long id) { char b[64]; sprintf(b, f, id); free(*t); *t = _strdup(b); }
extern "C" void __fastcall overflow(Objective** t, void*, Objective* pos, const Objective* x, const void* tag, unsigned n, unsigned char at_end)
{ ++g_over; if (!g_quest || t != &g_quest->first || pos != g_quest->last || !tag || n != 1 || at_end != 1 || x->id != 77 || x->done || strcmp(Text(x->text), g_text)) ++g_bad; }
extern "C" int __fastcall row(Book* t, void*, unsigned long quest, unsigned long objective, char* const* description);

int main()
{
    static const char* const texts[] = { 0, "", "x", "Find the bandit camp" };
    for (int d = 0; d < 4; ++d) for (int quests = 0; quests <= 3; ++quests) for (int target = 0; target <= quests; ++target) for (int room = 0; room < 3; ++room) {
        ++g_case;
        Objective obj[3][3]; Quest q[4], was[4]; memset(obj, 0xEE, sizeof obj); memset(q, 0xEE, sizeof q);
        for (int i = 0; i < quests; ++i) { q[i].id = i == quests - 1 && target < i ? 500 + target : 500 + i; q[i].first = obj[i]; q[i].last = obj[i] + 1; q[i].end = obj[i] + 1 + room; }   // the last quest repeats the number: only the first one counts
        memcpy(was, q, sizeof q); Book b = { q, q + quests, q + 4 }; char* description = (char*)texts[d];
        g_quest = target < quests ? &q[target] : 0; g_over = g_live = g_bad = 0;
        if (d < 2) strcpy(g_text, "This quest objective has no description!"); else sprintf(g_text, "77-%s", texts[d]);
        CHECK((row(&b, 0, 500 + target, 77, &description) & 0xff) == 1);
        CHECK(g_bad == 0 && description == texts[d] && b.first == q && b.last == q + quests && b.end == q + 4);
        bool stored = g_quest && room > 0; CHECK(g_over == (g_quest && room == 0) && g_live == (stored ? 1 : 0));
        if (stored) { Objective* o = &obj[target][1]; CHECK(o->id == 77 && o->done == 0 && strcmp(Text(o->text), g_text) == 0); free(o->text); memset(o, 0xEE, sizeof *o); was[target].last = obj[target] + 2; }
        CHECK(memcmp(was, q, sizeof q) == 0); for (int k = 0; k < (int)sizeof obj; ++k) CHECK(((unsigned char*)obj)[k] == 0xEE);
    }
    puts("0047a8e0_TEST PASS");
    return 0;
}
