// Behaviour test for 0x00678760 CPersistTraits<std::list<CReactionMatch*> >::TransferIn, linked with the row's object and a small reader in the parser's place: `.Add(type,Shape(values))` makes the shape's match from
// exactly these values and puts it at the end of the list; an unknown shape, an unknown command and a missing sign put nothing in.
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

static char g_words[2048];                                              // what the function did, in its order
static void Word(const char* s) { if (strlen(g_words) + strlen(s) < 2040) strcat(g_words, s); }
static void Number(long n) { char b[16]; sprintf(b, "%ld", n); Word(b); }
#define CHECK(c) do { if (!(c)) { printf("FAIL line %d: %s (%s)\n", __LINE__, #c, g_words); return 1; } } while (0)
template <class T> static void Put(void* object, int at, T value) { memcpy((char*)object + at, &value, sizeof value); }
template <class T> static T At(const void* object, int at, T*) { T value; memcpy(&value, (const char*)object + at, sizeof value); return value; }
#define AT(type, object, at) At((object), (at), (type*)0)
extern "C" void UnusedSlot() { printf("FAIL: a slot was called that the function does not use\n"); exit(3); }   // the other entries of the class tables
#pragma comment(linker, "/alternatename:?TransferBinaryOut@CReactionMatch_Sphere@@UBEXAAVCDataOutputStream@@@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?TransferBinaryIn@CReactionMatch_Sphere@@UAEXAAVCMemoryDataInputStream@@@Z=_UnusedSlot")
#pragma comment(linker, "/alternatename:?GetMatchType@CReactionMatch_Sphere@@UBE?AW4EReactionMatchType@@XZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:?Match@CReactionMatch_Sphere@@UAEMABVCOpinionSet@@@Z=_UnusedSlot")
struct SText { char Text[60]; };
class CCharString { public: CCharString(const char* text, long length); ~CCharString(); SText* Data; };
static int g_live = 0;
static void Set(CCharString& s, const char* text, int length) { s.Data = (SText*)calloc(1, 64); *(char**)s.Data = (char*)s.Data + 4; memcpy((char*)s.Data + 4, text, length); ++g_live; }
static const char* Text(const CCharString& s) { return *(char**)s.Data; }
CCharString::CCharString(const char* text, long length) { Set(*this, text, length == -1 ? strlen(text) : length); }
CCharString::~CCharString() { --g_live; }
CCharString __fastcall operator+(const CCharString& a, const char* b) { char t[60]; strcpy(t, Text(a)); strcat(t, b); return CCharString(t, -1); }
CCharString __fastcall operator+(const char* a, const CCharString& b) { char t[60]; strcpy(t, a); strcat(t, Text(b)); return CCharString(t, -1); }
class CPersistContext;
enum EParsedItemType { ITEM };
class CStringParser {
public:
    bool SkipPastNextItemIfIs(const CCharString& item); long SkipWhitespace(); CCharString ReadAsSymbol(); CCharString ReadAsString(); CCharString ReadAsStringUntilString(const CCharString& end); float ReadAsFloat(); EParsedItemType PeekNextItemType();
    const char* At;
};
bool CStringParser::SkipPastNextItemIfIs(const CCharString& item) { size_t n = strlen(Text(item)); if (strncmp(At, Text(item), n)) return false; At += n; return true; }
long CStringParser::SkipWhitespace() { while (*At == ' ') ++At; return 0; }
CCharString CStringParser::ReadAsSymbol() { if (!*At) return CCharString("", 0); ++At; return CCharString(At - 1, 1); }
CCharString CStringParser::ReadAsStringUntilString(const CCharString& end) { const char* from = At; At = strstr(At, Text(end)); return CCharString(from, At - from); }
CCharString CStringParser::ReadAsString() { const char* from = At; while (*At && !strchr(",) ", *At)) ++At; return CCharString(from, At - from); }
float CStringParser::ReadAsFloat() { char* end; float f = (float)strtod(At, &end); At = end; return f; }
EParsedItemType CStringParser::PeekNextItemType() { return ITEM; }
class CSymbolMap { public: bool FindSymbol(const CCharString& name, long& value) const; };
bool CSymbolMap::FindSymbol(const CCharString&, long&) const { Word("symbol? "); return false; }
class CPersistTraitsSLONG { public: static void __fastcall TransferIn(CPersistContext& context, CStringParser& parser, long& value); };
static char g_context[16];
void CPersistTraitsSLONG::TransferIn(CPersistContext& context, CStringParser& parser, long& value) { if ((char*)&context != g_context) Word("context? "); char* end; value = strtol(parser.At, &end, 10); parser.At = end; }   // 0x009E2590
class CPersistContext { public: void PersistError(const CStringParser& parser, const CCharString& text) const; };
void CPersistContext::PersistError(const CStringParser&, const CCharString& text) const { Word("error: "); Word(Text(text)); }
enum EOpinionReactionType { TYPE }; enum EOpinion { OPINION };
static void Values(const char* name, long type, const float* v, int n) { Word(name); Word(" "); Number(type); for (int i = 0; i < n; ++i) { Word(" "); Number((long)(v[i] * 100 + (v[i] < 0 ? -0.5f : 0.5f))); } Word("; "); }
class CReactionMatch_AsymmetricPyramid { public: CReactionMatch_AsymmetricPyramid(EOpinionReactionType, EOpinion, EOpinion, float, float, float, float, float, float); };
class CReactionMatch_MoralityRenownBlob { public: CReactionMatch_MoralityRenownBlob(EOpinionReactionType, float, float, float, float, float, float, float); };
class CReactionMatch_SecondaryAxisCentredMRShifted { public: CReactionMatch_SecondaryAxisCentredMRShifted(EOpinionReactionType, EOpinion, float, float, float, float, float, float); };
class CReactionMatch_SecondaryAxisMRShifted { public: CReactionMatch_SecondaryAxisMRShifted(EOpinionReactionType, EOpinion, float, float, float, float, float, float); };
CReactionMatch_AsymmetricPyramid::CReactionMatch_AsymmetricPyramid(EOpinionReactionType t, EOpinion x, EOpinion y, float a, float, float, float, float, float) { Word("axes "); Number(x); Word(" "); Number(y); Word(" "); Values("pyramid", t, &a, 6); }
CReactionMatch_MoralityRenownBlob::CReactionMatch_MoralityRenownBlob(EOpinionReactionType t, float a, float, float, float, float, float, float) { Values("blob", t, &a, 7); }
CReactionMatch_SecondaryAxisCentredMRShifted::CReactionMatch_SecondaryAxisCentredMRShifted(EOpinionReactionType t, EOpinion x, float a, float, float, float, float, float) { Word("axis "); Number(x); Word(" "); Values("centred", t, &a, 6); }
CReactionMatch_SecondaryAxisMRShifted::CReactionMatch_SecondaryAxisMRShifted(EOpinionReactionType t, EOpinion x, float a, float, float, float, float, float) { Word("axis "); Number(x); Word(" "); Values("secondary", t, &a, 6); }
static void* g_new;
void* __cdecl operator new(size_t size) { return g_new = calloc(1, size); }
void __cdecl operator delete(void*) { Word("delete? "); }
struct List { List* Next; List* Prev; void* Match; };
static List g_list;
extern "C" void __fastcall Transfer(void* traits, int, CPersistContext& context, CStringParser& parser, List** value);
#pragma comment(linker, "/alternatename:@Transfer@20=?TransferIn@?$CPersistTraits@V?$list@PAVCReactionMatch@@V?$allocator@PAVCReactionMatch@@@std@@@std@@@@QAEXAAVCPersistContext@@AAVCStringParser@@AAV?$list@PAVCReactionMatch@@V?$allocator@PAVCReactionMatch@@@std@@@std@@@Z")
static CStringParser g_parser; static int g_count = 0;
static bool Reads(const char* text, bool adds, const char* words)                                                // the last node holds the new match, the parser stands behind the text
{
    List* head = &g_list; List* last = g_list.Prev; g_parser.At = text; g_words[0] = 0; g_live = 0; g_new = 0; char traits = 0;
    Transfer(&traits, 0, *(CPersistContext*)g_context, g_parser, &head);
    if (strcmp(g_words, words) || g_live != 0) return false;
    return adds ? g_list.Prev != last && g_list.Prev->Prev == last && last->Next == g_list.Prev && g_list.Prev->Next == &g_list && g_list.Prev->Match == g_new && *g_parser.At == 0 : g_list.Prev == last;
}

int main()
{
    g_list.Next = g_list.Prev = &g_list;
    CHECK(Reads(".Add(3,Sphere( 0.1, 0.2, 0.3, 0.4, 0.5, 2.5 ))", true, ""));                                      // the sphere's constructor is inline
    float* centre = AT(float*, g_new, 8); const float want[5] = { 0.1f, 0.2f, 0.3f, 0.4f, 0.5f };                   // type, the five opinions, the squared radius
    CHECK(AT(long, g_new, 4) == 3 && AT(float*, g_new, 0x0c) == centre + 5 && memcmp(centre, want, sizeof want) == 0 && AT(float, g_new, 0x14) == 6.25f);
    CHECK(Reads(".Add(4,MRBlob( 1, 2, 3, 4, 5, 6, 7 ))", true, "blob 4 100 200 300 400 500 600 700; "));
    CHECK(Reads(".Add(5,Pyramid( 2, 0.5, 1, 1.5, 3, -2, -1, 0 ))", true, "axes 2 3 pyramid 5 50 100 150 -200 -100 0; "));
    CHECK(Reads(".Add(6,Secondary( 1, 1, 2, 3, 4, 5, 6 ))", true, "axis 1 secondary 6 100 200 300 400 500 600; "));
    CHECK(Reads(".Add(7,SecondaryCentred( 4, 1, 2, 3, 4, 5, 6 ))", true, "axis 4 centred 7 100 200 300 400 500 600; "));
    CHECK(Reads(".Add(7,Cube(1))", false, "error: was not expecting matchtype 'Cube'!"));
    CHECK(Reads(".Remove(7)", false, "error: Unknown command for TOpinionTransientOffsetList"));
    CHECK(Reads(".Add[7,Sphere(1))", false, "") && Reads(".Add(7;Sphere(1))", false, "") && Reads(".Add(7,Secondary( 1, 1; 2))", false, "") && Reads(".Add(6,Secondary( 1, 1, 2, 3, 4, 5, 6 ]", false, ""));
    puts("00678760_TEST PASS");
    return 0;
}
