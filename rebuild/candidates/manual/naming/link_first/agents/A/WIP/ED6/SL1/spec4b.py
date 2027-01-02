CS_='''extern "C" void* __fastcall string_make(void** self, int, const char* text, long length) { note('S', 0, (unsigned int)length); gText = text; *self = (void*)text; return self; }        // CCharString(const char*, long) 0x0099EBF0
extern "C" void __fastcall string_end(void** self) { note('E', 0); }        // ~CCharString 0x0099EAE0
'''
STR={'??0CCharString@@QAE@PBDJ@Z':'@string_make@16','??1CCharString@@QAE@XZ':'@string_end@4'}
def reg(a):
    def d(f): SPEC[a]=f; return f
    return d
@reg('007cf390')
def f():
    gen('007cf390',"CTCCreatureTintEffect::`scalar deleting destructor'(unsigned int flags)",('??_GCTCCreatureTintEffect@@UAEPAXI@Z','@target@12'),{'??1CTCCreatureTintEffect@@UAE@XZ':'@own_dtor@4'},'''extern "C" void __fastcall own_dtor(void* self) { note('d', self); }        // ~CTCCreatureTintEffect 0x007CF0B0
extern "C" void* __fastcall target(void* self, int, unsigned int flags);
''','''    static const unsigned int kFlags[] = { 0, 1, 2, 3, 0x100, 0x101, 0xFFFFFFFEu, 0xFFFFFFFFu };
    for (int i = 0; i < 8; ++i) {        // the destructor of the class, then the free on bit 0 alone
        unsigned int o[20]; for (int w = 0; w < 20; ++w) o[w] = 0x500 + w;
        gN = 0; void* r = target(o, 5, kFlags[i]); ok &= r == o && gN == 1 + (int)(kFlags[i] & 1) && is(0, 'd', o); if (kFlags[i] & 1) ok &= is(1, 'f', o);
        for (int w = 0; w < 20; ++w) ok &= o[w] == (unsigned int)(0x500 + w);
    }
''',{'??_7CTCCreatureTintEffect@@6B@':'effect_table'})
@reg('009ecd80')
def f():
    gen('009ecd80','CConsole::CConsole()',('??0CConsole@@QAE@XZ','@target@4'),{'??0CBaseClass@@QAE@XZ':'@base_ctor@4','??1CBaseClass@@UAE@XZ':'@base_dtor@4','??0CCharString@@QAE@PBDJ@Z':'@string_make@16','??0CCharString@@QAE@XZ':'@string_empty@4','??1CCharString@@QAE@XZ':'@string_end@4','??1CConsole@@UAE@XZ':'@own_dtor@4'},'''extern "C" void __fastcall base_ctor(unsigned int* self) { self[0] = 0x11111111u; note('b', self); }        // CBaseClass() 0x0099A2D0
extern "C" void __fastcall base_dtor(void* self) { note('B', self); }        // ~CBaseClass 0x0099A2E0
extern "C" void* __fastcall string_make(unsigned int* self, int, const char* text, long length) { self[0] = 0x5E; note('S', self, text[0] == 0, (unsigned int)length); return self; }        // CCharString(const char*, long) 0x0099EBF0
extern "C" void* __fastcall string_empty(unsigned int* self) { self[0] = 0x5F; note('0', self); return self; }        // CCharString() 0x0099E4B0
extern "C" void __fastcall string_end(void* self) { note('E', self); }        // ~CCharString 0x0099EAE0
extern "C" void __fastcall own_dtor(void* self) { note('d', self); }        // ~CConsole 0x009ECF30
extern "C" void* line_table[];
extern "C" void* __fastcall target(unsigned int* self);
static int tree(const unsigned int* map, const unsigned int* node) { return map[0] == (unsigned int)node && map[1] == 0 && *(const unsigned char*)node == 0 && node[1] == 0 && node[2] == (unsigned int)node && node[3] == (unsigned int)node; }
''','''    static unsigned int o[64]; for (int w = 0; w < 64; ++w) o[w] = 0x01010101u * (unsigned int)(w + 1);
    std::memset(gHeap, 0xCC, sizeof gHeap);
    gMalloc = 0; ok &= target(o) == o && o[0] == (unsigned int)console_table && gMalloc == 4; gMalloc = -1;
    // three empty maps, two command lines with an empty text, the help text, the empty history list
    unsigned int *k = gHeap[0], *s = gHeap[1], *c = gHeap[2], *h = gHeap[3];
    ok &= gN == 9 && is(0, 'm', k, 24) && is(1, 'm', s, 24) && is(2, 'b', o + 0x1C / 4) && is(3, 'S', o + 0x20 / 4, 1, 0xFFFFFFFFu) && is(4, 'b', o + 0x2C / 4) && is(5, 'S', o + 0x30 / 4, 1, 0xFFFFFFFFu);
    ok &= is(6, '0', o + 0x3C / 4) && is(7, 'm', c, 28) && is(8, 'm', h, 24);
    ok &= tree(o + 1, k) && tree(o + 4, s) && tree(o + 0x40 / 4, c) && h[0] == (unsigned int)h && h[1] == (unsigned int)h && h[2] == 0xCCCCCCCCu;
    for (int l = 0x1C / 4; l <= 0x2C / 4; l += 4) ok &= o[l] == (unsigned int)line_table && o[l + 1] == 0x5E && (o[l + 2] & 0xFF) == 0 && o[l + 3] == 0;
    ok &= o[0x4C / 4] == (unsigned int)h && o[0x50 / 4] == (unsigned int)h && o[0x54 / 4] == (unsigned int)h && o[0x58 / 4] == 9 && (o[0x5C / 4] & 0xFF) == 0 && o[0x60 / 4] == 0x01010101u * 25;
    const unsigned char* b = (const unsigned char*)o; ok &= b[0x64] == 1 && b[0x65] == 0 && o[0x68 / 4] == 0 && o[0x6C / 4] == 0x01010101u * 28 && o[0x70 / 4] == 0x01010101u * 29 && o[0x74 / 4] == 0 && b[0x78] == 0 && o[0x7C / 4] == 255;
    ok &= o[0x80 / 4] == 0xFF3C3C3Cu && o[0x84 / 4] == 0xFF000000u && o[0x88 / 4] == 0xFF3C3C3Cu && o[0x8C / 4] == 0xFF000000u && o[0x90 / 4] == 0xFFFFFFFFu && o[0x94 / 4] == 0 && o[0x98 / 4] == 32 && o[0x9C / 4] == 0x01010101u * 40;
    for (unsigned int flags = 0; flags < 8; ++flags) {
        gN = 0; void* r = ((void* (__fastcall*)(void*, int, unsigned int))console_table[0])(o, 7, flags);        // the destructor of the class, then the free on bit 0 alone
        ok &= r == o && gN == 1 + (int)(flags & 1) && is(0, 'd', o); if (flags & 1) ok &= is(1, 'f', o);
        gN = 0; r = ((void* (__fastcall*)(void*, int, unsigned int))line_table[0])(o + 7, 7, flags);              // a command line: its text, the base class, the free
        ok &= r == o + 7 && gN == 2 + (int)(flags & 1) && is(0, 'E', o + 8) && is(1, 'B', o + 7); if (flags & 1) ok &= is(2, 'f', o + 7);
    }
''',{'??_7CConsole@@6B@':'console_table','??_7CConsoleCommandLine@@6B@':'line_table'})
@reg('0055cfb0')
def f():
    F='@CDiskFileWin32@@'; gen('0055cfb0','CTCPhotojournalCapture::AddDescription(const CWideString& filename, const CWideString& description)',('?AddDescription@CTCPhotojournalCapture@@SIXABVCWideString@@0@Z','@target@8'),
    {'??0CBaseClassNonCopyable@@IAE@XZ':'@base_ctor@4','??1CBaseClassNonCopyable@@MAE@XZ':'@base_dtor@4','??0CWideString@@QAE@XZ':'@wide_empty@4','??1CWideString@@QAE@XZ':'@wide_end@4','?GetAsCharArray@CWideString@@QBEPBGXZ':'@wide_text@4','?GetLength@CWideString@@QBEJXZ':'@wide_length@4',
     '?Open'+F+'UAEXABVCWideString@@W4FileAccessType@@K@Z':'@file_open@20','?Close'+F+'UAEXXZ':'@file_close@4','?SetPosition'+F+'UAEXJ@Z':'@file_position@12','?Write'+F+'UAEXPBXJPAVCASuspendableProcess@@@Z':'@file_write@20'},'''extern "C" void* file_table[];
static unsigned int* gFile; static const unsigned short kText[] = { 'H', 'i', '!', 0 }; static long gLength;
extern "C" void __fastcall base_ctor(unsigned int* self) { gFile = self; self[0] = 0x11111111u; note('b', 0); }        // CBaseClassNonCopyable() 0x0099A2F0
extern "C" void __fastcall base_dtor(void* self) { note('B', 0, self == gFile); }        // ~CBaseClassNonCopyable 0x0099A300
extern "C" void* __fastcall wide_empty(void* self) { note('0', 0, (char*)self - (char*)gFile); return self; }        // CWideString() 0x0099AED0
extern "C" void __fastcall wide_end(void* self) { note('E', 0, (char*)self - (char*)gFile); }        // ~CWideString 0x0099B510
extern "C" const unsigned short* __fastcall wide_text(void* self) { note('t', self); return kText; }        // CWideString::GetAsCharArray 0x0099AF10
extern "C" long __fastcall wide_length(void* self) { note('n', self); return gLength; }        // CWideString::GetLength 0x0099B220
extern "C" void __fastcall file_open(unsigned int* self, int, void* name, unsigned int access, unsigned int flags) { note('o', name, access, flags, self == gFile && self[0] == (unsigned int)file_table && !(self[5] & 0xFF)); self[3] = 0x1234; self[5] = 1; }        // 0x0099A6A0
extern "C" void __fastcall file_close(unsigned int* self) { note('c', 0, self == gFile && self[0] == (unsigned int)file_table); }        // 0x0099A920
extern "C" void __fastcall file_position(unsigned int* self, int, unsigned int position) { note('p', 0, self == gFile, position); }        // 0x0099ABF0
extern "C" void __fastcall file_write(unsigned int* self, int, const void* data, unsigned int size, void* process) { note('w', process, data == kText ? 0xFFFF : *(const unsigned int*)data, size, self == gFile); }        // 0x0099AA90
extern "C" void __fastcall target(void* name, void* description);
''','''    for (int i = 0; i < 3; ++i) {
        // opened for reading and writing; the text at the end of the file, then its length as four bytes; closed, and closed again by the destructor
        int name = 0, text = 0; gLength = i ? i * 3 : 0; gN = 0; target(&name, &text);
        ok &= is(0, 'b', 0) && is(1, '0', 0, 0x18) && is(2, 'o', &name, 2, 2, 1) && is(3, 'p', 0, 1, 0x1234) && is(4, 't', &text) && is(5, 'n', &text) && is(6, 'w', 0, 0xFFFF, (unsigned int)gLength * 2, 1);
        ok &= is(7, 'n', &text) && is(8, 'w', 0, (unsigned int)gLength, 4, 1) && is(9, 'c', 0, 1) && is(10, 'c', 0, 1) && is(11, 'E', 0, 0x18) && is(12, 'B', 0, 1) && gN == 13;
    }
    unsigned int f[7] = { 0, 1, 2, 0x4321, 4, 5, 6 };
    ok &= ((long (__fastcall*)(void*))file_table[9])(f) == 0x4321;        // slot 9, GetLength, in the object itself
''',{'??_7CDiskFileWin32@@6B@':'file_table'})
