# mkb.py: writes b/ROW.cpp, the 20 tests, from one common part and one main per row
R='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_ONEFILE_2/'
RIG=r'''#include "stlport/fable_string.h"

struct Data { wchar_t* Start; wchar_t* Finish; wchar_t* End; long NoRefs; };      // the text block of a string: an STLport string and the number of its owners
struct String { Data* PStringData; };
struct Text { int Length; const wchar_t* Letters; };                               // what a string holds; Length -1: no block at all
extern "C" { long g_strings; }                                                     // CWideString::NoStrings

// Every block and every letter buffer is noted. Nothing is given back, so a second free or a free of the wrong thing shows.
static Data* g_blocks[64]; static int g_blockCount, g_deleted[64], g_newFails, g_bad;
static const void* g_buffers[128]; static int g_bufferCount, g_freed[128];
static wchar_t g_pool[8192]; static int g_poolUsed;
static int Buffer(const void* p) { for (int i = 0; i < g_bufferCount; ++i) if (g_buffers[i] == p) return i; g_buffers[g_bufferCount] = p; g_freed[g_bufferCount] = 0; return g_bufferCount++; }
void* operator new(size_t size) { static Data blocks[64]; if (g_newFails) return 0; if (size != sizeof(Data) || g_blockCount == 64) { g_bad = 1; return 0; } g_deleted[g_blockCount] = 0; g_blocks[g_blockCount] = &blocks[g_blockCount]; std::memset(g_blocks[g_blockCount], 0xCD, size); return g_blocks[g_blockCount++]; }
void operator delete(void* p) { for (int i = 0; i < g_blockCount; ++i) if (g_blocks[i] == p) { ++g_deleted[i]; return; } g_bad = 1; }
extern "C" void __cdecl free(void* p) { if (p && g_bufferCount) ++g_freed[Buffer(p)]; }
static void SetText(Data* data, const wchar_t* first, int length, int room)
{
    wchar_t* start = g_pool + g_poolUsed; g_poolUsed += room + 1; Buffer(start);
    for (int i = 0; i < length; ++i) start[i] = first[i];
    start[length] = 0; data->Start = start; data->Finish = start + length; data->End = start + room + 1;
}
// stands for 0x0099C670: the letters from first to last become the text
template<> template<> void std::basic_string<wchar_t>::_M_range_initialize(const wchar_t* first, const wchar_t* last, const std::forward_iterator_tag&) { SetText(reinterpret_cast<Data*>(this), first, last - first, last - first); }
extern "C" void __fastcall Reserve(Data* data, int, unsigned int count) { wchar_t* old = data->Start; SetText(data, old, data->Finish - old, count); free(old); }             // stands for 0x0099C990

static void Start() { g_blockCount = g_bufferCount = g_poolUsed = g_newFails = g_bad = 0; g_strings = 100; }
static void Set(String& s, const Text& text, int room) { if (text.Length < 0) { s.PStringData = 0; return; } Data* data = static_cast<Data*>(operator new(sizeof(Data))); SetText(data, text.Letters, text.Length, text.Length + room); data->NoRefs = 1; s.PStringData = data; }
static void Share(String& s, const String& other) { s = other; if (s.PStringData) ++s.PStringData->NoRefs; }
static bool Holds(const String& s, const Text& text)
{
    const Data* data = s.PStringData; if (text.Length < 0 || !data) return text.Length < 0 && !data;
    if (data->Finish - data->Start != text.Length || data->End <= data->Finish || *data->Finish) return false;
    return std::memcmp(data->Start, text.Letters, text.Length * sizeof(wchar_t)) == 0;
}
// `strings` are all strings there are: the owners of every block are counted right, a block without an owner was deleted once with its letters, and nothing else was given back.
static bool Sound(String* const* strings, int count, int living)
{
    int i, j; for (i = 0; i < g_blockCount; ++i) Buffer(g_blocks[i]->Start);
    for (i = 0; i < count; ++i) { bool known = !strings[i]->PStringData; for (j = 0; j < g_blockCount; ++j) known |= g_blocks[j] == strings[i]->PStringData; if (!known) return false; }
    for (j = 0; j < g_bufferCount; ++j) { int used = 0; for (i = 0; i < g_blockCount; ++i) used += !g_deleted[i] && g_blocks[i]->Start == g_buffers[j]; if (used > 1 || g_freed[j] != 1 - used) return false; }
    for (i = 0; i < g_blockCount; ++i) {
        int owners = 0; for (j = 0; j < count; ++j) owners += strings[j]->PStringData == g_blocks[i];
        if (g_deleted[i] != (owners == 0) || (owners && g_blocks[i]->NoRefs != owners)) return false;
    }
    return !g_bad && g_strings == 100 + living;
}
static Text Joined(const Text& a, const Text& b)     // the text of a, then the text of b
{
    static wchar_t letters[64]; Text t = { 0, letters };
    if (a.Length < 0 && b.Length < 0) { t.Length = -1; return t; }
    for (int i = 0; i < a.Length; ++i) letters[t.Length++] = a.Letters[i];
    for (int k = 0; k < b.Length; ++k) letters[t.Length++] = b.Letters[k];
    return t;
}
static const Text g_texts[5] = { { -1, 0 }, { 0, L"" }, { 1, L"x" }, { 3, L"abc" }, { 9, L"\x263A longer1" } };
#define CHECK(x) if (!(x)) { std::printf("@A_TEST FAIL line %d\n", __LINE__); return 1; }
'''
AP='//@K ??$_M_range_initialize@PBG@?$basic_string@GV?$char_traits@G@std@@V?$allocator@G@2@@std@@AAEXPBG0ABUforward_iterator_tag@1@@Z _malloc _free _wcslen _wcsstr _puts _abort\n//@S ?reserve@?$basic_string@GV?$char_traits@G@std@@V?$allocator@G@2@@std@@QAEXI@Z @Reserve@12\n//@S ?NoStrings@CWideString@@1JA _g_strings\n'
T={}
def t(a,what,texts,sym,dec,decl,main): T[a]=(what,texts,sym,dec,decl,main)
C1='extern "C" String* __fastcall Construct(String* self);'
t('0099aed0','CWideString::CWideString()','The new string has no block, nothing beside it changes, one string more is counted.','??0CWideString@@QAE@XZ','@Construct@4',C1,'''
    unsigned long memory[3]; std::memset(memory, 0xCD, sizeof memory); Start();
    String* s = reinterpret_cast<String*>(memory + 1); String* all[1] = { s };
    CHECK(Construct(s) == s && s->PStringData == 0 && memory[0] == 0xCDCDCDCD && memory[2] == 0xCDCDCDCD && Sound(all, 1, 1));''')
t('0099b3c0','CWideString::AllocStringData(const wchar_t*, long)','A new block with one owner has the first letters of the text, or all of it for length -1. The string itself stays as it is. Without memory the answer is null.','?AllocStringData@CWideString@@IAEPAVCWideStringData@@PBGJ@Z','@Alloc@16','extern "C" Data* __fastcall Alloc(String* self, int, const wchar_t* text, long length);','''
    for (int i = 1; i < 5; ++i) for (int length = -1; length <= g_texts[i].Length; ++length) {
        String mine, made; String* all[2] = { &mine, &made }; Text want = g_texts[i]; if (length >= 0) want.Length = length;
        Start(); Set(mine, g_texts[3], 0); Data* before = mine.PStringData;
        made.PStringData = Alloc(&mine, 0, g_texts[i].Letters, length);
        CHECK(made.PStringData && made.PStringData != before && mine.PStringData == before && Holds(made, want) && Holds(mine, g_texts[3]) && Sound(all, 2, 0));
        g_newFails = 1; CHECK(Alloc(&mine, 0, g_texts[i].Letters, length) == 0 && Sound(all, 2, 0));
    }''')
OWN='''
    for (int i = 0; i < 5; ++i) for (int others = 0; others < 3; ++others) {
        String s, o[2]; String* all[3] = { &s, &o[0], &o[1] };
        Start(); Set(s, g_texts[i], 0); for (int k = 0; k < others; ++k) Share(o[k], s);
        Run(&s);
        %s
        for (int j = 0; j < others; ++j) CHECK(Holds(o[j], g_texts[i]));
        CHECK(Sound(all%s, 1 + others%s, %s));
    }'''
t('0099b4d0','CWideString::UnassignString()','The string has no block afterwards; the other owners keep theirs, and the last one deletes it with its letters. The count of living strings stays.','?UnassignString@CWideString@@IAEXXZ','@Run@4','extern "C" void __fastcall Run(String* self);',OWN%('CHECK(s.PStringData == 0);','','','0'))
t('0099b510','CWideString::~CWideString()','The other owners keep the block, the last one deletes it with its letters, and one string less is counted.','??1CWideString@@QAE@XZ','@Run@4','extern "C" void __fastcall Run(String* self);',OWN%('s.PStringData = 0;      // the string is gone; its own bytes are not looked at','','','-1'))
t('0099b560','CWideString::MakeOwnCopyOfData()','A block with one owner stays. A shared one stays with the others, and the string gets a copy. Without memory for the copy the string has no block.','?MakeOwnCopyOfData@CWideString@@IAEXXZ','@Run@4','extern "C" void __fastcall Run(String* self);','''
    for (int i = 0; i < 5; ++i) for (int others = 0; others < 3; ++others) for (int fails = 0; fails < 2; ++fails) {
        String s, o[2]; String* all[3] = { &s, &o[0], &o[1] };
        Start(); Set(s, g_texts[i], 0); for (int k = 0; k < others; ++k) Share(o[k], s);
        Data* before = s.PStringData; bool copied = before && others; g_newFails = fails;
        Run(&s);
        CHECK(copied ? s.PStringData != before : s.PStringData == before);
        CHECK(Holds(s, copied && fails ? g_texts[0] : g_texts[i]));
        for (int j = 0; j < others; ++j) CHECK(o[j].PStringData == before && Holds(o[j], g_texts[i]));
        CHECK(Sound(all, 1 + others, 0));
    }''')
t('0099b6b0','CWideString::CWideString(const wchar_t*)','The new string has a copy of the text; a null or an empty text gives no block. One string more is counted.','??0CWideString@@QAE@PBG@Z','@Construct@12','extern "C" String* __fastcall Construct(String* self, int, const wchar_t* text);','''
    for (int i = 0; i < 5; ++i) {
        String s; String* all[1] = { &s }; std::memset(&s, 0xCD, sizeof s); Start();
        CHECK(Construct(&s, 0, g_texts[i].Letters) == &s && Holds(s, g_texts[i].Length > 0 ? g_texts[i] : g_texts[0]) && Sound(all, 1, 1));
    }''')
t('0099b720','CWideString::CWideString(const CWideString&)','The new string has the same block as the other one, with one owner more. One string more is counted.','??0CWideString@@QAE@ABV0@@Z','@Construct@12','extern "C" String* __fastcall Construct(String* self, int, const String* other);','''
    for (int i = 0; i < 5; ++i) {
        String s, o; String* all[2] = { &s, &o }; std::memset(&s, 0xCD, sizeof s); Start(); Set(o, g_texts[i], 0); Data* before = o.PStringData;
        CHECK(Construct(&s, 0, &o) == &s && s.PStringData == before && o.PStringData == before && Holds(s, g_texts[i]) && Sound(all, 2, 1));
    }''')
t('0099b7d0','CWideString::operator=(const CWideString&)','Two strings, each with a third one that may share its block, and the string assigned to itself. After an assignment of a string with a block both have the same block; the old one is given up. A string without a block takes it away.','??4CWideString@@QAEABV0@ABV0@@Z','@Assign@12','extern "C" const String* __fastcall Assign(String* self, int, const String* other);','''
    for (int i = 0; i < 5; ++i) for (int j = 0; j < 5; ++j) for (int shared = 0; shared < 2; ++shared) for (int same = 0; same < 3; ++same) {     // same 1: they share a block already, 2: the string itself
        String s, o, third; String* all[3] = { &s, &o, &third }; Start();
        Set(s, g_texts[i], 0); if (same) Share(o, s); else Set(o, g_texts[j], 0); if (shared) Share(third, s); else third.PStringData = 0;
        const String* from = same == 2 ? &s : &o; Data* wanted = from->PStringData;
        CHECK(Assign(&s, 0, from) == &s && s.PStringData == wanted && o.PStringData == (same == 2 ? wanted : from->PStringData));
        CHECK(Holds(s, g_texts[same ? i : j]) && (!shared || Holds(third, g_texts[i])) && Sound(all, 3, 0));
    }''')
AS='''
    for (int i = 0; i < 5; ++i) for (int j = 0; j < %d; ++j) for (int shared = 0; shared < 2; ++shared) {
        String s, o; String* all[2] = { &s, &o }; Start(); Set(s, g_texts[i], 0); if (shared) Share(o, s); else o.PStringData = 0;
        %s
        CHECK(Assign(&s, 0, %s) == &s && Holds(s, %s) && (!shared || Holds(o, g_texts[i])) && Sound(all, 2, 0));
    }'''
t('0099b800','CWideString::operator=(const wchar_t*)','The string gives up its block and gets a copy of the text; a null or an empty text gives no block. Another owner of the old block keeps it.','??4CWideString@@QAEABV0@PBG@Z','@Assign@12','extern "C" const String* __fastcall Assign(String* self, int, const wchar_t* text);',AS%(5,'const Text& want = g_texts[g_texts[j].Length > 0 ? j : 0];','g_texts[j].Letters','want'))
t('0099b860','CWideString::operator=(wchar_t)','The string gives up its block and gets a text of this one letter; 0 gives no block. Another owner of the old block keeps it.','??4CWideString@@QAEABV0@G@Z','@Assign@12','extern "C" const String* __fastcall Assign(String* self, int, unsigned int letter);',AS%(3,'static const wchar_t letters[3][2] = { { 0, 0 }, { L\'q\', 0 }, { 0xFF41, 0 } }; Text want = { letters[j][0] ? 1 : -1, letters[j] };','letters[j][0] | 0x55550000','want'))
AP2='''
    for (int i = 0; i < 5; ++i) for (int j = 0; j < %d; ++j) for (int shared = 0; shared < 2; ++shared) for (int room = 0; room < 12; ++room) {      // room: letters that fit in the buffer without a new one
        String s, o%s; String* all[%d] = { &s, &o%s }; Start(); Set(s, g_texts[i], room); if (shared) Share(o, s); else o.PStringData = 0;
        %s
        CHECK(Append(&s, 0, %s) == &s && Holds(s, want) && (!shared || Holds(o, g_texts[i])) && Sound(all, %d, 0)%s);
    }'''
t('0099b8d0','CWideString::operator+=(const CWideString&)','The string has both texts afterwards, in a block of its own; one without a block takes over the block of the other. Buffers with and without room for the letters, a shared block, and a string appended to itself.','??YCWideString@@QAEABV0@ABV0@@Z','@Append@12','extern "C" const String* __fastcall Append(String* self, int, const String* other);',AP2%(5,', more',3,', &more','Set(more, g_texts[j], 0); Text want = Joined(g_texts[i], g_texts[j]);','&more',3,' && Holds(more, g_texts[j]) && (i || s.PStringData == more.PStringData)')+'''
    for (int k = 0; k < 5; ++k) for (int space = 0; space < 12; ++space) {
        String s; String* all[1] = { &s }; Start(); Set(s, g_texts[k], space); Text want = Joined(g_texts[k], g_texts[k]);
        CHECK(Append(&s, 0, &s) == &s && Holds(s, want) && Sound(all, 1, 0));
    }''')
t('0099b940','CWideString::operator+=(const wchar_t*)','The string has both texts afterwards, in a block of its own. One without a block gets a copy of the text, and none for a null or an empty text. Buffers with and without room for the letters, and a shared block.','??YCWideString@@QAEABV0@PBG@Z','@Append@12','extern "C" const String* __fastcall Append(String* self, int, const wchar_t* text);',AP2%(5,'',2,'','if (i && !j) continue;      // a null text is asked only of a string without a block\n        Text want = Joined(g_texts[i], g_texts[!i && j == 1 ? 0 : j]);','g_texts[j].Letters',2,''))
t('0099b9a0','CWideString::operator+=(wchar_t)','The string has one letter more, in a block of its own; one without a block gets a text of this letter, and none for 0. Buffers with and without room for it, and a shared block. The function 0x0099C990, which makes a larger buffer, is a stand-in that notes its argument.','??YCWideString@@QAEABV0@G@Z','@Append@12','extern "C" const String* __fastcall Append(String* self, int, unsigned int letter);',AP2%(3,'',2,'','static const wchar_t letters[3][2] = { { 0, 0 }, { L\'q\', 0 }, { 0xFF41, 0 } }; Text letter = { !i && !j ? -1 : 1, letters[j] }, want = Joined(g_texts[i], letter);','letters[j][0] | 0x55550000',2,''))
PL='''
    for (int i = 0; i < 5; ++i) for (int j = 0; j < %d; ++j) for (int room = 0; room < 12; room += 11) {
        String result, left, right; String* all[3] = { &result, &left, &right }; Start(); std::memset(&result, 0xCD, sizeof result); left.PStringData = right.PStringData = 0;
        %s
        CHECK(Plus(&result, %s) == &result && Holds(result, want) && Sound(all, 3, 1)%s);
    }'''
t('0099be70','operator+(const CWideString&, const CWideString&)','The result has both texts, the two strings stay as they are, every temporary string is gone, and one string more is counted.','??H@YI?AVCWideString@@ABV0@0@Z','@Plus@12','extern "C" String* __fastcall Plus(String* result, const String* left, const String* right);',PL%(5,'Set(left, g_texts[i], room); Set(right, g_texts[j], room); Text want = Joined(g_texts[i], g_texts[j]);','&left, &right',' && Holds(left, g_texts[i]) && Holds(right, g_texts[j])'))
t('0099bf30','operator+(const CWideString&, const wchar_t*)','The result has both texts, the string stays as it is, every temporary string is gone, and one string more is counted.','??H@YI?AVCWideString@@ABV0@PBG@Z','@Plus@12','extern "C" String* __fastcall Plus(String* result, const String* left, const wchar_t* right);',PL%(5,'if (i && !j) continue;      // a null text is asked only of a string without a block\n        Set(left, g_texts[i], room); Text want = Joined(g_texts[i], g_texts[!i && j == 1 ? 0 : j]);','&left, g_texts[j].Letters',' && Holds(left, g_texts[i])'))
t('0099bff0','operator+(const wchar_t*, const CWideString&)','The result has both texts, the string stays as it is, every temporary string is gone, and one string more is counted. For a null or an empty text the result shares the block of the string.','??H@YI?AVCWideString@@PBGABV0@@Z','@Plus@12','extern "C" String* __fastcall Plus(String* result, const wchar_t* left, const String* right);',PL%(5,'Set(right, g_texts[j], room); Text want = Joined(g_texts[i < 2 ? 0 : i], g_texts[j]);','g_texts[i].Letters, &right',' && Holds(right, g_texts[j]) && (i > 1 || result.PStringData == right.PStringData)'))
t('0099c120','operator+(const CWideString&, wchar_t)','The result has the text and the letter, the string stays as it is, every temporary string is gone, and one string more is counted.','??H@YI?AVCWideString@@ABV0@G@Z','@Plus@12','extern "C" String* __fastcall Plus(String* result, const String* left, unsigned int right);',PL%(3,'static const wchar_t letters[3][2] = { { 0, 0 }, { L\'q\', 0 }, { 0xFF41, 0 } }; Text letter = { !i && !j ? -1 : 1, letters[j] }, want = Joined(g_texts[i], letter);\n        Set(left, g_texts[i], room);','&left, letters[j][0] | 0x55550000',' && Holds(left, g_texts[i])'))
t('0099c1e0','CWideString::Replace(const CWideString&, const CWideString&)','Every place with the text of What gets the text of With, from left to right, without looking at what was put in. What and With stay as they are, another owner keeps the old text, every temporary string is gone. After a replacement the string has a block even when no letter is left.','?Replace@CWideString@@QAEXABV1@0@Z','@Replace@16','extern "C" void __fastcall Replace(String* self, int, const String* what, const String* with);','''
#define T(x) { sizeof(L##x) / 2 - 1, L##x }
    static const struct { Text Before, What, With, After; } cases[13] = {
        { T("abcabc"), T("b"), T("XY"), T("aXYcaXYc") }, { T("abcabc"), T("abc"), T("d"), T("dd") }, { T("aaaaa"), T("aa"), T("a"), T("aaa") }, { T("abab"), T("ab"), T("abab"), T("abababab") },
        { T("one two"), T("three"), T("4"), T("one two") }, { T("one two"), T(" two"), T(""), T("one") }, { T("one two"), T("one "), { -1, 0 }, T("two") }, { T("same"), T("same"), T(""), T("") },
        { T("same"), T("same"), { -1, 0 }, T("") }, { { -1, 0 }, T("a"), T("b"), { -1, 0 } }, { T(""), T("a"), T("b"), { -1, 0 } }, { T("short"), T("shorter"), T("b"), T("short") },
        { T("x.wmv"), T(".wmv"), T(".xmv"), T("x.xmv") } };
    for (int i = 0; i < 13; ++i) for (int shared = 0; shared < 2; ++shared) {
        String s, what, with, other; String* all[4] = { &s, &what, &with, &other }; Start();
        Set(s, cases[i].Before, 0); Set(what, cases[i].What, 0); Set(with, cases[i].With, 0); if (shared) Share(other, s); else other.PStringData = 0;
        Replace(&s, 0, &what, &with);
        CHECK(Holds(s, cases[i].After) && Holds(what, cases[i].What) && Holds(with, cases[i].With) && (!shared || Holds(other, cases[i].Before)) && Sound(all, 4, 0));
    }
    // Texts of four letters, drawn; What and With may be the string itself, With may be What or a string that shares the block.
    unsigned long seed = 41;
    #define DRAW(n) (seed = seed * 1664525 + 1013904223, (seed >> 8) % (n))
    for (int round = 0; round < 4096; ++round) {
        wchar_t letters[3][25], after[601]; Text texts[3]; int j, k, sizes[3]; sizes[0] = DRAW(25); sizes[1] = 1 + DRAW(5); sizes[2] = DRAW(7);
        for (j = 0; j < 3; ++j) { for (k = 0; k < sizes[j]; ++k) letters[j][k] = (wchar_t)(0x410 + DRAW(4)); letters[j][sizes[j]] = 0; texts[j].Letters = letters[j]; texts[j].Length = sizes[j] ? sizes[j] : -1; }
        String s, what, with, other; String* all[4] = { &s, &what, &with, &other }; Start(); Set(s, texts[0], 0); Set(what, texts[1], 0); Set(with, texts[2], 0); Share(other, s);
        int form = round % 6; bool self = sizes[0] && (form == 2 || form == 3); const String* search = self ? &s : &what; const String* put = form == 1 || (self && form == 3) ? &s : form == 4 ? &other : form == 5 ? &what : &with;
        const Text& find = texts[self ? 0 : 1]; const Text& in = texts[form == 1 || form == 4 || (self && form == 3) ? 0 : form == 5 ? 1 : 2];
        int length = 0, hits = 0; for (j = 0; j < sizes[0];) if (j + find.Length <= sizes[0] && !std::memcmp(letters[0] + j, find.Letters, find.Length * 2)) { for (k = 0; k < in.Length; ++k) after[length++] = in.Letters[k]; j += find.Length; ++hits; } else after[length++] = letters[0][j++];
        Text want = { hits || length ? length : -1, after };
        Replace(&s, 0, search, put);
        CHECK(Holds(s, want) && Holds(what, texts[1]) && Holds(with, texts[2]) && Holds(other, texts[0]) && Sound(all, 4, 0));
    }''')
ST="""extern "C" String g_null;                                                           // CWideString::NullString 0x013BCA24, in the row's object
static void (__cdecl* g_atEnd[8])(); static int g_ends;
extern "C" int __cdecl atexit(void (__cdecl* f)()) { if (g_ends < 8) g_atEnd[g_ends] = f; ++g_ends; return 0; }     // the start of the row's object, before main, comes here"""
t('01223da0','the dynamic initializer of CWideString::NullString','It runs before main: one string is counted, it has no block, and one function is registered, which counts the string off again.','?NullString@CWideString@@2V1@A','_g_null',ST,"""
    CHECK(g_strings == 1 && g_null.PStringData == 0 && g_blockCount == 0 && g_bufferCount == 0 && !g_bad);
    CHECK(g_ends == 1); g_atEnd[0](); CHECK(g_strings == 0 && g_null.PStringData == 0 && g_ends == 1 && !g_bad);""")
t('0122a550','the dynamic atexit destructor of CWideString::NullString','It is called through the pointer that the start of the object registers. The other owners keep the block, the last one deletes it with its letters, the pointer is cleared and one string less is counted.','?NullString@CWideString@@2V1@A','_g_null',ST,"""
    CHECK(g_ends == 1);
    for (int i = 0; i < 5; ++i) for (int others = 0; others < 3; ++others) {
        String o[2]; String* all[3] = { &g_null, &o[0], &o[1] };
        Start(); Set(g_null, g_texts[i], 0); for (int k = 0; k < others; ++k) Share(o[k], g_null);
        g_atEnd[0]();
        CHECK(g_null.PStringData == 0);
        for (int j = 0; j < others; ++j) CHECK(Holds(o[j], g_texts[i]));
        CHECK(Sound(all, 1 + others, -1));
    }""")
for a,(w,x,sym,dec,decl,m) in T.items():
    rig=RIG
    if 'Joined(' not in m:
        i=rig.index('static Text Joined'); rig=rig[:i]+rig[rig.index('static const Text g_texts'):]
    if 'g_texts' not in m: i=rig.index('static const Text g_texts'); rig=rig[:i]+rig[rig.index('#define CHECK'):]
    open(R+'b/%s.cpp'%a,'w').write('// Behaviour test for 0x%s, %s. It links the row\'s object.\n// %s\n//@T %s %s\n%s'%(a.upper(),w,x,sym,dec,AP)+(rig+decl+'\n\nint main()\n{'+m+'\n    std::printf("@A_TEST PASS\\n");\n    return 0;\n}\n').replace('@A',a).lstrip('\n'))
