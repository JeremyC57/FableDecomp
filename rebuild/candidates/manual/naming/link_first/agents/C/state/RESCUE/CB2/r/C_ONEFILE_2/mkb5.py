# mkb5.py: the tests of the five rows that joined on 2026-12-28 (0099af20 0099af70 0099b220 0099b240 0099b2c0); common part of mkb.py
src=open('/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_ONEFILE_2/mkb.py').read(); i=src.index("RIG=r'''"); j=src.index("AP='"); exec(src[:src.index('\n',j)+1])
AP='''//@K ??$_M_range_initialize@PBG@?$basic_string@GV?$char_traits@G@std@@V?$allocator@G@2@@std@@AAEXPBG0ABUforward_iterator_tag@1@@Z _malloc _free _wcslen _wcsstr _wcscmp _puts _abort
//@S ?reserve@?$basic_string@GV?$char_traits@G@std@@V?$allocator@G@2@@std@@QAEXI@Z @Reserve@12
//@S ?NoStrings@CWideString@@1JA _g_strings
'''
T={}
def t(a,w,x,sym,dec,decl,m,more=''): T[a]=(w,x,sym,dec,decl,m,more)
TX=r'''
    static const Text texts[11] = { { -1, 0 }, { 0, L"" }, { 1, L"a" }, { 1, L"A" }, { 3, L"abc" }, { 3, L"abd" }, { 4, L"xabc" }, { 5, L"ab\0cd" }, { 7, L"aababcz" }, { 1, L"\x263A" }, { 2, L"\xFFFF\x61" } };'''
CMP=r'''
    for (int i = 0; i < 11; ++i) for (int j = 0; j < 11; ++j) for (int shared = 0; shared < 2; ++shared) {
        String s, o, more; String* all[3] = { &s, &o, &more }; Start(); Set(s, texts[i], 0); if (shared) Share(o, s); else o.PStringData = 0; Set(more, texts[j], 3);
        const wchar_t* a = s.PStringData ? s.PStringData->Start : L""; const wchar_t* b = more.PStringData ? more.PStringData->Start : L"";
        @WANT
        CHECK(Ask(&s, 0, &more) == want && Holds(s, texts[i]) && Holds(more, texts[j]) && Sound(all, 3, 0));
        CHECK(Ask(&s, 0, &s) == @SELF && Sound(all, 3, 0));
    }'''
D='extern "C" bool __fastcall Ask(const String* self, int, const String* other);'
t('0099af20','CWideString::Contains(const CWideString&) const','Every pair of eleven texts: without a block, empty, the other case, a hit after a false start, a zero in the middle (the text ends there), letters above 0xFF. A string without a block counts as empty; an empty text is in every string.','?Contains@CWideString@@QBE_NABV1@@Z','@Ask@12',D,TX+CMP.replace('@WANT',r'''bool want = false; for (const wchar_t* p = a;; ++p) { int k = 0; while (b[k] && p[k] == b[k]) ++k; if (!b[k]) { want = true; break; } if (!*p) break; }''').replace('@SELF','true'))
t('0099af70','CWideString::operator<(const CWideString&) const','Every pair of eleven texts: without a block, empty, a prefix, the other case, a zero in the middle (the text ends there), letters above 0x7FFF, which sort last. A string without a block counts as empty; no string is before itself.','??MCWideString@@QBE_NABV0@@Z','@Ask@12',D,TX+CMP.replace('@WANT',r'''int k = 0; while (a[k] && a[k] == b[k]) ++k; bool want = a[k] < b[k];''').replace('@SELF','false'))
LEN=r'''
    for (int i = 0; i < 11; ++i) for (int room = 0; room < 9; room += 4) for (int shared = 0; shared < 2; ++shared) {
        String s, o; String* all[2] = { &s, &o }; Start(); Set(s, texts[i], room); if (shared) Share(o, s); else o.PStringData = 0;
        CHECK(Count(&s) == @N && Holds(s, texts[i]) && Sound(all, 2, 0));
    }'''
C='extern "C" long __fastcall Count(const String* self);'
t('0099b220','CWideString::GetLength() const','The number of letters, also behind a zero in the middle; 0 for an empty text and without a block. The room of the buffer and other owners do not count.','?GetLength@CWideString@@QBEJXZ','@Count@4',C,TX+LEN.replace('@N','(texts[i].Length < 0 ? 0 : texts[i].Length)'))
t('0099b240','CWideString::GetByteLength() const','Two bytes for every letter, also behind a zero in the middle; 0 for an empty text and without a block. The room of the buffer and other owners do not count.','?GetByteLength@CWideString@@QBEJXZ','@Count@4',C,TX+LEN.replace('@N','(texts[i].Length < 0 ? 0 : texts[i].Length * 2)'))
MO=r'''
// The buffer that the row asks for: every byte set, eight more behind it that must stay as they are.
static unsigned char g_room[65536]; static size_t g_used, g_size; static int g_mallocs; static unsigned char* g_buffer;
extern "C" void* __cdecl malloc(size_t n) { unsigned char* p = g_room + g_used; if (g_used + n + 24 > sizeof g_room) return 0; g_used += (n + 23) & ~15u; std::memset(p, 0xA5, n + 8); ++g_mallocs; g_size = n; g_buffer = p; if (g_bufferCount < 128) Buffer(p); return p; }
struct CharString { void* PStringData; };
static int g_made; static unsigned char g_text[64];
// stands for 0x0099EBF0, CCharString(const char*, long): the text is looked at while the buffer is still there
extern "C" CharString* __fastcall StringConstructor(CharString* self, int, const char* text, long length)
{
    ++g_made; g_bad |= length != -1 || reinterpret_cast<const unsigned char*>(text) != g_buffer || g_freed[Buffer(text)] || g_size > sizeof g_text; if (!g_bad) std::memcpy(g_text, text, g_size); self->PStringData = g_text; return self;
}
extern "C" CharString* __fastcall ToChar(const String* self, int, CharString* result);'''
t('0099b2c0','CWideString::ToCharString() const','The CCharString is made from a buffer with the low byte of every letter and a zero, in one call with length -1; the buffer is one byte longer than the text and is given back once, after that call. Letters above 0xFF, a zero in the middle, an empty text and no block.','?ToCharString@CWideString@@QBE?AVCCharString@@XZ','@ToChar@12',MO.strip('\n'),r'''
    static const Text texts[8] = { { -1, 0 }, { 0, L"" }, { 1, L"x" }, { 3, L"Ab9" }, { 4, L"\x1234\x00FF\x20AC\xD852" }, { 5, L"ab\0cd" }, { 26, L"abcdefghijklmnopqrstuvwxyz" }, { 2, L"\x0100\x0101" } };
    for (int i = 0; i < 8; ++i) for (int shared = 0; shared < 2; ++shared) {
        String s, o; String* all[2] = { &s, &o }; Start(); Set(s, texts[i], 2); if (shared) Share(o, s); else o.PStringData = 0;
        CharString made = { 0 }; int length = texts[i].Length < 0 ? 0 : texts[i].Length, k; g_mallocs = g_made = 0;
        CHECK(ToChar(&s, 0, &made) == &made && made.PStringData == g_text && g_made == 1 && g_mallocs == 1 && g_size == (size_t)length + 1);
        for (k = 0; k < length; ++k) CHECK(g_text[k] == (unsigned char)texts[i].Letters[k]);
        CHECK(g_text[length] == 0); for (k = 0; k < 8; ++k) CHECK(g_buffer[g_size + k] == 0xA5);
        CHECK(Holds(s, texts[i]) && Sound(all, 2, 0));       // Sound: the buffer was given back exactly once
    }''','//@S ??0CCharString@@QAE@PBDJ@Z @StringConstructor@16\n')
for a,(w,x,sym,dec,decl,m,more) in T.items():
    rig=RIG; i=rig.index('static Text Joined'); rig=rig[:i]+rig[rig.index('static const Text g_texts'):]; i=rig.index('static const Text g_texts'); rig=rig[:i]+rig[rig.index('#define CHECK'):]
    open(R+'b/%s.cpp'%a,'w').write('// Behaviour test for 0x%s, %s. It links the row\'s object.\n// %s\n//@T %s %s\n%s%s'%(a.upper(),w,x,sym,dec,AP,more)+(rig+decl+'\n\nint main()\n{'+m+'\n    std::printf("@A_TEST PASS\\n");\n    return 0;\n}\n').replace('@A',a).lstrip('\n'))
