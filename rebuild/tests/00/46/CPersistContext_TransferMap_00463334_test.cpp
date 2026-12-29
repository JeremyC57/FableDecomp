// Behaviour test for 0x00463334 CPersistContext::TransferMultiMap<long, CCharString>, linked with the row's own object: saving as text (mode 1), the two binary ways
// (mode 2 in, mode 3 out), clearing (mode 4) and loading as text (every other mode) with each of its three errors. The calls are written down in their order.
#pragma comment(linker, "/alternatename:@Row@20=??$TransferMultiMap@JVCCharString@@@CPersistContext@@QAEXPBDAAV?$multimap@VCCharString@@JU?$less@VCCharString@@@std@@V?$allocator@U?$pair@$$CBVCCharString@@J@std@@@3@@std@@ABJ@Z")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@XZ=@StringNew@8")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@StringText@16")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@ABV0@@Z=@StringCopy@12")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@StringEnd@8")
#pragma comment(linker, "/alternatename:??YCCharString@@QAEABV0@PBD@Z=@Append@12")
#pragma comment(linker, "/alternatename:?insert_equal@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@J@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@J@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@J@std@@@3@@std@@QAE?AU?$_Rb_tree_iterator@U?$pair@$$CBVCCharString@@J@std@@U?$_Nonconst_traits@U?$pair@$$CBVCCharString@@J@std@@@2@@2@ABU?$pair@$$CBVCCharString@@J@2@@Z=@InsertEqual@16")
#pragma comment(linker, "/alternatename:?clear@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@J@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@J@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@J@std@@@3@@std@@QAEXXZ=@Clear@8")
#pragma comment(linker, "/alternatename:?_M_find@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@J@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@J@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@J@std@@@3@@std@@ABEPAU?$_Rb_tree_node@U?$pair@$$CBVCCharString@@J@std@@@2@ABVCCharString@@@Z=@MFind@12")
#pragma comment(linker, "/alternatename:?TransferOut@CPersistTraitsSLONG@@SIXAAVCPersistContext@@AAVCCharString@@ABJ@Z=@LongOut@12")
#pragma comment(linker, "/alternatename:?TransferIn@CPersistTraitsSLONG@@SIXAAVCPersistContext@@AAVCStringParser@@AAJ@Z=@LongIn@12")
#pragma comment(linker, "/alternatename:?TransferOut@?$CPersistTraits@VCCharString@@@@QAEXAAVCPersistContext@@AAVCCharString@@ABV3@@Z=@KeyOut@20")
#pragma comment(linker, "/alternatename:?TransferIn@?$CPersistTraits@VCCharString@@@@QAEXAAVCPersistContext@@AAVCStringParser@@AAVCCharString@@@Z=@KeyIn@20")
#pragma comment(linker, "/alternatename:?GFSerialiseMultiMapBinaryIn@@YIXAAVCMemoryDataInputStream@@AAV?$multimap@VCCharString@@JU?$less@VCCharString@@@std@@V?$allocator@U?$pair@$$CBVCCharString@@J@std@@@3@@std@@@Z=@BinaryIn@8")
#pragma comment(linker, "/alternatename:?GFSerialiseMultiMapBinaryOut@@YIXAAVCDataOutputStream@@ABV?$multimap@VCCharString@@JU?$less@VCCharString@@@std@@V?$allocator@U?$pair@$$CBVCCharString@@J@std@@@3@@std@@@Z=@BinaryOut@8")
#pragma comment(linker, "/alternatename:??0CStringParser@@QAE@ABV0@@Z=@ParserCopy@12")
#pragma comment(linker, "/alternatename:??1CStringParser@@UAE@XZ=@ParserEnd@8")
#pragma comment(linker, "/alternatename:?SkipPastWholeString@CStringParser@@QAE_NABVCCharString@@@Z=@Skip@12")
#pragma comment(linker, "/alternatename:?ReadAsSymbol@CStringParser@@QAE?AVCCharString@@XZ=@ReadAsSymbol@12")
#pragma comment(linker, "/alternatename:?PersistError@CPersistContext@@QBEXABVCStringParser@@ABVCCharString@@@Z=@PersistError@16")
#pragma comment(linker, "/alternatename:?CleanOutLine@CPersistContext@@IAEXJJ@Z=@CleanOutLine@16")
#pragma comment(linker, "/alternatename:?SetAsFoundItem@CPersistContext@@QAEXXZ=@Found@8")
#pragma comment(linker, "/alternatename:?CheckCRC@CPersistContext@@IAEXPBD@Z=@CheckCRC@12")
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
struct SNode; 
#pragma pack(push, 1)
struct SText { const char* Chars; unsigned long Length; unsigned long Room; unsigned char Fast; long Refs; };   // CCharStringData, 17 bytes
#pragma pack(pop)
struct SPair { SText* Key; long Value; };                                   // pair<const CCharString, long>
struct SNode { bool Black; SNode* Parent; SNode* Left; SNode* Right; SPair Item; };   // colour +0, parent +4, left +8, right +0x0c, value +0x10
struct STree { SNode* Header; unsigned long Count; long Less; };
static int g_line = 0;
#define NEED(x) if (!(x)) { if (!g_line) g_line = __LINE__; }
extern "C" void __cdecl Unexpected() { printf("FAIL a call that is not expected\n"); exit(1); }
static void Text(SText& t, const char* chars) { t.Chars = chars; t.Length = (unsigned long)strlen(chars); t.Refs = 1; }
static void Put(SNode& n, bool black, SNode* parent, SNode* left, SNode* right) { n.Black = black; n.Parent = parent; n.Left = left; n.Right = right; }
static int Done(const char* pass) { if (g_line) { printf("FAIL line %d\n", g_line); return 1; } printf("%s\n", pass); return 0; }
static char g_log[4000]; static int g_live = 0;                             // the order of the calls, and the strings that are alive
static void Log(const char* what) { if (strlen(g_log) + strlen(what) < sizeof(g_log) - 2) strcat(g_log, what); }
static SText g_pool[400]; static int g_used = 0;
static SText* Make(const char* chars) { SText* t = &g_pool[g_used < 399 ? g_used++ : 399]; Text(*t, chars); return t; }
extern "C" SText** __fastcall StringNew(SText** self, int) { ++g_live; *self = 0; return self; }                                  // 0x0099E4B0
extern "C" SText** __fastcall StringText(SText** self, int, const char* chars, long length) { NEED(length == -1); ++g_live; *self = Make(chars); return self; }   // 0x0099EBF0
extern "C" SText** __fastcall StringCopy(SText** self, int, SText* const* other) { ++g_live; *self = *other; return self; }       // 0x0099EC30
extern "C" SText** __fastcall StringAssign(SText** self, int, SText* const* other) { *self = *other; return self; }               // 0x0099EFB0
extern "C" void __fastcall StringEnd(SText** self, int) { --g_live; *self = 0; }                                                 // 0x0099EAE0
static const char* Chars(SText* t) { return t ? t->Chars : "(none)"; }
static void Expect(const char* log, int line) { if (strcmp(g_log, log) != 0 && !g_line) { printf("log %s\nnot %s\n", g_log, log); g_line = line; } if (g_live != 0 && !g_line) { printf("live %d\n", g_live); g_line = line; } g_log[0] = 0; g_live = 0; }
struct SParser { void* Slots; char* String; unsigned long BaseLineOffset; SText* Filename; SText* Temp; void* Comments; void* ErrorCallback; bool InQuotes; long StringPos; long Line; };   // 0x28 bytes
struct SContext {                                                           // CPersistContext, 0x2c bytes
    void* PDefinitionManager; void* PSymbolMap; SParser* Parser; void* ErrorCallback; SText** StringToClean; bool UseDefaults, UseCRCCheck, SingleTransfer, Finished;
    long Mode; bool Binary; SText** StringToSaveTo; void* LoadStream; void* SaveStream;
};
static SContext g_context; static STree g_tree; static SParser g_parser; static SText* g_save; static char g_loadStream, g_saveStream; static char g_buf[300];
static const char* const* g_symbols; static int g_items, g_finishAfter; static SText* g_key; static SParser* g_local;
extern "C" SText** __fastcall Append(SText** self, int, const char* chars) { NEED(self == &g_save); Log(chars); return self; }
extern "C" void __fastcall CheckCRC(SContext* c, int, const char* name) { NEED(c == &g_context); Log("CRC "); Log(name); Log(";"); }
extern "C" void __fastcall KeyOut(SText** traits, int, SContext* c, SText** out, SText* const* value) { NEED(c == &g_context && out == &g_save && *traits == 0); Log("key "); Log(Chars(*value)); }
extern "C" void __fastcall LongOut(SContext* c, SText** out, const long* value) { NEED(c == &g_context && out == &g_save); sprintf(g_buf, "long %ld", *value); Log(g_buf); }
extern "C" void __fastcall BinaryIn(void* stream, STree* tree) { NEED(stream == &g_loadStream && tree == &g_tree); Log("in"); }
extern "C" void __fastcall BinaryOut(void* stream, STree* tree) { NEED(stream == &g_saveStream && tree == &g_tree); Log("out"); }
extern "C" void __fastcall Clear(STree* tree, int) { NEED(tree == &g_tree); Log("clear"); }
extern "C" SParser* __fastcall ParserCopy(SParser* self, int, const SParser* other) { NEED(other == &g_parser); g_local = self; *self = *other; Log("parser "); return self; }
extern "C" void __fastcall ParserEnd(SParser* self, int) { NEED(self == g_local); Log("end"); }
extern "C" bool __fastcall Skip(SParser* self, int, SText* const* name)
{
    NEED(self == g_local && strcmp(Chars(*name), "Sounds") == 0);
    if (g_items-- <= 0) { Log("none "); return false; }
    self->StringPos += 100; Log("item "); return true;
}
extern "C" SText** __fastcall ReadAsSymbol(SParser* self, int, SText** result) { NEED(self == g_local && *g_symbols); self->StringPos += 1; ++g_live; *result = Make(*g_symbols++); return result; }
extern "C" void __fastcall KeyIn(SText** traits, int, SContext* c, SParser* parser, SText** key) { NEED(c == &g_context && parser == g_local && *key == 0); g_key = *key = Make("Door"); Log("key "); }
extern "C" void __fastcall LongIn(SContext* c, SParser* parser, long* value) { NEED(c == &g_context && parser == g_local); *value = 42; parser->StringPos += 5; Log("long "); }
extern "C" SNode* __fastcall MFind(const STree* tree, int, SText* const* key) { NEED(tree == &g_tree && *key == g_key); return g_tree.Header; }
extern "C" SNode** __fastcall InsertEqual(STree* tree, int, SNode** result, const SPair* v) { NEED(tree == &g_tree); sprintf(g_buf, "insert %s %ld ", Chars(v->Key), v->Value); Log(g_buf); *result = 0; return result; }
extern "C" void __fastcall Found(SContext* c, int) { NEED(c == &g_context); Log("found "); if (--g_finishAfter == 0) c->Finished = true; }
extern "C" void __fastcall CleanOutLine(SContext* c, int, long start, long end) { NEED(c == &g_context); sprintf(g_buf, "clean %ld %ld ", start, end); Log(g_buf); }
extern "C" void __fastcall PersistError(const SContext* c, int, const SParser* parser, SText* const* message) { NEED(c == &g_context && parser == g_local); Log(Chars(*message)); Log(" "); }
extern "C" void __fastcall Row(SContext* context, int, const char* name, STree* map, const long* defaultValue);
static const long g_default = 9;
static void Try(long mode) { g_context.Mode = mode; g_context.Finished = false; Row(&g_context, 0, "Sounds", &g_tree, &g_default); }
static void Load(const char* const* symbols, int items, int finishAfter, const char* log, int line) { g_symbols = symbols; g_items = items; g_finishAfter = finishAfter; Try(0); Expect(log, line); NEED(*g_symbols == 0 && g_parser.StringPos == 1000); }
int main()
{
    g_context.Parser = &g_parser; g_context.StringToSaveTo = &g_save; g_context.LoadStream = &g_loadStream; g_context.SaveStream = &g_saveStream; g_parser.StringPos = 1000;
    static SNode h, n[3]; SText t[3]; Text(t[0], "a"); Text(t[1], "b"); Text(t[2], "b");
    for (int i = 0; i < 3; ++i) { n[i].Item.Key = &t[i]; n[i].Item.Value = i * 7 - 1; }
    Put(n[1], true, &h, &n[0], &n[2]); Put(n[0], false, &n[1], 0, 0); Put(n[2], false, &n[1], 0, 0); Put(h, false, &n[1], &n[0], &n[2]);
    g_tree.Header = &h; g_tree.Count = 3;
    Try(1); Expect("CRC Sounds;Sounds[key a] long -1;\r\nSounds[key b] long 6;\r\nSounds[key b] long 13;\r\n", __LINE__);
    Put(h, false, 0, &h, &h); Try(1); Expect("CRC Sounds;", __LINE__);      // nothing to save
    Try(2); Expect("CRC Sounds;in", __LINE__);
    Try(3); Expect("CRC Sounds;out", __LINE__);
    Try(4); Expect("CRC Sounds;clear", __LINE__);
    static const char* const none[] = { 0 };
    Load(none, 0, 0, "CRC Sounds;parser none end", __LINE__);
    static const char* const two[] = { "[", "]", ";", "[", "]", ";", 0 };
    Load(two, 2, 0, "CRC Sounds;parser item key long insert Door 42 found clean 1094 1108 item key long insert Door 42 found clean 1202 1216 none end", __LINE__);
    static const char* const one[] = { "[", "]", ";", 0 };
    Load(one, 2, 1, "CRC Sounds;parser item key long insert Door 42 found clean 1094 1108 end", __LINE__);   // finished: the second one is not asked for
    static const char* const noOpen[] = { "x", "[", "]", ";", 0 };
    Load(noOpen, 2, 0, "CRC Sounds;parser item Unable to find opening bracket. item key long insert Door 42 found clean 1195 1209 none end", __LINE__);
    static const char* const noClose[] = { "[", ")", 0 };
    Load(noClose, 1, 0, "CRC Sounds;parser item key Unable to find terminating bracket. none end", __LINE__);
    static const char* const noEnd[] = { "[", "]", "", 0 };
    Load(noEnd, 1, 0, "CRC Sounds;parser item key long insert Door 42 found Unable to find terminating semicolon. none end", __LINE__);
    return Done("00463334_TEST PASS");
}
