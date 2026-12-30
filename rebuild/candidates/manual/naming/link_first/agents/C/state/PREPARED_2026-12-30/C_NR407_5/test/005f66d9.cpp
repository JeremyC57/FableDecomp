// Behaviour test for 0x005F66D9: CTCInventoryAbilities::SetExpressionToButton(expression, button) -- a button has one expression, an expression one button; none or less takes the button out
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
struct Pair { long Key, Value; };
struct Map { Pair* First; Pair* Last; Pair* End; char Compare; bool Dirty; char Rest[2]; };
extern "C" void __fastcall PushBack(Map* self, void*, const Pair* pair) { CHECK(self->Last != self->End); *self->Last++ = *pair; Log("push"); }
#pragma comment(linker, "/alternatename:?push_back@?$vector@U?$pair@JJ@std@@V?$allocator@U?$pair@JJ@std@@@2@@std@@QAEXABU?$pair@JJ@2@@Z=@PushBack@12")
extern "C" Pair* __fastcall Erase(Map* self, void*, Pair* at) { CHECK(at >= self->First && at < self->Last); for (Pair* p = at; p + 1 != self->Last; ++p) *p = p[1]; --self->Last; Log("erase"); return at; }
extern "C" void __fastcall Sort(Map* self) { CHECK((char&)self->Dirty == 1); for (Pair* a = self->First; a != self->Last; ++a) for (Pair* b = a + 1; b < self->Last; ++b) if (b->Key < a->Key) { Pair t = *a; *a = *b; *b = t; } self->Dirty = false; Log("sort"); }
#pragma comment(linker, "/alternatename:?erase@?$vector@U?$pair@JJ@std@@V?$allocator@U?$pair@JJ@std@@@2@@std@@QAEPAU?$pair@JJ@2@PAU32@@Z=@Erase@12")
#pragma comment(linker, "/alternatename:?Sort@?$CVectorMap@JJV?$CKeyPairCompareLess@JJ@@@@QAEXXZ=@Sort@4")

extern "C" void __fastcall Function(void* self, void*, long expression, long button);
#pragma comment(linker, "/alternatename:@Function@16=?SetExpressionToButton@CTCInventoryAbilities@@QAEXJJ@Z")

int main()
{
    static char object[0x200]; static Pair pairs[16]; Map& map = At<Map>(object, 0x1C8);
    for (int set = 0; set < 16; ++set) for (long button = 0; button < 6; ++button) for (long expression = -1; expression < 6; ++expression) {
        // buttons 1 to 4 hold the expressions 4, 3, 2, 1 where the bit of the button is set
        long model[8]; int b, n = 0; memset(model, 0, sizeof model); memset(object, 0, sizeof object); map.First = pairs; map.End = pairs + 16;
        for (b = 0; b < 16; ++b) { pairs[b].Key = -100 - b; pairs[b].Value = 5; }
        for (b = 1; b <= 4; ++b) if (set >> (b - 1) & 1) { pairs[n].Key = b; pairs[n++].Value = model[b] = 5 - b; }
        map.Last = pairs + n; const char* want = "";
        bool had = model[button] != 0, moved = false; if (expression > 0) for (b = 1; b <= 4; ++b) if (model[b] == expression) { model[b] = 0; moved = true; if (b == button) had = false; }
        if (expression <= 0) { model[button] = 0; if (had) want = "erase "; } else { model[button] = expression; want = had ? moved ? "erase " : "" : moved ? "erase push sort " : "push sort "; }
        Function(object, 0, expression, button); EXPECT(want); CHECK(map.First == pairs && !map.Dirty);
        Pair* p = map.First; for (b = 0; b < 8; ++b) if (model[b]) { CHECK(p != map.Last && p->Key == b && p->Value == model[b]); ++p; } CHECK(p == map.Last);
    }
    printf(g_fails ? "005f66d9_TEST FAIL\n" : "005f66d9_TEST PASS\n");
    return g_fails ? 1 : 0;
}
