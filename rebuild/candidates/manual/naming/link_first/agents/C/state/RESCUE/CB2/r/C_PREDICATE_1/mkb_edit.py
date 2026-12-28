import os
R='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_PREDICATE_1/'; t=open(R+'mkb.old.py').read()
def r(a,b,n=1):
    global t
    assert t.count(a)==n,(t.count(a),a[:80]); t=t.replace(a,b)
r('''a filled predicate is copied; every thing is copied
// once, from its own place to its own place, every level and every term gets the table of its class, and slot 2 of each table ends what stands there, with and without the free.''',
'''a filled predicate is copied; every thing
// shares the object of its own source and counts once more, one thing holds nothing; every level and every term gets the table of its class, and slot 2 of each table ends what stands there,
// with and without the free. An object that its source still holds stays; one that nobody holds any more goes, and its block is freed.''')
r('''//@S ??0CScriptThing@@QAE@ABV0@@Z @ThingCopy@12
//@S ??1CIsThingAlive@NScript@@UAE@XZ @TermEnd@8
''','''//@S ??1CBaseClass@@UAE@XZ @BaseEnd@8
''')
r('struct Thing { long Word[3]; };                                                                  // CScriptThing, 12 bytes',
'''struct Block { unsigned long Count; void (__fastcall *Delete)(void*); void* Data; };             // CCPPointerInfo
struct Thing { Table Slots; void* Data; Block* Info; };                                          // CScriptThing, 12 bytes''')
i=t.index('extern "C" Thing* __fastcall ThingCopy'); j=t.index('static void* g_freed;')
t=t[:i]+'''static char g_object[TERMS]; static Block g_block[TERMS];
extern "C" void __fastcall BaseEnd(Thing* t, int) { for (int i = 0; i < TERMS; ++i) if (t == &g_copy->Terms[i].Subject) { Log("end", i + 1); return; } Unexpected(); }
static void __fastcall Gone(void* data) { for (int i = 0; i < TERMS; ++i) if (data == g_object + i) { Log("gone", i + 1); return; } Unexpected(); }
'''+t[j:]
r('void operator delete(void* p) { if (g_freed || !p) Unexpected(); g_freed = p; Log("free", 0); }','void operator delete(void* p)\n{\n    for (int i = 0; i < TERMS; ++i) if (p == g_block + i) { Log("block", i + 1); return; }\n    if (g_freed || !p) Unexpected(); g_freed = p; Log("free", 0);\n}')
r('g_from.Terms[i].Slots = reinterpret_cast<Table>(tables + TERMS + i); for (w = 0; w < 3; ++w) g_from.Terms[i].Subject.Word[w] = 100 * (i + 1) + w; }',
  'g_from.Terms[i].Slots = g_from.Terms[i].Subject.Slots = reinterpret_cast<Table>(tables + TERMS + i); }\n    for (i = 0; i < TERMS; ++i) { Thing& t = g_from.Terms[i].Subject; t.Data = i == EMPTY ? 0 : g_object + i; t.Info = i == EMPTY ? 0 : g_block + i; }\n    Hold(1);')
r('static void Fill()\n','static void Hold(unsigned long count) { for (int i = 0; i < TERMS; ++i) { g_block[i].Count = count; g_block[i].Delete = &Gone; g_block[i].Data = g_object + i; } }\nstatic bool Held(int first, int end, unsigned long inside, unsigned long outside)                // the blocks of the terms [first, end) and the others\n{\n    for (int i = 0; i < TERMS; ++i) if (g_block[i].Count != (i >= first && i < end && i != EMPTY ? inside : outside)) return false;\n    return true;\n}\nstatic void Fill()\n')
r('static const char tables[TERMS * 2] = { 0 }; int i, w; ','static const char tables[TERMS * 2] = { 0 }; int i;    ')
r('enum { TERMS = %d };','enum { TERMS = %d, EMPTY = 1 };                                                                  // the second thing holds nothing')
r('''static const char* Ends(int terms, bool freed)                                                   // the terms of a predicate end from right to left
{
    static char t[128]; t[0] = 0; for (int i = terms; i > 0; --i) std::sprintf(t + std::strlen(t), "end%%d ", i); if (freed) std::strcat(t, "free0 "); return t;
}''','''static const char* Ends(int first, int end, bool last, bool freed)                               // the terms end from right to left; the last holder lets the object go
{
    static char t[256]; t[0] = 0;
    for (int i = end - 1; i >= first; --i) std::sprintf(t + std::strlen(t), last && i != EMPTY ? "gone%%d block%%d end%%d " : "end%%d ", i + 1, i + 1, i + 1);
    if (freed) std::strcat(t, "free0 "); return t;
}''')
r('''    char copies[128] = ""; for (i = 1; i <= TERMS; ++i) std::sprintf(copies + std::strlen(copies), "copy%%d ", i);
    CHECK(Said(copies) && !std''','''    CHECK(Said("") && Held(0, TERMS, 2, 1) && !std''')
r('for (i = 0; i < TERMS; ++i) for (w = 0; w < 3; ++w) CHECK(g_copy->Terms[i].Subject.Word[w] == 100 * (i + 1) + w);',
'''for (i = 0; i < TERMS; ++i)
    {
        const Thing& to = g_copy->Terms[i].Subject; const Thing& from = g_from.Terms[i].Subject;
        CHECK(to.Data == from.Data && to.Info == from.Info && to.Slots != from.Slots && to.Slots == g_copy->Terms[0].Subject.Slots);
        CHECK(to.Slots != g_copy->Terms[i].Slots && reinterpret_cast<size_t>(to.Slots) != 0xA5A5A5A5);
    }''')
r('    for (unsigned int flags = 0; flags < 2; ++flags)\n    {\n','    for (unsigned int run = 0; run < 4; ++run)                                                  // with and without the free, held once more or not\n    {\n        const unsigned int flags = run & 1; const unsigned long count = run < 2 ? 2 : 1; const bool last = count == 1;\n')
r('*g_copy = made; g_freed = 0; void* part','*g_copy = made; Hold(count); g_freed = 0; void* part')
r('Said(Ends(TERMS - i, flags != 0)) && g_freed','Said(Ends(0, TERMS - i, last, flags != 0)) && Held(0, TERMS - i, count - 1, count) && g_freed')
r('*g_copy = made; g_freed = 0; Term* term = &g_copy->Terms[i]; std::sprintf(expected, flags ? "end%%d free0 " : "end%%d ", i + 1);','*g_copy = made; Hold(count); g_freed = 0; Term* term = &g_copy->Terms[i];')
r('== term && Said(expected) && g_freed','== term && Said(Ends(i, i + 1, last, flags != 0)) && Held(i, i + 1, count - 1, count) && g_freed')
open(R+'mkb.py','w').write(t)
