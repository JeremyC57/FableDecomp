// Behaviour test for 0x009BC120, CPersistContext::TransferVectorOfSubComponentsLoadText(const char*, CPersistContext_TransferableVectorOfSubComponentsGenericType&). It links the row's object.
// `name.resize(n);` sets the size; the text behind `name[i].` up to its semicolon is loaded through a parser and a context of its own, with defaults
// as long as element i has none, and blanked out. Every fault has its message.
// String, parser and context as fable_string.h, engine/CStringParser.h and engine/CPersistContext.h lay them out.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@Run@16=?TransferVectorOfSubComponentsLoadText@CPersistContext@@IAEXPBDAAVCPersistContext_TransferableVectorOfSubComponentsGenericType@@@Z")
#pragma comment(linker, "/alternatename:?NullChar@CCharString@@1DB=_NullLetter")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@StringConstructor@16")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@XZ=@StringDefault@4")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@StringDestructor@4")
#pragma comment(linker, "/alternatename:??4CCharString@@QAEABV0@ABV0@@Z=@StringAssign@12")
#pragma comment(linker, "/alternatename:??H@YI?AVCCharString@@PBDABV0@@Z=@StringJoin@12")
#pragma comment(linker, "/alternatename:??0CBaseClass@@QAE@XZ=@BaseConstructor@4")
#pragma comment(linker, "/alternatename:??1CBaseClass@@UAE@XZ=@BaseDestructor@4")
#pragma comment(linker, "/alternatename:?Init@CStringParser@@QAEXPBDP6IXABVCCharString@@@Z1J@Z=@ParserInit@24")
#pragma comment(linker, "/alternatename:??0CStringParser@@QAE@PBDP6IXABVCCharString@@@Z1J@Z=@ParserFromLetters@24")
#pragma comment(linker, "/alternatename:??0CStringParser@@QAE@ABV0@@Z=@ParserCopy@12")
#pragma comment(linker, "/alternatename:?SkipPastWholeString@CStringParser@@QAE_NABVCCharString@@@Z=@SkipPastWholeString@12")
#pragma comment(linker, "/alternatename:?SkipPastString@CStringParser@@QAE_NABVCCharString@@@Z=@SkipPastString@12")
#pragma comment(linker, "/alternatename:?SetStringPos@CStringParser@@QAEXK@Z=@SetStringPos@12")
#pragma comment(linker, "/alternatename:?ReadAsSymbol@CStringParser@@QAE?AVCCharString@@XZ=@ReadAsSymbol@12")
#pragma comment(linker, "/alternatename:?ReadAsString@CStringParser@@QAE?AVCCharString@@XZ=@ReadAsString@12")
#pragma comment(linker, "/alternatename:?ReadAsStringUntilPastString@CStringParser@@QAE?AVCCharString@@ABV2@@Z=@ReadAsStringUntilPastString@16")
#pragma comment(linker, "/alternatename:?TransferIn@CPersistTraitsSLONG@@SIXAAVCPersistContext@@AAVCStringParser@@AAJ@Z=@ReadLong@12")
#pragma comment(linker, "/alternatename:?PersistError@CPersistContext@@QBEXABVCStringParser@@ABVCCharString@@@Z=@PersistError@16")
#pragma comment(linker, "/alternatename:?CheckUnknownSymbols@CPersistContext@@QAEXXZ=@CheckUnknownSymbols@4")
#pragma comment(linker, "/alternatename:??_GCStringParser@@UAEPAXI@Z=_Unexpected")

extern "C" void Unexpected() { std::printf("FAIL unexpected call\n"); std::exit(2); }
void operator delete(void*) { Unexpected(); }
struct Data { char* Letters; unsigned long Length, Room; long NoRefs; };
struct String { Data* PStringData; };
typedef void (__fastcall* Callback)(const String&);
struct Parser { void* Vptr; const char* Text; unsigned long BaseLineOffset; String Filename, TempCharString; void** Comments; Callback ErrorCallback; bool InQuotes; char Pad[3]; unsigned long StringPos, Line; };
struct Context { const void* Definitions; const void* Symbols; Parser* PParser; Callback ErrorCallback; String* PStringToClean; bool UseDefaults, UseCRCCheck, SingleTransfer, Finished; int Mode; bool Binary; char Pad[3]; void* Rest[3]; };
static void __fastcall OnContextError(const String&) { Unexpected(); }
static void __fastcall OnParserError(const String&) { Unexpected(); }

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
static void White(Parser* p) { while (*Here(p) == ' ' || *Here(p) == '\n') ++p->StringPos; }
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
static const Context* g_nested;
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

struct Components {
    long Numbers; bool Applied[20];
    virtual long Size() { return Numbers; }
    virtual void Resize(long n) { if (n < 0 || n > 20) { g_bad = 1; return; } while (Numbers < n) Applied[Numbers++] = false; Numbers = n; Log("size%ld ", n); }
    virtual bool AreDefaultValsApplied(long i) { if (i < 0 || i >= Numbers) { g_bad = 1; return false; } return Applied[i]; }
    virtual void SetDefaultValsApplied(long i, bool applied) { if (i < 0 || i >= Numbers) { g_bad = 1; return; } Applied[i] = applied; Log(applied ? "applied%ld " : "off%ld ", i); }
    virtual void Transfer(Context& context, long i) { Nested(&context, i); }
};
static Components g_components;

extern "C" void __fastcall Run(Context*, int, const char* name, Components*);
enum { FINISHED = 1, SINGLE = 2, NO_CLEAN = 4 };
// text: the parts in braces are the ones that have to be blank afterwards, with the line ends left. Everything that the function made is given back, the
// parser of the context stands where it stood, and nothing in the context changes but Finished.
static bool Loads(const char* marked, const char* name, int how, const char* log, const char* said, bool finished = false)
{
    char text[256], after[256]; int n = 0; bool blank = false;
    for (const char* c = marked; *c; ++c) { if (*c == '{' || *c == '}') { blank = *c == '{'; continue; } text[n] = *c; after[n++] = blank && *c != '\n' && !(how & NO_CLEAN) ? ' ' : *c; }
    text[n] = after[n] = 0; g_bad = g_parsers = g_strings = 0; std::memset(g_live, 0, sizeof g_live); g_log[0] = g_said[0] = 0;
    String file; Make(&file, "file.txt", -1); Make(&g_clean, text, -1); NewParser(&g_parser); ParserInit(&g_parser, 0, text, OnParserError, &file, 3);
    std::memset(&g_context, 0xCD, sizeof g_context); g_context.Definitions = &g_log; g_context.Symbols = &g_said; g_context.PParser = &g_parser; g_context.ErrorCallback = OnContextError;
    g_context.PStringToClean = how & NO_CLEAN ? 0 : &g_clean; g_context.UseDefaults = false; g_context.UseCRCCheck = false; g_context.SingleTransfer = (how & SINGLE) != 0; g_context.Finished = (how & FINISHED) != 0; g_context.Mode = 0;
    Context context = g_context; Parser parser = g_parser; int strings = g_strings;
    g_components.Numbers = 0; Run(&g_context, 0, name, &g_components);
    context.Finished = finished;
    bool good = !g_bad && g_parsers == 1 && g_strings == strings && !std::memcmp(&context, &g_context, sizeof context) && !std::memcmp(&parser, &g_parser, sizeof parser) && !std::strcmp(Letters(g_clean), after);
    if (!good || std::strcmp(g_log, log) || std::strcmp(g_said, said)) { std::printf("%s: %d <%s> <%s> <%s>\n", marked, good, Letters(g_clean), g_log, g_said); return false; }
    return true;
}
#define CHECK(x) if (!(x)) { std::printf("009bc120_TEST FAIL line %d\n", __LINE__); return 1; }

int main()
{
    CHECK(Loads("{v.resize(3);}\n{v[2].a=1;}{v[2].b;}{v[0] . c;}", "v", 0, "size3 <a=1;>2,22 defaults check applied2 <b;>2,29 check applied2 < c;>0,38 defaults check applied0 ", ""));
    CHECK(Loads("{v[0].a;}w[1].x;{v[1].b;}v[3].c;", "v", 0, "size1 <a;>0,7 defaults check applied0 size2 <b;>1,21 defaults check applied1 ", "Out of bounds vector access"));
    CHECK(Loads("{v.resize(1);}{v[0].a;}v[1].b;", "v", SINGLE, "size1 <a;>0,19 defaults check applied0 ", "", true));
    CHECK(Loads("v.resize(2);v[0].a;", "v", FINISHED, "", "", true) && Loads("{v.resize(2);}{v[0].a;}", "v", NO_CLEAN, "size2 <a;>0,19 defaults check applied0 ", ""));
    CHECK(Loads("v.unknown;", "v", 0, "", "Unknown command unknown") && Loads("v.clear();{v.resize(1);}", "v", 0, "size1 ", "Unknown command clear"));
    CHECK(Loads("v.resize 2);", "v", 0, "", "Unable to find opening bracket.") && Loads("v.resize(2)!", "v", 0, "size2 ", "Unable to find terminating semicolon.") && Loads("v.resize(2]", "v", 0, "", "") && Loads("v = 1;", "v", 0, "", ""));
    CHECK(Loads("v[4].a;", "v", 0, "", "Out of bounds vector access") && Loads("v[0)!a;", "v", 0, "size1 ", "Unable to find terminating bracket.") && Loads("v[0]a;", "v", 0, "size1 ", "Unable to find terminating bracket."));
    CHECK(Loads("{v[0].a}", "v", 0, "size1 <a>0,6 defaults check applied0 ", ""));                       // without a semicolon the text goes to its end
    std::printf("009bc120_TEST PASS\n");
    return 0;
}
