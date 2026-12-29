// Behaviour test for 0x007893AE: std::vector<std::pair<CIntelligentPointer<CThing>, long>>::_M_insert_overflow: the growth insert
// linked with the row's own object: the new size, the order of old and new elements, what is given back and the three pointers.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
struct SElement { long Field[3]; };
extern "C" SElement* __fastcall CopyElement(SElement* self, int, const SElement* from) { *self = *from; return self; }                            // the pair's copy constructor
#pragma comment(linker, "/alternatename:??0?$pair@V?$CIntelligentPointer@VCThing@@@@J@std@@QAE@ABU01@@Z=@CopyElement@12")

struct SVector { SElement* Start; SElement* Finish; SElement* EndOfStorage; };
static SVector* g_self; static int g_clears; static SElement* g_cleared;
extern "C" void __fastcall Clear(SVector* self) { ++g_clears; CHECK(self == g_self); g_cleared = self->Start; }
#pragma comment(linker, "/alternatename:?_M_clear@?$vector@U?$pair@V?$CIntelligentPointer@VCThing@@@@J@std@@V?$allocator@U?$pair@V?$CIntelligentPointer@VCThing@@@@J@std@@@2@@std@@IAEXXZ=@Clear@4")
extern "C" SElement* __fastcall Allocate(void* self, int, unsigned int count, const void* hint) { CHECK(self == &g_self->EndOfStorage && hint == 0); return (SElement*)malloc((count + 1) * sizeof(SElement)); }
#pragma comment(linker, "/alternatename:?allocate@?$allocator@U?$pair@V?$CIntelligentPointer@VCThing@@@@J@std@@@std@@QAEPAU?$pair@V?$CIntelligentPointer@VCThing@@@@J@2@IPBX@Z=@Allocate@16")
static void Before() { g_clears = 0; }
static void After(SElement* old) { CHECK(g_clears == 1 && g_cleared == old); }
extern "C" void __fastcall Function(SVector* self, int, SElement* position, const SElement* value, const void* tag, unsigned int fill, unsigned long atEnd);
#pragma comment(linker, "/alternatename:@Function@28=?_M_insert_overflow@?$vector@U?$pair@V?$CIntelligentPointer@VCThing@@@@J@std@@V?$allocator@U?$pair@V?$CIntelligentPointer@VCThing@@@@J@std@@@2@@std@@IAEXPAU?$pair@V?$CIntelligentPointer@VCThing@@@@J@2@ABU32@ABU__false_type@2@I_N@Z")
static SElement Make(int i) { SElement e; for (int k = 0; k < 3; ++k) e.Field[k] = 100 * i + k + 1; return e; }
static bool Same(const SElement& a, const SElement& b) { return !memcmp(&a, &b, sizeof(SElement)); }
static void Grow(int count, int at, unsigned int fill, bool atEnd)
{
    static SElement old[8]; int i; for (i = 0; i < 8; ++i) old[i] = Make(i);
    SVector v = { count ? old : 0, count ? old + count : 0, count ? old + count : 0 }; SElement value = Make(50);
    g_self = &v; Before();
    Function(&v, 0, v.Start + at, &value, 0, fill, atEnd ? 0xFFFFFF01 : 0xFFFFFF00);                                      // only the low byte is a bool
    After(count ? old : 0);
    int length = count + (count > (int)fill ? count : (int)fill), size = at + (int)fill + (atEnd ? 0 : count - at);
    CHECK(v.Start != old && v.Finish == v.Start + size && v.EndOfStorage == v.Start + length);
    for (i = 0; i < size && v.Finish == v.Start + size; ++i) CHECK(Same(v.Start[i], i < at ? Make(i) : i < at + (int)fill ? value : Make(i - (int)fill)));
    for (i = 0; i < 8; ++i) CHECK(Same(old[i], Make(i)));
}
int main()
{
    Grow(0, 0, 1, true); Grow(3, 3, 1, true); Grow(3, 1, 1, false); Grow(3, 0, 1, false); Grow(1, 1, 1, false);          // push_back and the insert of one
    Grow(2, 1, 5, false); Grow(4, 2, 3, false); Grow(3, 3, 3, true); Grow(0, 0, 4, false); Grow(3, 1, 0, false);          // several: more, fewer and as many as there are; none
    Grow(4, 2, 1, true);                                                       // told that it is the end: what is behind the place is left out
    printf(g_fails ? "007893ae_TEST FAIL\n" : "007893ae_TEST PASS\n");
    return g_fails ? 1 : 0;
}
