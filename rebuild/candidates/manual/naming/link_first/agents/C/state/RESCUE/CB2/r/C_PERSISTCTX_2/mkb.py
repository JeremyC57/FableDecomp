# mkb.py : the 7 test texts -> b/ROW.cpp (gen.py makes et/ROW.cpp from them)
K='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_PERSISTCTX_2/'
SYM=dict(l.split('\t') for l in '''009badd0	??0CPersistContext@@QAE@AAVCStringParser@@P6IXABVCCharString@@@Z_NPBVCDefinitionManager@@PBVCSymbolMap@@PAV2@@Z
009ba9d0	?Init@CPersistContext@@QAEXAAVCStringParser@@P6IXABVCCharString@@@Z_NPBVCDefinitionManager@@PBVCSymbolMap@@PAV3@@Z
009bb0d0	?CleanOutLine@CPersistContext@@IAEXJJ@Z
009bb110	?TransferVectorLoadText@CPersistContext@@IAEXPBDAAVCPersistContext_TransferableVectorGenericType@@@Z
009bba40	?TransferObjectLoadText@CPersistContext@@IAEXPBDAAVCPersistContext_TransferableComponentGenericType@@@Z
009bbcc0	?TransferSubComponentLoadText@CPersistContext@@IAEXPBDAAVCPersistContext_TransferableSubComponentGenericType@@@Z
009bc120	?TransferVectorOfSubComponentsLoadText@CPersistContext@@IAEXPBDAAVCPersistContext_TransferableVectorOfSubComponentsGenericType@@@Z'''.split('\n'))
LAY='''// String, parser and context as fable_string.h, engine/CStringParser.h and engine/CPersistContext.h lay them out.
struct Data { char* Letters; unsigned long Length, Room; long NoRefs; };
struct String { Data* PStringData; };
typedef void (__fastcall* Callback)(const String&);
struct Parser { void* Vptr; const char* Text; unsigned long BaseLineOffset; String Filename, TempCharString; void** Comments; Callback ErrorCallback; bool InQuotes; char Pad[3]; unsigned long StringPos, Line; };
struct Context { const void* Definitions; const void* Symbols; Parser* PParser; Callback ErrorCallback; String* PStringToClean; bool UseDefaults, UseCRCCheck, SingleTransfer, Finished; int Mode; bool Binary; char Pad[3]; void* Rest[3]; };
'''
CB='''static void __fastcall OnContextError(const String&) { Unexpected(); }
static void __fastcall OnParserError(const String&) { Unexpected(); }
'''
SUP=LAY+CB+'''
static int g_bad, g_parsers;
extern "C" const char NullLetter = 0;
// Every string that the function makes is noted by its place and has to be given back once.
static const String* g_live[64];
static int g_strings;
static void Note(const String* s, bool made)
{
    int place = -1;
    for (int i = 0; i < 64; ++i) if (g_live[i] == s) place = i;
    if (made == (place >= 0)) g_bad = 1;
    if (made) { place = 0; while (place < 63 && g_live[place]) ++place; }
    if (place >= 0) g_live[place] = made ? s : 0;
    g_strings += made ? 1 : -1;
}
static bool Lives(const String* s) { for (int i = 0; i < 64; ++i) if (g_live[i] == s) return true; g_bad = 1; return false; }
static const char* Letters(const String& s) { return s.PStringData ? s.PStringData->Letters : ""; }
static void Put(String* s, const char* text, long length)
{
    Data* d = static_cast<Data*>(std::malloc(sizeof(Data) + length + 1)); d->Letters = reinterpret_cast<char*>(d + 1);
    std::memcpy(d->Letters, text, length); d->Letters[length] = 0; d->Length = length; d->Room = length + 1; d->NoRefs = 1; s->PStringData = d;
}
static String* Make(String* s, const char* text, long length) { Note(s, true); Put(s, text, length < 0 ? long(std::strlen(text)) : length); return s; }
extern "C" String* __fastcall StringConstructor(String* s, int, const char* text, long length) { return Make(s, text, length); }
extern "C" String* __fastcall StringDefault(String* s) { Note(s, true); s->PStringData = 0; return s; }
extern "C" void __fastcall StringDestructor(String* s) { Note(s, false); std::free(s->PStringData); s->PStringData = 0; }
extern "C" String* __fastcall StringAssign(String* s, int, const String* other) { Data* old = s->PStringData; Lives(s); Lives(other); Put(s, Letters(*other), long(std::strlen(Letters(*other)))); std::free(old); return s; }
extern "C" String* __fastcall StringJoin(String* result, const char* a, const String* b) { char t[128]; std::strcpy(t, a); std::strcat(t, Letters(*b)); return Make(result, t, -1); }

// The parser: the same answers as CStringParser gives, the quote state left alone.
extern "C" void* __fastcall BaseConstructor(void* base) { ++g_parsers; return base; }
extern "C" void __fastcall BaseDestructor(void*) { --g_parsers; }
extern "C" void __fastcall ParserInit(Parser* p, int, const char* text, Callback callback, const String* filename, long offset)
{
    p->Text = text; p->ErrorCallback = callback; p->BaseLineOffset = offset; StringAssign(&p->Filename, 0, filename); p->InQuotes = false; p->StringPos = p->Line = 0;
}
static Parser* NewParser(Parser* p)
{
    ++g_parsers; p->Vptr = 0; StringDefault(&p->Filename); StringDefault(&p->TempCharString);
    p->Comments = static_cast<void**>(std::malloc(16)); p->Comments[0] = p->Comments[1] = p->Comments;      // an empty list
    return p;
}
extern "C" Parser* __fastcall ParserFromLetters(Parser* p, int, const char* text, Callback callback, const String* filename, long offset) { NewParser(p); ParserInit(p, 0, text, callback, filename, offset); return p; }
extern "C" Parser* __fastcall ParserCopy(Parser* p, int, const Parser* other) { NewParser(p); ParserInit(p, 0, other->Text, other->ErrorCallback, &other->Filename, other->BaseLineOffset); p->StringPos = other->StringPos; return p; }
static bool InWord(char c) { return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') || c == '_'; }
static const char* Here(const Parser* p) { return p->Text + p->StringPos; }
static void White(Parser* p) { while (*Here(p) == ' ' || *Here(p) == '\\n') ++p->StringPos; }
extern "C" bool __fastcall SkipPastWholeString(Parser* p, int, const String* s)
{
    long n = long(std::strlen(Letters(*s))); Lives(s);
    for (const char* f = Here(p); (f = std::strstr(f, Letters(*s))) != 0; ++f)
        if ((f == p->Text || !InWord(f[-1])) && !InWord(f[n])) { p->StringPos = f - p->Text + n; return true; }
    return false;
}
extern "C" bool __fastcall SkipPastString(Parser* p, int, const String* s)
{
    const char* f = std::strstr(Here(p), Letters(*s)); Lives(s);
    p->StringPos = f ? f - p->Text + std::strlen(Letters(*s)) : std::strlen(p->Text) + 1; return f != 0;
}
extern "C" void __fastcall SetStringPos(Parser* p, int, unsigned long n) { p->StringPos = n; }
extern "C" String* __fastcall ReadAsSymbol(Parser* p, int, String* result) { White(p); Make(result, Here(p), *Here(p) ? 1 : 0); p->StringPos += result->PStringData->Length; return result; }
extern "C" String* __fastcall ReadAsString(Parser* p, int, String* result) { White(p); long n = 0; while (InWord(Here(p)[n])) ++n; Make(result, Here(p), n); p->StringPos += n; return result; }
extern "C" String* __fastcall ReadAsStringUntilPastString(Parser* p, int, String* result, const String* end)
{
    const char* f = std::strstr(Here(p), Letters(*end)); long n = f ? long(f - Here(p) + std::strlen(Letters(*end))) : long(std::strlen(Here(p)));
    Lives(end); Make(result, Here(p), n); p->StringPos += n; return result;
}
static long Number(Parser* p) { char* end; White(p); long n = std::strtol(Here(p), &end, 10); p->StringPos = end - p->Text; return n; }

// What the function does is written down word by word.
static char g_log[512], g_said[256];
static void Log(const char* form, long a = 0, long b = 0) { std::sprintf(g_log + std::strlen(g_log), form, a, b); }
static Context g_context; static Parser g_parser; static String g_clean;
extern "C" void __fastcall ReadLong(Context* context, Parser* parser, long* value) { if (context != &g_context || parser == &g_parser) g_bad = 1; *value = Number(parser); }
extern "C" void __fastcall PersistError(const Context* context, int, const Parser* parser, const String* message) { if (context != &g_context || parser == &g_parser || parser->Text != g_parser.Text) g_bad = 1; std::strcat(g_said, Letters(*message)); }
'''
S_ALL=[('?NullChar@CCharString@@1DB','_NullLetter'),('??0CCharString@@QAE@PBDJ@Z','@StringConstructor@16'),('??0CCharString@@QAE@XZ','@StringDefault@4'),('??1CCharString@@QAE@XZ','@StringDestructor@4'),
('??4CCharString@@QAEABV0@ABV0@@Z','@StringAssign@12'),('??H@YI?AVCCharString@@PBDABV0@@Z','@StringJoin@12'),('??0CBaseClass@@QAE@XZ','@BaseConstructor@4'),('??1CBaseClass@@UAE@XZ','@BaseDestructor@4'),
('?Init@CStringParser@@QAEXPBDP6IXABVCCharString@@@Z1J@Z','@ParserInit@24'),('??0CStringParser@@QAE@PBDP6IXABVCCharString@@@Z1J@Z','@ParserFromLetters@24'),('??0CStringParser@@QAE@ABV0@@Z','@ParserCopy@12'),
('?SkipPastWholeString@CStringParser@@QAE_NABVCCharString@@@Z','@SkipPastWholeString@12'),('?SkipPastString@CStringParser@@QAE_NABVCCharString@@@Z','@SkipPastString@12'),('?SetStringPos@CStringParser@@QAEXK@Z','@SetStringPos@12'),
('?ReadAsSymbol@CStringParser@@QAE?AVCCharString@@XZ','@ReadAsSymbol@12'),('?ReadAsString@CStringParser@@QAE?AVCCharString@@XZ','@ReadAsString@12'),('?ReadAsStringUntilPastString@CStringParser@@QAE?AVCCharString@@ABV2@@Z','@ReadAsStringUntilPastString@16'),
('?TransferIn@CPersistTraitsSLONG@@SIXAAVCPersistContext@@AAVCStringParser@@AAJ@Z','@ReadLong@12'),('?PersistError@CPersistContext@@QBEXABVCStringParser@@ABVCCharString@@@Z','@PersistError@16')]
S_UNK=[('?CheckUnknownSymbols@CPersistContext@@QAEXXZ','@CheckUnknownSymbols@4')]
RUN='''
extern "C" void __fastcall Run(Context*, int, const char* name, %s*);
enum { FINISHED = 1, SINGLE = 2, NO_CLEAN = 4%s };
// text: the parts in braces are the ones that have to be blank afterwards, with the line ends left. Everything that the function made is given back, the
// parser of the context stands where it stood, and nothing in the context changes but Finished.
static bool Loads(const char* marked, const char* name, int how, const char* log, const char* said, bool finished = false)
{
    char text[256], after[256]; int n = 0; bool blank = false;
    for (const char* c = marked; *c; ++c) { if (*c == '{' || *c == '}') { blank = *c == '{'; continue; } text[n] = *c; after[n++] = blank && *c != '\\n' && !(how & NO_CLEAN) ? ' ' : *c; }
    text[n] = after[n] = 0; g_bad = g_parsers = g_strings = 0; std::memset(g_live, 0, sizeof g_live); g_log[0] = g_said[0] = 0;
    String file; Make(&file, "file.txt", -1); Make(&g_clean, text, -1); NewParser(&g_parser); ParserInit(&g_parser, 0, text, OnParserError, &file, 3);
    std::memset(&g_context, 0xCD, sizeof g_context); g_context.Definitions = &g_log; g_context.Symbols = &g_said; g_context.PParser = &g_parser; g_context.ErrorCallback = OnContextError;
    g_context.PStringToClean = how & NO_CLEAN ? 0 : &g_clean; g_context.UseDefaults = false; g_context.UseCRCCheck = false; g_context.SingleTransfer = (how & SINGLE) != 0; g_context.Finished = (how & FINISHED) != 0; g_context.Mode = 0;
    Context context = g_context; Parser parser = g_parser; int strings = g_strings;
%s    context.Finished = finished;
    bool good = !g_bad && g_parsers == 1 && g_strings == strings && !std::memcmp(&context, &g_context, sizeof context) && !std::memcmp(&parser, &g_parser, sizeof parser) && !std::strcmp(Letters(g_clean), after);
    if (!good || std::strcmp(g_log, log) || std::strcmp(g_said, said)) { std::printf("%%s: %%d <%%s> <%%s> <%%s>\\n", marked, good, Letters(g_clean), g_log, g_said); return false; }
    return true;
}
'''
NEST='''static const Context* g_nested;
// A context of its own for the text of one component: it has this text and cleans it, and takes the error functions, the managers and the file name along.
static void Nested(Context* c, long index)
{
    g_nested = c; Parser* p = c->PParser; Lives(&p->Filename);
    if (c->PStringToClean) {
        if (p->Text != Letters(*c->PStringToClean) || !Lives(c->PStringToClean) || c->PStringToClean == &g_clean || std::strcmp(Letters(p->TempCharString), p->Text) || std::strcmp(Letters(p->Filename), "file.txt")
            || c->ErrorCallback != OnContextError || p->ErrorCallback != OnParserError || c->Definitions != g_context.Definitions || c->Symbols != g_context.Symbols || !c->SingleTransfer) g_bad = 1;
        std::strcat(g_log, "<"); std::strcat(g_log, p->Text); Log(">%ld,%ld ", index, p->BaseLineOffset);
    } else {
        if (*p->Text || p->ErrorCallback || *Letters(p->Filename) || p->BaseLineOffset || c->ErrorCallback != OnParserError || c->Definitions || c->Symbols || c->SingleTransfer) g_bad = 1;
        Log("empty ");
    }
    if (c->UseDefaults) Log("defaults ");
    if (c->UseCRCCheck || c->Finished || c->Mode || p->StringPos) g_bad = 1;
}
extern "C" void __fastcall CheckUnknownSymbols(const Context* c) { if (c != g_nested || c == &g_context) g_bad = 1; Log("check "); }
'''
T={}
def t(a,name,sig,says,links,parts,run,body):
    T[a]='// Behaviour test for 0x%s, CPersistContext::%s. It links the row\'s object.\n%s//@T %s %s\n%s%s'%(a.upper(),name,''.join('// %s\n'%x for x in says.split('\n')),sig,SYM[a],''.join('//@S %s %s\n'%x for x in links),'//@K _malloc _free _strlen _strcmp\n')+parts+run+'#define CHECK(x) if (!(x)) { std::printf("%s_TEST FAIL line %%d\\n", __LINE__); return 1; }\n\nint main()\n{\n'%a+body+'    std::printf("%s_TEST PASS\\n");\n    return 0;\n}\n'%a
PAR='''static bool Sets(int filler, bool defaults, const void* definitions, const void* symbols, Parser* parser, Callback callback, String* clean)
{
    Context c, want; std::memset(&c, filler, sizeof c); std::memset(&want, filler, sizeof want);
    want.Definitions = definitions; want.Symbols = symbols; want.PParser = parser; want.ErrorCallback = callback; want.PStringToClean = clean;
    want.UseDefaults = defaults; want.UseCRCCheck = want.SingleTransfer = want.Finished = false; want.Mode = 0;
    %s
    return %ssizeof c == 0x2C && !std::memcmp(&c, &want, sizeof c);
}
'''
CH='''    static int a, b; static Parser parser; static String clean;
    CHECK(Sets(0xCD, true, &a, &b, &parser, OnParserError, &clean));
    CHECK(Sets(0xCD, false, &b, &a, &parser, OnContextError, &clean));
    CHECK(Sets(0xFF, false, 0, 0, &parser, 0, 0) && Sets(0, true, &a, 0, &parser, 0, &clean));
'''
W0='The five pointers and use_defaults go into the context, the mode is MODE_LOAD_TEXT and the three other flags are off;\nBinary, the string to save to and the two streams keep what they held.'
t('009badd0','CPersistContext(CStringParser&, ...)','@Run@32',W0,[],LAY+CB,'extern "C" Context* __fastcall Run(Context*, int, Parser* parser, Callback callback, bool use_defaults, const void* definitions, const void* symbols, String* clean);\n'+PAR%('Context* made = Run(&c, 0, parser, callback, defaults, definitions, symbols, clean);','made == &c && '),CH)
t('009ba9d0','Init(CStringParser&, ...)','@Run@32',W0,[],LAY+CB,'extern "C" void __fastcall Run(Context*, int, Parser* parser, Callback callback, bool use_defaults, const void* definitions, const void* symbols, String* clean);\n'+PAR%('Run(&c, 0, parser, callback, defaults, definitions, symbols, clean);',''),CH)
t('009bb0d0','CleanOutLine(long, long)','@Run@16','The letters from start up to end of the string to clean become blanks, a line end stays; without a string to clean nothing happens.',S_ALL[:1],LAY+'extern "C" const char NullLetter = 0;\n','extern "C" void __fastcall Run(Context*, int, long start, long end);\n','''    char text[] = "ab\\ncd;ef\\ngh"; Data d; d.Letters = text; d.Length = d.Room = 11; d.NoRefs = 1;
    String s; s.PStringData = &d; Context c; std::memset(&c, 0xCD, sizeof c); c.PStringToClean = &s; Context before = c;
    Run(&c, 0, 1, 8); CHECK(!std::strcmp(text, "a \\n     \\ngh"));
    Run(&c, 0, 0, 0); Run(&c, 0, 5, 5); Run(&c, 0, 10, 3); CHECK(!std::strcmp(text, "a \\n     \\ngh"));      // nothing to blank
    Run(&c, 0, 10, 11); CHECK(!std::strcmp(text, "a \\n     \\ng ") && !text[11]);
    CHECK(s.PStringData == &d && d.Letters == text && d.Length == 11 && !std::memcmp(&c, &before, sizeof c));
    s.PStringData = 0; Run(&c, 0, 0, 0);
    c.PStringToClean = 0; Run(&c, 0, 0, 11); CHECK(!std::strcmp(text, "a \\n     \\ng "));
''')
SEMI,BRK,OPEN='"Unable to find terminating semicolon."','"Unable to find terminating bracket."','"Unable to find opening bracket."'
t('009bb110','TransferVectorLoadText(const char*, CPersistContext_TransferableVectorGenericType&)','@Run@16','Every command of the named vector in the text is carried out: .Add(value); .resize(n); .clear(); [i] value;. Each is blanked out of the string\nto clean once its semicolon is found; every fault has its message.',S_ALL,SUP,'''
// The vector: numbers, up to twenty.
struct Vector {
    long Numbers, Value[20];
    virtual long Size() { return Numbers; }
    virtual void Resize(long n) { if (n < 0 || n > 20) { g_bad = 1; return; } Numbers = n; Log("size%ld ", n); }
    virtual void TransferOut(Context&, String&, long) { Unexpected(); }
    virtual void TransferIn(Context& context, Parser& parser, long i) { if (&context != &g_context || &parser == &g_parser || i < 0 || i >= Numbers) { g_bad = 1; return; } Value[i] = Number(&parser); Log("%ld=%ld ", i, Value[i]); }
};
static Vector g_vector; static long g_first;
'''+RUN%('Vector','','    g_vector.Numbers = g_first; Run(&g_context, 0, name, &g_vector);\n'),'''    CHECK(Loads("{v.Add(5);} w.Add(1); {v . Add ( 6 )\\n;}x", "v", 0, "size1 0=5 size2 1=6 ", ""));
    CHECK(Loads("{v.resize(3);}{v[1] 7;}{v[3]8;}{v.resize(2);}", "v", 0, "size3 1=7 size4 3=8 size2 ", ""));
    CHECK(Loads("{long_name.Add(5);}a_long_name.Add(6);", "long_name", 0, "size1 0=5 ", ""));
    CHECK(Loads("{v.Add(5);}", "v", NO_CLEAN, "size1 0=5 ", "") && Loads("nothing", "v", 0, "", "") && Loads("v = 3; v(2);", "v", 0, "", ""));
    CHECK(Loads("v.Add 5);", "v", 0, "", OPEN) && Loads("v.Add(5;", "v", 0, "size1 0=5 ", BRK) && Loads("v.Add(5)x", "v", 0, "size1 0=5 ", SEMI));
    CHECK(Loads("v.resize 5);", "v", 0, "", OPEN) && Loads("v.resize(5;", "v", 0, "", "") && Loads("v.resize(5)x", "v", 0, "size5 ", SEMI));
    CHECK(Loads("v[0)5;", "v", 0, "size1 ", BRK) && Loads("v[0]5x", "v", 0, "size1 0=5 ", SEMI) && Loads("v[1]5;", "v", 0, "", "Out of bounds vector access"));
    CHECK(Loads("v.add(1);", "v", 0, "", "Unknown command add") && Loads("v.Clear();", "v", 0, "", "Unknown command Clear"));
    CHECK(Loads("v.x; {v.Add(1);} v[9]1;", "v", 0, "size1 0=1 ", "Unknown command xOut of bounds vector access"));    // the search goes on after a fault
    g_first = 4;
    CHECK(Loads("{v.clear();}{v.Add(1);}", "v", 0, "size0 size1 0=1 ", "") && Loads("{v[0]1;}{v[3]2;}{v[4]3;}v[6]4;", "v", 0, "0=1 3=2 size5 4=3 ", "Out of bounds vector access"));
    CHECK(Loads("v.clear);", "v", 0, "", OPEN) && Loads("v.clear(;", "v", 0, "", SEMI) && Loads("v.clear()x", "v", 0, "", SEMI));
    CHECK(Loads("{v.Add(5);}v.Add(6);", "v", SINGLE, "size5 4=5 ", "", true) && Loads("{v[2]5;}v[1]6;", "v", SINGLE, "2=5 ", "", true));      // one value and no more
    CHECK(Loads("{v.resize(2);}{v.clear();}{v.Add(5);}v.Add(6);", "v", SINGLE, "size2 size0 size1 0=5 ", "", true) && Loads("v.x;", "v", SINGLE, "", "Unknown command x"));
    CHECK(Loads("v.Add(5);", "v", FINISHED, "", "", true));
'''.replace('OPEN',OPEN).replace('BRK',BRK).replace('SEMI',SEMI))
t('009bba40','TransferObjectLoadText(const char*, CPersistContext_TransferableComponentGenericType&)','@Run@16','Behind every place of the name the object reads itself; then a semicolon has to come, and the text from the name to it is blanked out.\nWith SingleTransfer the first place is the last.',S_ALL,SUP,'''
struct Object {
    virtual void TransferOut(Context&, String&) { Unexpected(); }
    virtual void TransferIn(Context& context, Parser& parser) { if (&context != &g_context || &parser == &g_parser) { g_bad = 1; return; } Log("%ld ", Number(&parser)); }
};
static Object g_object;
'''+RUN%('Object','','    Run(&g_context, 0, name, &g_object);\n'),'''    CHECK(Loads("{Foo 12;}\\nBar 3;\\n{Foo 45\\n;}Foo 7 x", "Foo", 0, "12 45 7 ", "Unable to find terminating semicolon."));
    CHECK(Loads("Foo 1 x {Foo 2;}", "Foo", 0, "1 2 ", "Unable to find terminating semicolon."));          // the search goes on after a fault
    CHECK(Loads("{Foo 12;}\\nBar 3;Foo 4;", "Foo", SINGLE, "12 ", "", true) && Loads("Foo 1 x Foo 2;", "Foo", SINGLE, "1 ", "Unable to find terminating semicolon.", true));
    CHECK(Loads("aFoo 1; Foo2; {Foo 3;}", "Foo", 0, "3 ", "") && Loads("Bar 3;", "Foo", SINGLE, "", ""));
    CHECK(Loads("{Foo 12;}", "Foo", NO_CLEAN, "12 ", "") && Loads("Foo 12;", "Foo", FINISHED, "", "", true));
''')
t('009bbcc0','TransferSubComponentLoadText(const char*, CPersistContext_TransferableSubComponentGenericType&)','@Run@16','The text behind `name.` up to its semicolon is loaded through a parser and a context of its own, with defaults as long as none are applied, and\nblanked out. A name without a point ends the search. Without the name a component without defaults is loaded from an empty text.',S_ALL+S_UNK,SUP+NEST,'''
struct Component {
    bool Applied;
    virtual void Transfer(Context& context) { Nested(&context, 0); }
    virtual bool AreDefaultValsApplied() { return Applied; }
    virtual void SetDefaultValsApplied(bool applied) { Applied = applied; Log(applied ? "applied " : "off "); }
};
static Component g_component;
'''+RUN%('Component',', APPLIED = 8','    g_component.Applied = (how & APPLIED) != 0; Run(&g_context, 0, name, &g_component);\n'),'''    CHECK(Loads("{A.x=\\n1;}\\nB.y=2;\\n{A.z=3;}", "A", 0, "<x=\\n1;>0,7 defaults applied check <z=3;>0,21 applied check ", ""));
    CHECK(Loads("{A.x=1;}", "A", APPLIED, "<x=1;>0,6 applied check ", "") && Loads("{A . x;}", "A", NO_CLEAN, "< x;>0,6 defaults applied check ", ""));
    CHECK(Loads("B.y=2;", "A", 0, "empty defaults applied ", "") && Loads("B.y=2;", "A", APPLIED, "", ""));
    CHECK(Loads("A=1; A.q=2;", "A", 0, "", "") && Loads("{A.q=2;}A=1;A.r;", "A", 0, "<q=2;>0,6 defaults applied check ", ""));
    CHECK(Loads("A.x=1", "A", 0, "<x=1>0,5 defaults applied check ", "Unable to find terminating semicolon."));      // loaded, and it stays in the text
    CHECK(Loads("{A.x;}{A.y;}", "A", SINGLE, "<x;>0,4 defaults applied check <y;>0,8 applied check ", ""));
    CHECK(Loads("A.x;", "A", FINISHED, "empty defaults applied ", "", true) && Loads("A.x;", "A", FINISHED | APPLIED, "", "", true));
''')
t('009bc120','TransferVectorOfSubComponentsLoadText(const char*, CPersistContext_TransferableVectorOfSubComponentsGenericType&)','@Run@16','`name.resize(n);` sets the size; the text behind `name[i].` up to its semicolon is loaded through a parser and a context of its own, with defaults\nas long as element i has none, and blanked out. Every fault has its message.',S_ALL+S_UNK,SUP+NEST,'''
struct Components {
    long Numbers; bool Applied[20];
    virtual long Size() { return Numbers; }
    virtual void Resize(long n) { if (n < 0 || n > 20) { g_bad = 1; return; } while (Numbers < n) Applied[Numbers++] = false; Numbers = n; Log("size%ld ", n); }
    virtual bool AreDefaultValsApplied(long i) { if (i < 0 || i >= Numbers) { g_bad = 1; return false; } return Applied[i]; }
    virtual void SetDefaultValsApplied(long i, bool applied) { if (i < 0 || i >= Numbers) { g_bad = 1; return; } Applied[i] = applied; Log(applied ? "applied%ld " : "off%ld ", i); }
    virtual void Transfer(Context& context, long i) { Nested(&context, i); }
};
static Components g_components;
'''+RUN%('Components','','    g_components.Numbers = 0; Run(&g_context, 0, name, &g_components);\n'),'''    CHECK(Loads("{v.resize(3);}\\n{v[2].a=1;}{v[2].b;}{v[0] . c;}", "v", 0, "size3 <a=1;>2,22 defaults check applied2 <b;>2,29 check applied2 < c;>0,38 defaults check applied0 ", ""));
    CHECK(Loads("{v[0].a;}w[1].x;{v[1].b;}v[3].c;", "v", 0, "size1 <a;>0,7 defaults check applied0 size2 <b;>1,21 defaults check applied1 ", "Out of bounds vector access"));
    CHECK(Loads("{v.resize(1);}{v[0].a;}v[1].b;", "v", SINGLE, "size1 <a;>0,19 defaults check applied0 ", "", true));
    CHECK(Loads("v.resize(2);v[0].a;", "v", FINISHED, "", "", true) && Loads("{v.resize(2);}{v[0].a;}", "v", NO_CLEAN, "size2 <a;>0,19 defaults check applied0 ", ""));
    CHECK(Loads("v.unknown;", "v", 0, "", "Unknown command unknown") && Loads("v.clear();{v.resize(1);}", "v", 0, "size1 ", "Unknown command clear"));
    CHECK(Loads("v.resize 2);", "v", 0, "", OPEN) && Loads("v.resize(2)!", "v", 0, "size2 ", SEMI) && Loads("v.resize(2]", "v", 0, "", "") && Loads("v = 1;", "v", 0, "", ""));
    CHECK(Loads("v[4].a;", "v", 0, "", "Out of bounds vector access") && Loads("v[0)!a;", "v", 0, "size1 ", BRK) && Loads("v[0]a;", "v", 0, "size1 ", BRK));
    CHECK(Loads("{v[0].a}", "v", 0, "size1 <a>0,6 defaults check applied0 ", ""));                       // without a semicolon the text goes to its end
'''.replace('OPEN',OPEN).replace('BRK',BRK).replace('SEMI',SEMI))
for a,x in T.items(): open(K+'b/%s.cpp'%a,'w').write(x)
print(len(T))
