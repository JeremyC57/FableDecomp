"""mktests.py : test of 00c00600: an object part in front of main; HEAD's checks stay"""
import os,subprocess; K=os.path.dirname(os.path.abspath(__file__)); W=os.environ['W'].rstrip('/')+'/'; D='rebuild/tests/00/c0/'; os.makedirs(K+'/st/'+D,exist_ok=True)
import glob
f=os.path.basename(glob.glob(W+D+'*_00c00600_test.cpp')[0]); t=subprocess.run(['git','show','HEAD:'+D+f],cwd=W,capture_output=True,check=True).stdout.decode()
H=open(K+'/rt/defemu.txt').read().split('\n')[0].split(','); assert len(H)==96; tab=',\n'.join('    '+','.join(H[i:i+8]) for i in range(0,96,8))
PART=r'''// The row's own object, which holds deflate.c as a whole: 96 streams go through deflateInit_, deflateInit2_, deflate, deflateReset and deflateEnd, at all levels, strategies
// and window sizes, with the zlib header, the gzip header or none, in pieces with every kind of flush, into small and large output buffers, with refused arguments and with
// allocations that fail. The functions of trees.c and the allocator are small stand-ins here, which note what they are given. g_want holds a hash of all notes, return
// values, output bytes and fields of the state after each call; it is what the functions of Fable.exe (0x00C021C0, 0x00C01F90, 0x00C006A0, 0x00C01B60,
// 0x00C00AE0 and what they call) give for the same streams with the same stand-ins.
#include <cstring>
struct Stream { unsigned char* next_in; unsigned avail_in; unsigned long total_in; unsigned char* next_out; unsigned avail_out; unsigned long total_out; const char* msg; unsigned char* state;
    void* (__cdecl *zalloc)(void*, unsigned, unsigned); void (__cdecl *zfree)(void*, void*); void* opaque; int data_type; unsigned long adler, reserved; };   // z_stream
extern "C" int __cdecl z_deflateInit_(Stream* strm, int level, const char* version, int stream_size);
extern "C" int __cdecl z_deflateInit2_(Stream* strm, int level, int method, int windowBits, int memLevel, int strategy, const char* version, int stream_size);
extern "C" int __cdecl z_deflate(Stream* strm, int flush);
extern "C" int __cdecl z_deflateReset(Stream* strm);
extern "C" int __cdecl z_deflateEnd(Stream* strm);
static const unsigned g_want[96] = {
@TAB@ };
static unsigned char g_pool[0x80000], g_in[0x14000], g_out[0x40000];
static unsigned g_hash, g_used, g_calls, g_fail, g_seed;
static unsigned Random() { g_seed = g_seed * 1103515245u + 12345u; return g_seed >> 16 & 0x7fff; }
static void Note(unsigned v) { g_hash = (g_hash ^ v) * 16777619u; }
static void NoteBytes(const unsigned char* p, unsigned n) { while (n--) Note(*p++); }
static unsigned& Word(unsigned char* state, int offset) { return *(unsigned*)(state + offset); }
static void Put(unsigned char* s, unsigned c) { ((unsigned char*)Word(s, 8))[Word(s, 0x14)++] = (unsigned char)c; }
static void Clear(unsigned char* s) { std::memset(s + 0x8c, 0, 4 * 286); std::memset(s + 0x980, 0, 4 * 30); Word(s, 0x1698) = 0; }
static void* Allocate(unsigned who, unsigned items, unsigned size)
{
    Note(who); Note(items); Note(size);
    if (++g_calls == g_fail) return 0;
    void* p = g_pool + g_used; g_used += (items * size + 31) & ~15u; return p;
}
static void* __cdecl OwnAlloc(void*, unsigned items, unsigned size) { return Allocate(1, items, size); }
static void __cdecl OwnFree(void*, void* p) { Note(3); Note((unsigned char*)p - g_pool); }
extern "C" {
unsigned char _length_code[256], _dist_code[512];
extern const char* const z_errmsg[10] = { "need dictionary", "stream end", "", "file error", "stream error", "data error", "insufficient memory", "buffer error", "incompatible version", "" };
void* __cdecl zcalloc(void*, unsigned items, unsigned size) { return Allocate(2, items, size); }
void __cdecl zcfree(void*, void* p) { Note(4); Note((unsigned char*)p - g_pool); }
unsigned long __cdecl z_adler32(unsigned long adler, const unsigned char* p, unsigned n)
{
    if (!p) return 1;
    unsigned long a = adler & 0xffff, b = adler >> 16;
    while (n--) { a = (a + *p++) % 65521; b = (b + a) % 65521; }
    return b << 16 | a;
}
unsigned long __cdecl z_crc32(unsigned long crc, const unsigned char* p, unsigned n)
{
    if (!p) return 0;
    for (crc = ~crc; n--; ) { crc ^= *p++; for (int i = 0; i < 8; ++i) crc = crc >> 1 ^ (crc & 1 ? 0xedb88320 : 0); }
    return ~crc;
}
void __cdecl _tr_init(unsigned char* s) { Note(5); Clear(s); }
void __cdecl _tr_align(unsigned char* s) { Note(6); Put(s, 0xa1); }
void __cdecl _tr_stored_block(unsigned char* s, unsigned buf, unsigned length, unsigned eof) { Note(7); Note(buf); Note(length); Note(eof); Put(s, 0xb2); }
void __cdecl _tr_flush_block(unsigned char* s, unsigned char* buf, unsigned length, unsigned eof)
{
    unsigned i, count = Word(s, 0x1698);
    Note(8); Note(count); Note(length); Note(eof); Note(buf != 0);
    if (buf) NoteBytes(buf, length);
    for (i = 0; i < count; ++i) Note(((unsigned short*)Word(s, 0x169c))[i]);
    NoteBytes((unsigned char*)Word(s, 0x1690), count);
    for (i = 0; i < 286; ++i) Note(*(unsigned short*)(s + 0x8c + 4 * i));
    for (i = 0; i < 30; ++i) Note(*(unsigned short*)(s + 0x980 + 4 * i));
    for (i = 0; i < 1 + count % 5; ++i) Put(s, g_hash >> 8 * (i & 3));
    Clear(s);
}
}
static Stream g_z;
static void Message() { unsigned n = g_z.msg ? std::strlen(g_z.msg) : 0; Note(n); NoteBytes((const unsigned char*)g_z.msg, n); }
static int Deflate(int flush, unsigned room)
{
    static const unsigned char fields[28] = { 4,0x14,0x18,0x1c,0x20,0x24,0x28,0x2c,0x34,0x40,0x44,0x48,0x4c,0x50,0x54,0x58,0x5c,0x60,0x64,0x68,0x6c,0x70,0x74,0x78,0x7c,0x80,0x84,0x88 };
    unsigned char *state = g_z.state, *from = g_z.next_out; g_z.avail_out = room;
    int r = z_deflate(&g_z, flush);
    Note(r); Message(); NoteBytes(from, g_z.next_out - from);
    Note(g_z.avail_in); Note(g_z.total_in); Note(g_z.avail_out); Note(g_z.total_out); Note(g_z.data_type); Note(g_z.adler);
    for (int i = 0; i < 28; ++i) Note(Word(state, fields[i]));
    return r;
}
static void Fill(unsigned size, unsigned kind)
{
    unsigned n = 0;
    while (n < size) {
        unsigned q = Random();
        if (kind && q % kind == 0 && n) {
            unsigned length = 3 + (q % 7 == 0 ? Random() % 300 : Random() % 12), reach = n < 40000 ? n : 40000;
            if (!(q % 2) && reach > 24) reach = 24;
            unsigned dist = 1 + Random() % reach; if (q % 5 == 0) dist = 1;
            for (; length--; ++n) g_in[n] = g_in[n - dist];
        } else if (!kind && q % 16 == 0 && n > 4100) {
            unsigned dist = 4096 + (q >> 5 & 1);                              // the edge of TOO_FAR
            for (int i = 0; i < 3; ++i, ++n) g_in[n] = g_in[n - dist];
        } else g_in[n++] = (unsigned char)(kind > 1 ? 97 + (q >> 3) % 6 : q >> 4 & 255);
    }
}
static unsigned Run(unsigned k)
{
    g_hash = 2166136261u; g_used = g_calls = g_fail = 0; g_seed = k * 7919 + 1; std::memset(g_pool, 0xa5, sizeof(g_pool)); std::memset(&g_z, 0, sizeof(g_z));
    int level = Random() % 10, strategy = Random() % 4, bits = 9 + Random() % 7, memory = 1 + Random() % 9, wrap = Random() % 3;
    unsigned size = Random() % (k % 8 ? 9000 : 32768), kind = Random() % 5, room = Random() % 3 == 0 ? 1 + Random() % 40 : 0x40000, own = Random() % 2, plain = Random() % 8 == 0;
    if (k % 16 == 8) { size = 75000; bits = 15; }
    if (k % 16 == 3) { size = 5000 + size % 4000; bits = 12 + k % 4; level = 0; memory = 1 + k % 3; }
    if (k % 16 == 11) { size = 9000; bits = 15; level = 4 + k % 6; strategy = 0; kind = 0; }
    if (Random() % 4 == 0 && Random() % 2) bits = 8;
    bits = wrap == 0 ? bits : wrap == 1 ? -bits : bits + 16;
    if (k % 12 == 5) g_fail = 1 + Random() % 5;
    if (k % 12 == 7) switch (Random() % 10) {                                 // what deflateInit2_ refuses, and the default level
        case 0: level = 10; break; case 1: level = -2; break; case 2: level = -1; break; case 3: strategy = 4; break; case 4: strategy = -1; break;
        case 5: bits = 7; break; case 6: bits = 32; break; case 7: memory = 0; break; case 8: memory = 10; break; }
    if (own) { g_z.zalloc = OwnAlloc; g_z.zfree = OwnFree; }
    unsigned u = k / 12 % 4; int r;
    if (k % 12 == 11) r = z_deflateInit2_(u == 1 ? 0 : &g_z, level, u == 3 ? 7 : 8, bits, memory, strategy, u == 0 ? 0 : "1.2.1", u == 2 ? 52 : 56);
    else if (plain) r = z_deflateInit_(&g_z, level, "1.2.1", 56);
    else r = z_deflateInit2_(&g_z, level, 8, bits, memory, strategy, "1.2.1", 56);
    Note(r); Message();
    if (r) return g_hash;
    Fill(size, kind);
    unsigned rounds = Random() % 4 == 0 ? 2 : 1;
    for (unsigned t = 0; t < rounds; ++t) {
        unsigned at = 0; int i; g_z.next_out = g_out;
        while (at < size) {
            unsigned piece = Random() % 2 ? 1 + Random() % size : 1 + Random() % 700; if (piece > size - at) piece = size - at;
            int flush = Random() % 4; g_z.next_in = g_in + at; g_z.avail_in = piece; at += piece;
            for (i = 0; i < 400; ++i) { r = Deflate(flush, room); if (r || (g_z.avail_in == 0 && g_z.avail_out)) break; }
            if (r < 0 && r != -5) return g_hash;
            if (Random() % 5 == 0) Deflate(flush, room);
        }
        if (Random() % 16 == 0) { g_z.avail_in = 0; Note(z_deflate(&g_z, 5)); Deflate(0, 0); }
        if (Random() % 6) { for (i = 0; i < 20000; ++i) if (Deflate(4, room)) break; Deflate(4, 8); Deflate(1, 8); }
        unsigned char* s = g_z.state; NoteBytes((unsigned char*)Word(s, 0x3c), 2 * Word(s, 0x44)); NoteBytes((unsigned char*)Word(s, 0x38), 2 * Word(s, 0x24));
        if (t + 1 < rounds) { Note(z_deflateReset(&g_z)); Message(); }
    }
    Note(z_deflateEnd(&g_z)); Note((unsigned)g_z.state); Note(z_deflateEnd(&g_z)); Note(z_deflateReset(&g_z)); Note(z_deflate(&g_z, 0));
    return g_hash;
}
static void Tables()                                                          // the codes of lengths and distances, as trees.c has them
{
    static const int lengths[29] = { 3,4,5,6,7,8,9,10,11,13,15,17,19,23,27,31,35,43,51,59,67,83,99,115,131,163,195,227,258 };
    static const int distances[30] = { 1,2,3,4,5,7,9,13,17,25,33,49,65,97,129,193,257,385,513,769,1025,1537,2049,3073,4097,6145,8193,12289,16385,24577 };
    int i, c;
    for (i = 0; i < 256; ++i) { for (c = 28; lengths[c] > i + 3; --c) { } _length_code[i] = (unsigned char)c; }
    for (i = 0; i < 256; ++i) { for (c = 29; distances[c] > i + 1; --c) { } _dist_code[i] = (unsigned char)c; }
    for (i = 2; i < 256; ++i) { for (c = 29; distances[c] > (i << 7) + 1; --c) { } _dist_code[256 + i] = (unsigned char)c; }
}
'''.replace('@TAB@',tab)
i=t.index('int main()'); j=t.index('{',i)+1
t=t[:i]+PART+t[i:j]+'\n    Tables();\n    for (unsigned k = 0; k < 96; ++k) if (Run(k) != g_want[k]) { std::printf("00c00600_TEST FAIL stream %u\\n", k); return 1; }'+t[j:]
open(K+'/st/'+D+f,'w',encoding='utf-8',newline='\n').write(t)
