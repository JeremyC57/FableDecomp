// Behaviour test for 0x00AE8D50, NParticleEngine::CParticleEmitterDatabase::Load(file, info). It links the row's object.
// The old emitters go, the file is read as one text, every part between BEGIN_EMITTER and END_EMITTER becomes an emitter that reads itself from that part, and
// the header's name, if the text has one, is stored as a path next to the .par file. Every string, node and parser is given back.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@Load@16=?Load@CParticleEmitterDatabase@NParticleEngine@@IAEXAAVCAFile@@ABVCEmitterDatabaseSerialiseInfo@2@@Z")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@XZ=@StringDefault@4")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@StringChars@16")
#pragma comment(linker, "/alternatename:??4CCharString@@QAEABV0@ABV0@@Z=@AssignString@12")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@StringDestructor@4")
#pragma comment(linker, "/alternatename:?NullChar@CCharString@@1DB=_g_nullChar")
#pragma comment(linker, "/alternatename:?LoadFromFile@CCharString@@QAEXAAVCAFile@@PAVCASuspendableProcess@@J@Z=@LoadFromFile@20")
#pragma comment(linker, "/alternatename:??0CBaseClass@@QAE@XZ=@BaseConstructor@4")
#pragma comment(linker, "/alternatename:??1CBaseClass@@UAE@XZ=@BaseDestructor@4")
#pragma comment(linker, "/alternatename:?Init@CStringParser@@QAEXPBDP6IXABVCCharString@@@Z1J@Z=@Init@24")
#pragma comment(linker, "/alternatename:?SkipPastString@CStringParser@@QAE_NABVCCharString@@@Z=@SkipPastString@12")
#pragma comment(linker, "/alternatename:?SkipPastWholeString@CStringParser@@QAE_NABVCCharString@@@Z=@SkipPastWholeString@12")
#pragma comment(linker, "/alternatename:?SkipWhitespace@CStringParser@@QAEJXZ=@SkipWhitespace@4")
#pragma comment(linker, "/alternatename:?SkipPastNextItemIfIs@CStringParser@@QAE_NABVCCharString@@@Z=@SkipPastNextItemIfIs@12")
#pragma comment(linker, "/alternatename:?SetStringPos@CStringParser@@QAEXK@Z=@SetStringPos@12")
#pragma comment(linker, "/alternatename:?ReadAsStringUntilString@CStringParser@@QAE?AVCCharString@@ABV2@@Z=@ReadUntil@16")
#pragma comment(linker, "/alternatename:?GetAbsoluteFilePath@CAFile@@SI?AVCCharString@@ABV2@0@Z=@AbsolutePath@12")
#pragma comment(linker, "/alternatename:??0CPersistContext@@QAE@AAVCStringParser@@P6IXABVCCharString@@@Z_NPBVCDefinitionManager@@PBVCSymbolMap@@PAV2@@Z=@ContextConstructor@32")
#pragma comment(linker, "/alternatename:?CreateEmitterTemplate@CParticleEmitterDatabase@NParticleEngine@@QAEPAVCParticleEmitter@2@AAJ@Z=@CreateEmitter@12")
#pragma comment(linker, "/alternatename:?DatabaseSerialise@CParticleEmitter@NParticleEngine@@QAEXAAVCPersistContext@@ABVCEmitterDatabaseSerialiseInfo@2@@Z=@SerialiseEmitter@16")
#pragma comment(linker, "/alternatename:??_GCStringParser@@UAEPAXI@Z=_Unexpected")

extern "C" void Unexpected() { std::printf("FAIL unexpected call\n"); std::exit(2); }
struct Data { const char* Chars; unsigned long Length; };                        // the start of the string's shared block
struct Parser { void* Table; const char* String; long Line; Data* Filename; Data* Temp; void* Comments; void* Callback; long InQuotes, Position, LineNow; };
struct Info { long Count; void (__fastcall* Delete)(void*); void* Object; };
struct Pair { long Handle; void* Emitter; Info* Shared; };
struct Database { char Symbols[0x28]; Pair *First, *Last, *End; long Compare; void* Bank[2]; long CurrentHandle; Data *ParFilename, *HeaderFilename; };
struct Context { Parser* From; long Rest[10]; };
extern "C" void __fastcall Load(Database* database, int, int* file, int* info);

static int g_strings, g_bases, g_bad, g_deleted, g_emitters;
static int g_file, g_info;
static const char* g_text;
static Database* g_database;
static char g_loaded[4][80];
static void* g_nodes[64];                                                        // every parser's list node
static int g_freed[64], g_parsers;
extern "C" const char g_nullChar = 0;

static Data* Make(const char* chars, unsigned long length)
{
    Data* d = new Data; char* copy = new char[length + 1];
    std::memcpy(copy, chars, length); copy[length] = 0; d->Chars = copy; d->Length = length; return d;               // the test keeps them all
}
extern "C" Data** __fastcall StringDefault(Data** s) { ++g_strings; *s = 0; return s; }
extern "C" Data** __fastcall StringChars(Data** s, int, const char* chars, long length) { if (length != -1) g_bad = 1; ++g_strings; *s = *chars ? Make(chars, (unsigned long)std::strlen(chars)) : 0; return s; }
extern "C" Data** __fastcall AssignString(Data** s, int, Data** from) { *s = *from; return s; }
extern "C" void __fastcall StringDestructor(Data** s) { --g_strings; *s = (Data*)0xDDDDDDDD; }
extern "C" void __fastcall LoadFromFile(Data** s, int, int* file, void* process, long length) { if (file != &g_file || process || length != -1) g_bad = 1; *s = *g_text ? Make(g_text, (unsigned long)std::strlen(g_text)) : 0; }
extern "C" void* __fastcall BaseConstructor(void* p) { ++g_bases; return p; }
extern "C" void __fastcall BaseDestructor(void*) { --g_bases; }
extern "C" void __cdecl free(void* p) { for (int i = 0; i < 64; ++i) if (p && g_nodes[i] == p) { ++g_freed[i]; return; } }   // counts the lists' nodes; nothing is given back
extern "C" void __fastcall Init(Parser* p, int, const char* chars, void* callback, Data** filename, long line)
{
    if (callback || *filename || line != 0 || (p->Temp ? chars != p->Temp->Chars : chars != &g_nullChar)) g_bad = 1;
    g_nodes[g_parsers++] = p->Comments; p->String = chars; p->Position = 0;
}
static bool Find(Parser* p, Data* token, bool past)
{
    const char* at = std::strstr(p->String + p->Position, token->Chars);
    if (!at) return false;
    p->Position = (long)(at - p->String) + (past ? token->Length : 0); return true;
}
extern "C" bool __fastcall SkipPastString(Parser* p, int, Data** token) { return Find(p, *token, true); }
extern "C" bool __fastcall SkipPastWholeString(Parser* p, int, Data** token) { if (p->Position != 0) g_bad = 1; return Find(p, *token, true); }
extern "C" long __fastcall SkipWhitespace(Parser* p) { while (p->String[p->Position] == ' ') ++p->Position; return 0; }
extern "C" bool __fastcall SkipPastNextItemIfIs(Parser* p, int, Data** token) { if (std::strncmp(p->String + p->Position, (*token)->Chars, (*token)->Length)) return false; p->Position += (*token)->Length; return true; }
extern "C" void __fastcall SetStringPos(Parser* p, int, unsigned long position) { p->Position = position; }
extern "C" Data** __fastcall ReadUntil(Parser* p, int, Data** result, Data** token)
{
    long start = p->Position; if (!Find(p, *token, false)) g_bad = 1;
    ++g_strings; *result = p->Position == start ? 0 : Make(p->String + start, p->Position - start); return result;
}
extern "C" Data** __fastcall AbsolutePath(Data** result, Data** from, Data** to)
{
    char path[80]; if (from != &g_database->ParFilename || to != &g_database->HeaderFilename) g_bad = 1;
    std::sprintf(path, "%s|%s", (*from)->Chars, *to ? (*to)->Chars : ""); ++g_strings; *result = Make(path, (unsigned long)std::strlen(path)); return result;
}
extern "C" Context* __fastcall ContextConstructor(Context* c, int, Parser* p, void* callback, bool defaults, void* definitions, void* symbols, void* text)
{ if (callback || !defaults || definitions || symbols || text) g_bad = 1; c->From = p; return c; }
extern "C" int* __fastcall CreateEmitter(Database* d, int, long* handle) { if (d != g_database || d->First != d->Last) g_bad = 1; *handle = d->CurrentHandle++; return &g_emitters + 0 * ++g_emitters; }
extern "C" void __fastcall SerialiseEmitter(int* emitter, int, Context* c, int* info) { if (emitter != &g_emitters || info != &g_info || g_emitters > 4) { g_bad = 1; return; } std::strcpy(g_loaded[g_emitters - 1], c->From->String); }
static void __fastcall DeleteEmitter(void* object) { if (object != &g_deleted) g_bad = 1; ++g_deleted; }
static Info* g_dead[4];
void operator delete(void* p) { for (int i = 0; i < 4; ++i) if (g_dead[i] == p) { g_dead[i] = 0; return; } g_bad = 1; }

static bool Run(const char* text, int emitters, const char* const* parts, const char* header, int old)
{
    Database box[3]; Database& d = box[1]; Pair pairs[4]; Info infos[4];
    std::memset(box, 0xAB, sizeof box);
    for (int i = 0; i < 4; ++i) {
        Info info = { i == 1 ? 2 : 1, &DeleteEmitter, &g_deleted }; Pair pair = { i, &g_deleted, i == 3 ? 0 : &infos[i] };
        infos[i] = info; pairs[i] = pair; g_dead[i] = i < old && i != 1 && i != 3 ? &infos[i] : 0;
    }
    Data* par = Make("effects/a.par", 13); Data* before = Make("before.h", 8);
    d.First = pairs; d.Last = pairs + old; d.End = pairs + 4; d.CurrentHandle = 99; d.ParFilename = par; d.HeaderFilename = before;
    g_database = &d; g_text = text; g_strings = g_bases = g_parsers = g_deleted = g_emitters = 0; std::memset(g_freed, 0, sizeof g_freed);
    Load(&d, 0, &g_file, &g_info);
    if (g_bad || g_strings || g_bases || g_parsers != emitters + 1) return false;
    for (int i = 0; i < g_parsers; ++i) if (g_freed[i] != 1) return false;                                           // each node goes exactly once
    if (d.First != pairs || d.Last != pairs || d.End != pairs + 4 || d.CurrentHandle != emitters + 1 || g_emitters != emitters || d.ParFilename != par) return false;
    for (int i = 0; i < emitters; ++i) if (std::strcmp(g_loaded[i], parts[i])) return false;
    if (header ? std::strcmp(d.HeaderFilename->Chars, header) : d.HeaderFilename != before) return false;
    if (g_deleted != (old > 0) + (old > 2) || infos[1].Count != (old > 1 ? 1 : 2)) return false;
    for (int i = 0; i < 4; ++i) if (g_dead[i]) return false;                                                         // each shared block goes once
    for (unsigned i = 0; i < sizeof d; ++i) if (((unsigned char*)&box[0])[i] != 0xAB || ((unsigned char*)&box[2])[i] != 0xAB) return false;
    for (int i = 0; i < 0x28; ++i) if (d.Symbols[i] != (char)0xAB) return false;
    return true;
}

int main()
{
    static const char* const two[] = { " name=a; ", "" }; static const char* const one[] = { "x" };
    bool ok = Run("", 0, 0, 0, 0) && Run("nothing here", 0, 0, 0, 1) && Run("BEGIN_EMITTERxEND_EMITTER", 1, one, 0, 2)
        && Run("BEGIN_EMITTER name=a; END_EMITTER BEGIN_EMITTEREND_EMITTER HeaderFilename  \"b.h\" tail", 2, two, "effects/a.par|b.h", 4)
        && Run("HeaderFilename c.h\" BEGIN_EMITTERxEND_EMITTER", 1, one, "effects/a.par|c.h", 3) && Run("HeaderFilename \"\"", 0, 0, "effects/a.par|", 0);
    std::printf(ok ? "00ae8d50_TEST PASS\n" : "00ae8d50_TEST FAIL\n");
    return ok ? 0 : 1;
}
