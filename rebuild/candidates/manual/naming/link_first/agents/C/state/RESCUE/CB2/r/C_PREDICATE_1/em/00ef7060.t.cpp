// Behaviour test of 0x00EF7060, the implicit copy constructor of the five-term NScript::CPredicate_And, linked with the row's own object: a filled predicate is copied; every thing is copied
// once, from its own place to its own place, every level and every term gets the table of its class, and slot 2 of each table ends what stands there, with and without the free.
// TERMS terms: TERMS - 1 tables of the nested predicates (the whole one first, the pair last), then the terms from left to right.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@Copy@12=??0?$CPredicate_And@V?$CPredicate_And@V?$CPredicate_And@V?$CPredicate_And@VCIsThingAlive@NScript@@V12@@NScript@@VCIsThingAlive@2@@NScript@@VCIsThingAlive@2@@NScript@@VCIsThingAlive@2@@NScript@@QAE@ABV01@@Z")
#pragma comment(linker, "/alternatename:??0CScriptThing@@QAE@ABV0@@Z=@ThingCopy@12")
#pragma comment(linker, "/alternatename:??1CIsThingAlive@NScript@@UAE@XZ=@TermEnd@8")
#pragma comment(linker, "/alternatename:??RCIsThingAlive@NScript@@UBE_NXZ=@Test1@8")
#pragma comment(linker, "/alternatename:?Clone@CIsThingAlive@NScript@@UBEPAVCPredicateBase@2@XZ=@Clone1@8")
#pragma comment(linker, "/alternatename:??R?$CPredicate_And@VCIsThingAlive@NScript@@V12@@NScript@@UBE_NXZ=@Test2@8")
#pragma comment(linker, "/alternatename:?Clone@?$CPredicate_And@VCIsThingAlive@NScript@@V12@@NScript@@UBEPAVCPredicateBase@2@XZ=@Clone2@8")
#pragma comment(linker, "/alternatename:??R?$CPredicate_And@V?$CPredicate_And@VCIsThingAlive@NScript@@V12@@NScript@@VCIsThingAlive@2@@NScript@@UBE_NXZ=@Test3@8")
#pragma comment(linker, "/alternatename:?Clone@?$CPredicate_And@V?$CPredicate_And@VCIsThingAlive@NScript@@V12@@NScript@@VCIsThingAlive@2@@NScript@@UBEPAVCPredicateBase@2@XZ=@Clone3@8")
#pragma comment(linker, "/alternatename:??R?$CPredicate_And@V?$CPredicate_And@V?$CPredicate_And@VCIsThingAlive@NScript@@V12@@NScript@@VCIsThingAlive@2@@NScript@@VCIsThingAlive@2@@NScript@@UBE_NXZ=@Test4@8")
#pragma comment(linker, "/alternatename:?Clone@?$CPredicate_And@V?$CPredicate_And@V?$CPredicate_And@VCIsThingAlive@NScript@@V12@@NScript@@VCIsThingAlive@2@@NScript@@VCIsThingAlive@2@@NScript@@UBEPAVCPredicateBase@2@XZ=@Clone4@8")
#pragma comment(linker, "/alternatename:??R?$CPredicate_And@V?$CPredicate_And@V?$CPredicate_And@V?$CPredicate_And@VCIsThingAlive@NScript@@V12@@NScript@@VCIsThingAlive@2@@NScript@@VCIsThingAlive@2@@NScript@@VCIsThingAlive@2@@NScript@@UBE_NXZ=@Test5@8")
#pragma comment(linker, "/alternatename:?Clone@?$CPredicate_And@V?$CPredicate_And@V?$CPredicate_And@V?$CPredicate_And@VCIsThingAlive@NScript@@V12@@NScript@@VCIsThingAlive@2@@NScript@@VCIsThingAlive@2@@NScript@@VCIsThingAlive@2@@NScript@@UBEPAVCPredicateBase@2@XZ=@Clone5@8")
#pragma comment(linker, "/alternatename:??_GCPredicateBase@NScript@@UAEPAXI@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??_GCIsThingAlive@NScript@@UAEPAXI@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??_G?$CPredicate_And@VCIsThingAlive@NScript@@V12@@NScript@@UAEPAXI@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??_G?$CPredicate_And@V?$CPredicate_And@VCIsThingAlive@NScript@@V12@@NScript@@VCIsThingAlive@2@@NScript@@UAEPAXI@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??_G?$CPredicate_And@V?$CPredicate_And@V?$CPredicate_And@VCIsThingAlive@NScript@@V12@@NScript@@VCIsThingAlive@2@@NScript@@VCIsThingAlive@2@@NScript@@UAEPAXI@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??_G?$CPredicate_And@V?$CPredicate_And@V?$CPredicate_And@V?$CPredicate_And@VCIsThingAlive@NScript@@V12@@NScript@@VCIsThingAlive@2@@NScript@@VCIsThingAlive@2@@NScript@@VCIsThingAlive@2@@NScript@@UAEPAXI@Z=_Unexpected")

extern "C" void Unexpected() { std::printf("FAIL unexpected call\n"); std::exit(2); }
enum { TERMS = 5 };
typedef const void* const* Table;
struct Thing { long Word[3]; };                                                                  // CScriptThing, 12 bytes
struct Term { Table Slots; Thing Subject; };                                                     // NScript::CIsThingAlive, 16 bytes
struct Predicate { Table Level[TERMS - 1]; Term Terms[TERMS]; };
static char g_log[512];
static void Log(const char* what, int number) { char t[32]; std::sprintf(t, "%s%d ", what, number); if (std::strlen(g_log) + std::strlen(t) < sizeof g_log) std::strcat(g_log, t); else Unexpected(); }
static Predicate g_from, g_to[3]; static Predicate* const g_copy = g_to + 1;
extern "C" Thing* __fastcall ThingCopy(Thing* to, int, const Thing* from)
{
    for (int i = 0; i < TERMS; ++i) if (to == &g_copy->Terms[i].Subject)
    {
        if (from != &g_from.Terms[i].Subject) Unexpected();
        *to = *from; Log("copy", i + 1); return to;
    }
    Unexpected(); return 0;
}
extern "C" void __fastcall TermEnd(Term* t, int) { for (int i = 0; i < TERMS; ++i) if (t == &g_copy->Terms[i]) { Log("end", i + 1); return; } Unexpected(); }
static void* g_freed;
void* operator new(size_t) { Unexpected(); return 0; }
void operator delete(void* p) { if (g_freed || !p) Unexpected(); g_freed = p; Log("free", 0); }
extern "C" bool __fastcall Test1(const void*, int) { Log("test", 1); return true; }
extern "C" void* __fastcall Clone1(const void*, int) { Log("clone", 1); return 0; }
extern "C" bool __fastcall Test2(const void*, int) { Log("test", 2); return true; }
extern "C" void* __fastcall Clone2(const void*, int) { Log("clone", 2); return 0; }
extern "C" bool __fastcall Test3(const void*, int) { Log("test", 3); return true; }
extern "C" void* __fastcall Clone3(const void*, int) { Log("clone", 3); return 0; }
extern "C" bool __fastcall Test4(const void*, int) { Log("test", 4); return true; }
extern "C" void* __fastcall Clone4(const void*, int) { Log("clone", 4); return 0; }
extern "C" bool __fastcall Test5(const void*, int) { Log("test", 5); return true; }
extern "C" void* __fastcall Clone5(const void*, int) { Log("clone", 5); return 0; }
extern "C" Predicate* __fastcall Copy(Predicate* self, int, const Predicate* other);
typedef bool (__fastcall *Test)(const void*, int);
typedef void* (__fastcall *Clone)(const void*, int);
typedef void* (__fastcall *Destroy)(void*, int, unsigned int);
#define CHECK(x) if (!(x)) { std::printf("00ef7060_TEST FAIL line %d [%s]\n", __LINE__, g_log); return 1; }
static bool Said(const char* expected) { bool same = !std::strcmp(g_log, expected); if (same) g_log[0] = 0; return same; }
static void Fill()
{
    static const char tables[TERMS * 2] = { 0 }; int i, w;                                       // the source's table words are no tables: a copy that takes them over is seen
    std::memset(g_to, 0xA5, sizeof g_to);
    for (i = 0; i < TERMS - 1; ++i) g_from.Level[i] = reinterpret_cast<Table>(tables + i);
    for (i = 0; i < TERMS; ++i) { g_from.Terms[i].Slots = reinterpret_cast<Table>(tables + TERMS + i); for (w = 0; w < 3; ++w) g_from.Terms[i].Subject.Word[w] = 100 * (i + 1) + w; }
    g_freed = 0; g_log[0] = 0;
}
static bool Untouched(const void* p) { for (size_t i = 0; i < sizeof(Predicate); ++i) if (static_cast<const unsigned char*>(p)[i] != 0xA5) return false; return true; }
static const char* Ends(int terms, bool freed)                                                   // the terms of a predicate end from right to left
{
    static char t[128]; t[0] = 0; for (int i = terms; i > 0; --i) std::sprintf(t + std::strlen(t), "end%d ", i); if (freed) std::strcat(t, "free0 "); return t;
}
int main()
{
    int i, w; char expected[32]; Predicate before;
    CHECK(sizeof(Predicate) == 4 * (TERMS - 1) + 16 * TERMS);
    Fill(); before = g_from;
    CHECK(Copy(g_copy, 0, &g_from) == g_copy);
    char copies[128] = ""; for (i = 1; i <= TERMS; ++i) std::sprintf(copies + std::strlen(copies), "copy%d ", i);
    CHECK(Said(copies) && !std::memcmp(&before, &g_from, sizeof before) && Untouched(g_to) && Untouched(g_to + 2));
    for (i = 0; i < TERMS; ++i) for (w = 0; w < 3; ++w) CHECK(g_copy->Terms[i].Subject.Word[w] == 100 * (i + 1) + w);
    const Predicate made = *g_copy;                                                              // the tables, before anything is ended
    for (i = 0; i < TERMS - 1; ++i) CHECK(made.Level[i] != g_from.Level[i]); for (i = 0; i < TERMS; ++i) CHECK(made.Terms[i].Slots != g_from.Terms[i].Slots);
    for (i = 0; i < TERMS - 1; ++i)                                                              // the level at 4 * i holds TERMS - i terms
    {
        std::sprintf(expected, "test%d clone%d ", TERMS - i, TERMS - i);
        reinterpret_cast<Test>(made.Level[i][0])(&g_copy->Level[i], 0); reinterpret_cast<Clone>(made.Level[i][1])(&g_copy->Level[i], 0); CHECK(Said(expected));
    }
    for (i = 0; i < TERMS; ++i)
    {
        CHECK(made.Terms[i].Slots == made.Terms[0].Slots);
        reinterpret_cast<Test>(made.Terms[i].Slots[0])(&g_copy->Terms[i], 0); reinterpret_cast<Clone>(made.Terms[i].Slots[1])(&g_copy->Terms[i], 0); CHECK(Said("test1 clone1 "));
    }
    for (unsigned int flags = 0; flags < 2; ++flags)
    {
        for (i = 0; i < TERMS - 1; ++i)
        {
            *g_copy = made; g_freed = 0; void* part = &g_copy->Level[i];
            CHECK(reinterpret_cast<Destroy>(made.Level[i][2])(part, 0, flags) == part && Said(Ends(TERMS - i, flags != 0)) && g_freed == (flags ? part : 0));
            for (w = 0; w < TERMS - 1; ++w) CHECK(w < i ? g_copy->Level[w] == made.Level[w] : g_copy->Level[w] == g_copy->Level[TERMS - 2]);   // the ended levels are left with the base's table
            const Table base = g_copy->Level[TERMS - 2]; for (w = 0; w < TERMS - 1; ++w) CHECK(base != made.Level[w]);
            CHECK(base != made.Terms[0].Slots); g_freed = 0;
            CHECK(reinterpret_cast<Destroy>(base[2])(part, 0, flags) == part && Said(flags ? "free0 " : "") && g_freed == (flags ? part : 0));
        }
        for (i = 0; i < TERMS; ++i)
        {
            *g_copy = made; g_freed = 0; Term* term = &g_copy->Terms[i]; std::sprintf(expected, flags ? "end%d free0 " : "end%d ", i + 1);
            CHECK(reinterpret_cast<Destroy>(made.Terms[i].Slots[2])(term, 0, flags) == term && Said(expected) && g_freed == (flags ? static_cast<void*>(term) : 0));
        }
    }
    CHECK(Untouched(g_to) && Untouched(g_to + 2));
    std::printf("00ef7060_TEST PASS\n");
    return 0;
}
